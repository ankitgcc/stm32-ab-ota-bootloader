/*
 * network_manager.c
 *
 *  Created on: Dec 24, 2025
 *      Author: ankitgote
 */

#include "network_manager.h"
#include "wiznet_port.h"
#include "dhcp.h"
#include "socket.h"
#include <string.h>
#include <stdio.h>
#include "main.h"

extern UART_HandleTypeDef huart1;
extern volatile uint8_t flag;  // DHCP completion flag

static wiz_NetInfo netinfo;
static uint8_t dhcp_buffer[2048];
static SPI_HandleTypeDef *hspi_w5500 = NULL;

static void uart_print(const char *s) {
    HAL_UART_Transmit(&huart1, (uint8_t*)s, strlen(s), HAL_MAX_DELAY);
}

// DHCP callback - called when IP is assigned
void dhcp_assign_ip(void) {
    getIPfromDHCP(netinfo.ip);
    getGWfromDHCP(netinfo.gw);
    getSNfromDHCP(netinfo.sn);
    getDNSfromDHCP(netinfo.dns);

    wizchip_setnetinfo(&netinfo);

    flag = 1;  // Signal DHCP complete

    uart_print("DHCP: IP assigned\r\n");
}

// Initialize W5500 chip and network stack
int network_init(SPI_HandleTypeDef *hspi) {
    if (!hspi) return -1;

    hspi_w5500 = hspi;

    uart_print("Initializing W5500...\r\n");

    // Register SPI callback functions
    reg_wizchip_cs_cbfunc(wizchip_select, wizchip_deselect);
    reg_wizchip_spi_cbfunc(wizchip_read, wizchip_write);
    reg_wizchip_spiburst_cbfunc(wizchip_read_burst, wizchip_write_burst);

    // Hardware reset W5500
    HAL_GPIO_WritePin(GPIOB, RST_Pin, GPIO_PIN_RESET);
    HAL_Delay(10);
    HAL_GPIO_WritePin(GPIOB, RST_Pin, GPIO_PIN_SET);
    HAL_Delay(50);

    // Initialize buffers (2KB per socket)
    uint8_t txsize[8] = {2, 2, 2, 2, 2, 2, 2, 2};
    uint8_t rxsize[8] = {2, 2, 2, 2, 2, 2, 2, 2};
    wizchip_init(txsize, rxsize);

    // Configure network info for DHCP
    netinfo.dhcp = NETINFO_DHCP;
    memcpy(netinfo.mac, (uint8_t[]){0x00, 0x08, 0xDC, 0x11, 0x22, 0x33}, 6);
    memset(netinfo.ip, 0, 4);
    memset(netinfo.sn, 0, 4);
    memset(netinfo.gw, 0, 4);
    memset(netinfo.dns, 0, 4);

    wizchip_setnetinfo(&netinfo);

    uart_print("W5500 initialized\r\n");
    return 0;
}

// Wait for Ethernet link
int network_wait_for_link(uint32_t timeout_ms) {
    uart_print("Waiting for Ethernet link...\r\n");

    uint32_t start = HAL_GetTick();
    uint8_t phy;

    while (1) {
        phy = WIZCHIP_READ(PHYCFGR);

        if (phy & 0x01) {
            uart_print("Link UP!\r\n");
            return 0;
        }

        if (timeout_ms > 0 && (HAL_GetTick() - start) > timeout_ms) {
            uart_print("Link timeout\r\n");
            return -1;
        }

        HAL_Delay(500);
    }
}

// Initialize DHCP
int network_dhcp_init(void) {
    uart_print("Starting DHCP...\r\n");

    // Register DHCP callbacks
    reg_dhcp_cbfunc(dhcp_assign_ip, dhcp_assign_ip, dhcp_assign_ip);

    // Initialize DHCP on socket 0
    DHCP_init(DHCP_SOCKET_ID, dhcp_buffer);

    flag = 0;  // Reset completion flag

    // Run DHCP until we get an IP or fail
    uint32_t timeout = HAL_GetTick() + 30000;  // 30 second timeout

    while (!flag) {
        DHCP_run();

        extern volatile int8_t dhcp_state;
        if (dhcp_state == DHCP_FAILED) {
            uart_print("DHCP Failed\r\n");
            return -1;
        }

        if (HAL_GetTick() > timeout) {
            uart_print("DHCP Timeout\r\n");
            return -1;
        }

        HAL_Delay(100);
    }

    uart_print("DHCP complete\r\n");
    network_print_status();

    return 0;
}

// Run DHCP state machine (for maintenance)
void network_dhcp_run(void) {
    DHCP_run();
}

// Check if network is ready
int network_is_ready(void) {
    return flag;
}

// Get network info
void network_get_info(wiz_NetInfo *info) {
    if (info) {
        wizchip_getnetinfo(info);
    }
}

// Print network status
void network_print_status(void) {
    wiz_NetInfo info;
    wizchip_getnetinfo(&info);

    char buf[64];

    uart_print("\r\n===== NETWORK STATUS =====\r\n");

    sprintf(buf, "MAC: %02X:%02X:%02X:%02X:%02X:%02X\r\n",
            info.mac[0], info.mac[1], info.mac[2],
            info.mac[3], info.mac[4], info.mac[5]);
    uart_print(buf);

    sprintf(buf, "IP:  %d.%d.%d.%d\r\n",
            info.ip[0], info.ip[1], info.ip[2], info.ip[3]);
    uart_print(buf);

    sprintf(buf, "SN:  %d.%d.%d.%d\r\n",
            info.sn[0], info.sn[1], info.sn[2], info.sn[3]);
    uart_print(buf);

    sprintf(buf, "GW:  %d.%d.%d.%d\r\n",
            info.gw[0], info.gw[1], info.gw[2], info.gw[3]);
    uart_print(buf);

    sprintf(buf, "DNS: %d.%d.%d.%d\r\n",
            info.dns[0], info.dns[1], info.dns[2], info.dns[3]);
    uart_print(buf);

    uart_print("==========================\r\n\r\n");
}
