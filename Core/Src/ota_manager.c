/*
// * ota_manager.c
// *
// *  Created on: Dec 24, 2025
// *      Author: ankitgote
// */

//#include "ota_manager.h"
//#include "metadata_manager.h"
//#include "flash_manager.h"
//#include "socket.h"
//#include <string.h>
//#include <stdio.h>
//
//extern UART_HandleTypeDef huart1;
//
//static uint8_t rx_buf[RX_BUFFER_SIZE];
//
//static void uart_print(const char *s) {
//    HAL_UART_Transmit(&huart1, (uint8_t*)s, strlen(s), HAL_MAX_DELAY);
//}
//
//// Find end of HTTP header
//static int32_t find_header_end(uint8_t *buf, uint32_t len) {
//    if (len < 4) return -1;
//
//    for (uint32_t i = 0; i <= len - 4; i++) {
//        if (buf[i] == 0x0D && buf[i+1] == 0x0A &&
//            buf[i+2] == 0x0D && buf[i+3] == 0x0A) {
//            return (int32_t)(i + 4);
//        }
//    }
//    return -1;
//}
//
//// Main OTA update function
//int ota_perform_update(void) {
//    uart_print("\r\n========== OTA UPDATE ==========\r\n");
//
//    // Determine target slot (inactive slot)
//    uint8_t active_slot = metadata_get_active_slot();
//    uint8_t target_slot = (active_slot == SLOT_A_ID) ? SLOT_B_ID : SLOT_A_ID;
//
//    char msg[64];
//    sprintf(msg, "Active slot: %c, Target slot: %c\r\n",
//            active_slot == SLOT_A_ID ? 'A' : 'B',
//            target_slot == SLOT_A_ID ? 'A' : 'B');
//    uart_print(msg);
//
//    // Download firmware to target slot
//    if (ota_download_firmware(target_slot) != 0) {
//        uart_print("OTA download failed\r\n");
//        return -1;
//    }
//
//    // Finalize update
//    if (ota_finalize_update(target_slot) != 0) {
//        uart_print("OTA finalize failed\r\n");
//        return -1;
//    }
//
//    uart_print("OTA update complete! Rebooting...\r\n");
//    HAL_Delay(500);
//
//    // Trigger system reset
//    NVIC_SystemReset();
//
//    return 0;
//}
//
//// Download firmware from server
//int ota_download_firmware(uint8_t target_slot) {
//    int32_t ret;
//    char msg[128];
//
//    uint32_t slot_addr = (target_slot == SLOT_A_ID) ? SLOT_A_BASE : SLOT_B_BASE;
//    uint32_t slot_size = (target_slot == SLOT_A_ID) ? SLOT_A_SIZE : SLOT_B_SIZE;
//
//    uint32_t write_addr = slot_addr;
//    uint32_t fw_bytes_written = 0;
//    uint32_t fw_total_size = 0;
////    uint32_t running_crc = 0xFFFFFFFF;
//    uint32_t running_crc = 0;
//    int header_processed = 0;
//
//    firmware_header_t fw_header;
//    memset(&fw_header, 0, sizeof(firmware_header_t));
//
//    // Open socket
//    ret = socket(OTA_SOCKET_ID, Sn_MR_TCP, 0, 0);
//    if (ret != OTA_SOCKET_ID) {
//        uart_print("Socket creation failed\r\n");
//        return -1;
//    }
//
//    // Connect to server
//    uint8_t server_ip[4] = {SERVER_IP_0, SERVER_IP_1, SERVER_IP_2, SERVER_IP_3};
//    sprintf(msg, "Connecting to %d.%d.%d.%d:%d...\r\n",
//            server_ip[0], server_ip[1], server_ip[2], server_ip[3],
//            SERVER_PORT);
//    uart_print(msg);
//
//    ret = connect(OTA_SOCKET_ID, server_ip, SERVER_PORT);
//    sprintf(msg, "connect() returned: %ld\r\n", ret);
//    uart_print(msg);
//
//    if (ret != SOCK_OK) {
//        sprintf(msg, "Connection init failed, code: %ld\r\n", ret);
//        uart_print(msg);
//        close(OTA_SOCKET_ID);
//        return -1;
//    }
//
//    // Wait for connection
//    uart_print("Waiting for connection establishment...\r\n");
//    uint32_t timeout = HAL_GetTick() + 10000;
//    while (getSn_SR(OTA_SOCKET_ID) != SOCK_ESTABLISHED) {
//        uint8_t status = getSn_SR(OTA_SOCKET_ID);
//
//        if (status == SOCK_CLOSED) {
//            uart_print("Socket closed during connection\r\n");
//            close(OTA_SOCKET_ID);
//            return -1;
//        }
//
//        if (HAL_GetTick() > timeout) {
//            sprintf(msg, "Connection timeout, status: 0x%02X\r\n", status);
//            uart_print(msg);
//            close(OTA_SOCKET_ID);
//            return -1;
//        }
//        HAL_Delay(10);
//    }
//
//    uart_print("Connected!\r\n");
//
//    // Send HTTP GET request
//    char http_req[256];
//    sprintf(http_req,
//            "GET %s HTTP/1.1\r\n"
//            "Host: %d.%d.%d.%d\r\n"
//            "Connection: close\r\n\r\n",
//            SERVER_RESOURCE,
//            server_ip[0], server_ip[1], server_ip[2], server_ip[3]);
//
//    send(OTA_SOCKET_ID, (uint8_t*)http_req, strlen(http_req));
//    uart_print("HTTP GET sent\r\n");
//
//    // CRITICAL: Unlock flash BEFORE erase and write operations
//    HAL_FLASH_Unlock();
//
//    // Erase target slot
//    uart_print("Erasing target slot...\r\n");
//    if (flash_erase_slot(target_slot) != 0) {
//        HAL_FLASH_Lock();
//        close(OTA_SOCKET_ID);
//        return -1;
//    }
//
//    uart_print("Downloading firmware...\r\n");
//
//    // Receive and write firmware
//    while (1) {
//        uint16_t size = getSn_RX_RSR(OTA_SOCKET_ID);
//        uint8_t status = getSn_SR(OTA_SOCKET_ID);
//
//        if (size == 0) {
//            if (status == SOCK_CLOSED || status == SOCK_CLOSE_WAIT) {
//                uart_print("Connection closed\r\n");
//                break;
//            }
//            HAL_Delay(10);
//            continue;
//        }
//
//        if (size > RX_BUFFER_SIZE) size = RX_BUFFER_SIZE;
//
//        ret = recv(OTA_SOCKET_ID, rx_buf, size);
//        if (ret <= 0) break;
//
//        if (!header_processed) {
//            // Parse HTTP header
//            int32_t payload_offset = find_header_end(rx_buf, ret);
//            if (payload_offset < 0) {
//                uart_print("HTTP header not found\r\n");
//                goto cleanup;
//            }
//
//            // Parse firmware header
//            firmware_header_t *hdr = (firmware_header_t *)&rx_buf[payload_offset];
//
//            if (hdr->magic != FIRMWARE_MAGIC) {
//                sprintf(msg, "Invalid firmware magic: 0x%08lX\r\n", hdr->magic);
//                uart_print(msg);
//                goto cleanup;
//            }
//
//            if (hdr->size == 0 || hdr->size > slot_size) {
//                sprintf(msg, "Invalid firmware size: %lu\r\n", hdr->size);
//                uart_print(msg);
//                goto cleanup;
//            }
//
//            memcpy(&fw_header, hdr, sizeof(firmware_header_t));
//            fw_total_size = fw_header.size;
//
//            sprintf(msg, "Firmware header valid:\r\n"
//                        "  Version: %lu\r\n"
//                        "  Size: %lu bytes\r\n"
//                        "  CRC32: 0x%08lX\r\n",
//                    fw_header.version, fw_header.size, fw_header.crc32);
//            uart_print(msg);
//
//            // DEBUG: Show first 32 bytes of actual firmware data
//            uint8_t *fw_data_start = &rx_buf[payload_offset + FIRMWARE_HEADER_SIZE];
//            sprintf(msg, "First 32 bytes of firmware:\r\n");
//            uart_print(msg);
//            for (int i = 0; i < 32 && i < (ret - payload_offset - FIRMWARE_HEADER_SIZE); i += 16) {
//                sprintf(msg, "  %04X: ", i);
//                uart_print(msg);
//                for (int j = 0; j < 16 && (i+j) < 32; j++) {
//                    sprintf(msg, "%02X ", fw_data_start[i+j]);
//                    uart_print(msg);
//                }
//                uart_print("\r\n");
//            }
//
//            // Write first chunk (after header)
//            uint8_t *fw_data = &rx_buf[payload_offset + FIRMWARE_HEADER_SIZE];
//            uint32_t fw_len = ret - payload_offset - FIRMWARE_HEADER_SIZE;
//
//            if (fw_len > 0) {
//                sprintf(msg, "Writing first chunk: %lu bytes to 0x%08lX\r\n", fw_len, write_addr);
//                uart_print(msg);
//
//                if (flash_write_buffer(write_addr, fw_data, fw_len) != 0) {
//                    uart_print("Flash write failed!\r\n");
//                    goto cleanup;
//                }
//
//                // Verify what was written
//                uint32_t readback = *(volatile uint32_t *)write_addr;
//                sprintf(msg, "Readback first word: 0x%08lX\r\n", readback);
//                uart_print(msg);
//
//                running_crc = crc32_update(running_crc, fw_data, fw_len);
//                write_addr += ((fw_len + 3) & ~3UL);
//                fw_bytes_written += fw_len;
//            }
//
//            header_processed = 1;
//            uart_print("Streaming firmware data...\r\n");
//
//        } else {
//            // Write subsequent chunks
//            uint32_t remaining = fw_total_size - fw_bytes_written;
//            uint32_t write_len = (ret > remaining) ? remaining : ret;
//
//            if (write_len > 0) {
//                flash_write_buffer(write_addr, rx_buf, write_len);
//                running_crc = crc32_update(running_crc, rx_buf, write_len);
//                write_addr += ((write_len + 3) & ~3UL);
//                fw_bytes_written += write_len;
//
//                // Progress update every 10KB
//                if (fw_bytes_written % 10240 == 0 || fw_bytes_written >= fw_total_size) {
//                    sprintf(msg, "Progress: %lu / %lu bytes\r\n",
//                            fw_bytes_written, fw_total_size);
//                    uart_print(msg);
//                }
//            }
//
//            if (fw_bytes_written >= fw_total_size) {
//                uart_print("Firmware fully downloaded\r\n");
//                break;
//            }
//        }
//    }
//
//cleanup:
//    HAL_FLASH_Lock();
//    close(OTA_SOCKET_ID);
//
//    if (fw_bytes_written < fw_total_size) {
//        uart_print("Download incomplete\r\n");
//        return -1;
//    }
//
//    uart_print("Firmware fully downloaded\r\n");
//
//    // DEBUG: Check what's actually in flash at exact boundaries
//    uart_print("\r\n=== FLASH DEBUG ===\r\n");
//    sprintf(msg, "Slot address: 0x%08lX\r\n", slot_addr);
//    uart_print(msg);
//    sprintf(msg, "Firmware size: %lu bytes\r\n", fw_total_size);
//    uart_print(msg);
//    sprintf(msg, "Bytes written: %lu bytes\r\n", fw_bytes_written);
//    uart_print(msg);
//    sprintf(msg, "Write address ended at: 0x%08lX\r\n", write_addr);
//    uart_print(msg);
//
//    // Show first 32 bytes in flash
//    uint8_t *flash_bytes = (uint8_t *)slot_addr;
//    uart_print("\nFirst 32 bytes in flash:\r\n");
//    for (int i = 0; i < 32; i += 16) {
//        sprintf(msg, "  %04X: ", i);
//        uart_print(msg);
//        for (int j = 0; j < 16; j++) {
//            sprintf(msg, "%02X ", flash_bytes[i+j]);
//            uart_print(msg);
//        }
//        uart_print("\r\n");
//    }
//
//    // Show last 32 bytes in flash (around firmware end)
//    uart_print("\nLast 32 bytes around firmware end:\r\n");
//    uint32_t end_offset = fw_total_size - 16;
//    for (int i = 0; i < 32; i += 16) {
//        uint32_t offset = end_offset + i;
//        sprintf(msg, "  %04lX: ", offset);
//        uart_print(msg);
//        for (int j = 0; j < 16 && (offset + j) < (fw_total_size + 16); j++) {
//            sprintf(msg, "%02X ", flash_bytes[offset + j]);
//            uart_print(msg);
//        }
//        uart_print("\r\n");
//    }
//    uart_print("==================\r\n\r\n");
//
//    // Calculate CRC from flash (not from received data)
//    uart_print("Calculating CRC from flash...\r\n");
//    uint32_t flash_crc = flash_calculate_crc32(slot_addr, fw_total_size);
//
//    sprintf(msg, "Verifying firmware CRC...\r\n"
//                "  Expected: 0x%08lX\r\n"
//                "  Calculated: 0x%08lX\r\n",
//            fw_header.crc32, flash_crc);
//    uart_print(msg);
//
//    if (flash_crc != fw_header.crc32) {
//        uart_print("CRC mismatch!\r\n");
//
//        // Debug: Compare with running CRC
//        sprintf(msg, "  Running CRC was: 0x%08lX\r\n", running_crc);
//        uart_print(msg);
//
//        return -1;
//    }
//
//    uart_print("CRC verification passed\r\n");
//
//    // DEBUG: Verify what's actually in flash
//    uart_print("\r\nVerifying flash content...\r\n");
//    uint32_t *flash_ptr = (uint32_t *)slot_addr;
//    sprintf(msg, "First 32 bytes at 0x%08lX:\r\n", slot_addr);
//    uart_print(msg);
//    for (int i = 0; i < 8; i++) {
//        sprintf(msg, "  [%04X] 0x%08lX\r\n", i*4, flash_ptr[i]);
//        uart_print(msg);
//    }
//
//    // Check if flash was actually written
//    if (flash_ptr[0] == 0x00000000 && flash_ptr[1] == 0x00000000) {
//        uart_print("ERROR: Flash still contains zeros after write!\r\n");
//        return -1;
//    } else if (flash_ptr[0] == 0xFFFFFFFF && flash_ptr[1] == 0xFFFFFFFF) {
//        uart_print("ERROR: Flash still erased after write!\r\n");
//        return -1;
//    } else {
//        uart_print("Flash write verified OK\r\n");
//    }
//
//    // Write metadata for the new firmware
//    slot_metadata_t slot_meta;
//    slot_meta.magic = METADATA_MAGIC;
//    slot_meta.version = fw_header.version;
//    slot_meta.size = fw_header.size;
//    slot_meta.crc32 = fw_header.crc32;
//    slot_meta.boot_count = 0;
//    slot_meta.state = SLOT_STATE_TESTING;
//
//    if (metadata_update_slot(target_slot, &slot_meta) != 0) {
//        uart_print("Failed to write slot metadata\r\n");
//        return -1;
//    }
//
//    uart_print("Metadata updated\r\n");
//
//    return 0;
//}
//
//// Finalize OTA update
//int ota_finalize_update(uint8_t slot_id) {
//    // Set target slot as active
//    if (metadata_set_active_slot(slot_id) != 0) {
//        uart_print("Failed to set active slot\r\n");
//        return -1;
//    }
//
//    char msg[64];
//    sprintf(msg, "Active slot set to %c\r\n",
//            slot_id == SLOT_A_ID ? 'A' : 'B');
//    uart_print(msg);
//
//    return 0;
//}

#include "ota_manager.h"
#include "metadata_manager.h"
#include "flash_manager.h"
#include "socket.h"
#include <string.h>
#include <stdio.h>

extern UART_HandleTypeDef huart1;

static uint8_t rx_buf[RX_BUFFER_SIZE];

static void uart_print(const char *s) {
    HAL_UART_Transmit(&huart1, (uint8_t*)s, strlen(s), HAL_MAX_DELAY);
}

// Find end of HTTP header
static int32_t find_header_end(uint8_t *buf, uint32_t len) {
    if (len < 4) return -1;

    for (uint32_t i = 0; i <= len - 4; i++) {
        if (buf[i] == 0x0D && buf[i+1] == 0x0A &&
            buf[i+2] == 0x0D && buf[i+3] == 0x0A) {
            return (int32_t)(i + 4);
        }
    }
    return -1;
}

// Main OTA update function - State-Aware Version
int ota_perform_update(void) {
    uart_print("\r\n========== OTA UPDATE ==========\r\n");

    bootloader_metadata_t meta;
    uint8_t target_slot;
    char msg[128];

    if (metadata_read(&meta) != 0) {
        uart_print("Failed to read metadata\r\n");
        return -1;
    }

    /* ============================================================
     * SMART TARGET SELECTION LOGIC
     * Ensures we don't overwrite the "Golden Image" or running code
     * ============================================================ */

    // 1. If everything is empty (first run), use A
    if (meta.slot_a.state == SLOT_STATE_EMPTY && meta.slot_b.state == SLOT_STATE_EMPTY) {
        target_slot = SLOT_A_ID;
        uart_print("Initial install: Targeting Slot A\r\n");
    }
    // 2. If Slot B is specifically marked INVALID, overwrite it
    else if (meta.slot_b.state == SLOT_STATE_INVALID) {
        target_slot = SLOT_B_ID;
        uart_print("Slot B is INVALID: Targeting Slot B for repair\r\n");
    }
    // 3. If Slot A is specifically marked INVALID, overwrite it
    else if (meta.slot_a.state == SLOT_STATE_INVALID) {
        target_slot = SLOT_A_ID;
        uart_print("Slot A is INVALID: Targeting Slot A for repair\r\n");
    }
    // 4. If one slot is EMPTY, use it
    else if (meta.slot_a.state == SLOT_STATE_EMPTY) {
        target_slot = SLOT_A_ID;
        uart_print("Slot A is empty: Targeting Slot A\r\n");
    }
    else if (meta.slot_b.state == SLOT_STATE_EMPTY) {
        target_slot = SLOT_B_ID;
        uart_print("Slot B is empty: Targeting Slot B\r\n");
    }
    // 5. Normal Swap logic: Overwrite the one we AREN'T using
    else {
        // If we are currently running the rollback (Active=B but B is faulty),
        // we must overwrite B, even if the 'active_slot' variable says B.
        uint8_t current_active = metadata_get_active_slot();

        if (current_active == SLOT_B_ID) {
            target_slot = (meta.slot_b.state == SLOT_STATE_VALID) ? SLOT_A_ID : SLOT_B_ID;
        } else {
            target_slot = (meta.slot_a.state == SLOT_STATE_VALID) ? SLOT_B_ID : SLOT_A_ID;
        }

        sprintf(msg, "Active Slot: %c, Target Slot: %c\r\n",
                current_active == SLOT_A_ID ? 'A' : 'B',
                target_slot == SLOT_A_ID ? 'A' : 'B');
        uart_print(msg);
    }

    /* ============================================================
     * EXECUTION PHASE
     * ============================================================ */

    // Download firmware to target slot
    if (ota_download_firmware(target_slot) != 0) {
        uart_print("OTA download failed\r\n");
        // Optional: Mark the attempted slot as INVALID if download was partial
        return -1;
    }

    // Finalize update (Sets the new slot as ACTIVE and state as TESTING)
    if (ota_finalize_update(target_slot) != 0) {
        uart_print("OTA finalize failed\r\n");
        return -1;
    }

    uart_print("OTA update complete! Rebooting into new firmware...\r\n");
    HAL_Delay(1000);

    // Trigger system reset
    NVIC_SystemReset();

    return 0;
}

// Download firmware from server
int ota_download_firmware(uint8_t target_slot) {
    int32_t ret;
    char msg[128];

    uint32_t slot_addr = (target_slot == SLOT_A_ID) ? SLOT_A_BASE : SLOT_B_BASE;
    uint32_t slot_size = (target_slot == SLOT_A_ID) ? SLOT_A_SIZE : SLOT_B_SIZE;

    uint32_t write_addr = slot_addr;
    uint32_t fw_bytes_written = 0;
    uint32_t fw_total_size = 0;
    uint32_t running_crc = 0xFFFFFFFF;
    int header_processed = 0;

    firmware_header_t fw_header;
    memset(&fw_header, 0, sizeof(firmware_header_t));

    // Open socket
    ret = socket(OTA_SOCKET_ID, Sn_MR_TCP, 0, 0);
    if (ret != OTA_SOCKET_ID) {
        uart_print("Socket creation failed\r\n");
        return -1;
    }

    // Connect to server
    uint8_t server_ip[4] = {SERVER_IP_0, SERVER_IP_1, SERVER_IP_2, SERVER_IP_3};
    sprintf(msg, "Connecting to %d.%d.%d.%d:%d...\r\n",
            server_ip[0], server_ip[1], server_ip[2], server_ip[3],
            SERVER_PORT);
    uart_print(msg);

    ret = connect(OTA_SOCKET_ID, server_ip, SERVER_PORT);
    sprintf(msg, "connect() returned: %ld\r\n", ret);
    uart_print(msg);

    if (ret != SOCK_OK) {
        sprintf(msg, "Connection init failed, code: %ld\r\n", ret);
        uart_print(msg);
        close(OTA_SOCKET_ID);
        return -1;
    }

    // Wait for connection
    uart_print("Waiting for connection establishment...\r\n");
    uint32_t timeout = HAL_GetTick() + 10000;
    while (getSn_SR(OTA_SOCKET_ID) != SOCK_ESTABLISHED) {
        uint8_t status = getSn_SR(OTA_SOCKET_ID);

        if (status == SOCK_CLOSED) {
            uart_print("Socket closed during connection\r\n");
            close(OTA_SOCKET_ID);
            return -1;
        }

        if (HAL_GetTick() > timeout) {
            sprintf(msg, "Connection timeout, status: 0x%02X\r\n", status);
            uart_print(msg);
            close(OTA_SOCKET_ID);
            return -1;
        }
        HAL_Delay(10);
    }

    uart_print("Connected!\r\n");

    // Send HTTP GET request
    char http_req[256];
    sprintf(http_req,
            "GET %s HTTP/1.1\r\n"
            "Host: %d.%d.%d.%d\r\n"
            "Connection: close\r\n\r\n",
            SERVER_RESOURCE,
            server_ip[0], server_ip[1], server_ip[2], server_ip[3]);

    send(OTA_SOCKET_ID, (uint8_t*)http_req, strlen(http_req));
    uart_print("HTTP GET sent\r\n");

    // CRITICAL: Unlock flash BEFORE erase and write operations
    HAL_FLASH_Unlock();

    // Erase target slot
    uart_print("Erasing target slot...\r\n");
    if (flash_erase_slot(target_slot) != 0) {
        HAL_FLASH_Lock();
        close(OTA_SOCKET_ID);
        return -1;
    }

    uart_print("Downloading firmware...\r\n");

    // Receive and write firmware
    while (1) {
        uint16_t size = getSn_RX_RSR(OTA_SOCKET_ID);
        uint8_t status = getSn_SR(OTA_SOCKET_ID);

        if (size == 0) {
            if (status == SOCK_CLOSED || status == SOCK_CLOSE_WAIT) {
                uart_print("Connection closed\r\n");
                break;
            }
            HAL_Delay(10);
            continue;
        }

        if (size > RX_BUFFER_SIZE) size = RX_BUFFER_SIZE;

        ret = recv(OTA_SOCKET_ID, rx_buf, size);
        if (ret <= 0) break;

        if (!header_processed) {
            // Parse HTTP header
            int32_t payload_offset = find_header_end(rx_buf, ret);
            if (payload_offset < 0) {
                uart_print("HTTP header not found\r\n");
                goto cleanup;
            }

            // Parse firmware header
            firmware_header_t *hdr = (firmware_header_t *)&rx_buf[payload_offset];

            if (hdr->magic != FIRMWARE_MAGIC) {
                sprintf(msg, "Invalid firmware magic: 0x%08lX\r\n", hdr->magic);
                uart_print(msg);
                goto cleanup;
            }

            if (hdr->size == 0 || hdr->size > slot_size) {
                sprintf(msg, "Invalid firmware size: %lu\r\n", hdr->size);
                uart_print(msg);
                goto cleanup;
            }

            memcpy(&fw_header, hdr, sizeof(firmware_header_t));
            fw_total_size = fw_header.size;

            sprintf(msg, "Firmware header valid:\r\n"
                        "  Version: %lu\r\n"
                        "  Size: %lu bytes\r\n"
                        "  CRC32: 0x%08lX\r\n",
                    fw_header.version, fw_header.size, fw_header.crc32);
            uart_print(msg);

            // DEBUG: Show first 32 bytes of actual firmware data
            uint8_t *fw_data_start = &rx_buf[payload_offset + FIRMWARE_HEADER_SIZE];
            sprintf(msg, "First 32 bytes of firmware:\r\n");
            uart_print(msg);
            for (int i = 0; i < 32 && i < (ret - payload_offset - FIRMWARE_HEADER_SIZE); i += 16) {
                sprintf(msg, "  %04X: ", i);
                uart_print(msg);
                for (int j = 0; j < 16 && (i+j) < 32; j++) {
                    sprintf(msg, "%02X ", fw_data_start[i+j]);
                    uart_print(msg);
                }
                uart_print("\r\n");
            }

            // Write first chunk (after header)
            uint8_t *fw_data = &rx_buf[payload_offset + FIRMWARE_HEADER_SIZE];
            uint32_t fw_len = ret - payload_offset - FIRMWARE_HEADER_SIZE;

            if (fw_len > 0) {
                sprintf(msg, "Writing first chunk: %lu bytes to 0x%08lX\r\n", fw_len, write_addr);
                uart_print(msg);

                if (flash_write_buffer(write_addr, fw_data, fw_len) != 0) {
                    uart_print("Flash write failed!\r\n");
                    goto cleanup;
                }

                // Verify what was written
                uint32_t readback = *(volatile uint32_t *)write_addr;
                sprintf(msg, "Readback first word: 0x%08lX\r\n", readback);
                uart_print(msg);

                running_crc = crc32_update(running_crc, fw_data, fw_len);
                write_addr += ((fw_len + 3) & ~3UL);
                fw_bytes_written += fw_len;
            }

            header_processed = 1;
            uart_print("Streaming firmware data...\r\n");

            // --- START OF VECTOR TABLE SANITY CHECK ---
            uint32_t *vt = (uint32_t *)fw_data_start;
            uint32_t initial_sp = vt[0];
            uint32_t reset_handler = vt[1];

            // 1. Check if Stack Pointer is in RAM (Typical STM32L1 RAM starts at 0x20000000)
            if (initial_sp < 0x20000000 || initial_sp > 0x20014000) { // Adjust 0x20014000 to your chip's RAM end
                uart_print("ERROR: Invalid Stack Pointer in firmware!\r\n");
                goto cleanup;
            }

            // 2. Check if Reset Handler points inside the TARGET slot
            if (reset_handler < write_addr || reset_handler > (write_addr + slot_size)) {
                sprintf(msg, "ERROR: Firmware NOT compiled for this slot!\r\n"
                             "Target Slot Base: 0x%08lX\r\n"
                             "Firmware Reset Vector: 0x%08lX\r\n",
                             write_addr, reset_handler);
                uart_print(msg);
                goto cleanup;
            }
            uart_print("Vector Table Sanity Check: PASSED\r\n");
            // --- END OF VECTOR TABLE SANITY CHECK ---

        } else {
            // Write subsequent chunks
            uint32_t remaining = fw_total_size - fw_bytes_written;
            uint32_t write_len = (ret > remaining) ? remaining : ret;

            if (write_len > 0) {
                flash_write_buffer(write_addr, rx_buf, write_len);
                running_crc = crc32_update(running_crc, rx_buf, write_len);
                write_addr += ((write_len + 3) & ~3UL);
                fw_bytes_written += write_len;

                // Progress update every 10KB
                if (fw_bytes_written % 10240 == 0 || fw_bytes_written >= fw_total_size) {
                    sprintf(msg, "Progress: %lu / %lu bytes\r\n",
                            fw_bytes_written, fw_total_size);
                    uart_print(msg);
                }
            }

            if (fw_bytes_written >= fw_total_size) {
                uart_print("Firmware fully downloaded\r\n");
                break;
            }
        }
    }

cleanup:
    HAL_FLASH_Lock();
    close(OTA_SOCKET_ID);

    if (fw_bytes_written < fw_total_size) {
        uart_print("Download incomplete\r\n");
        return -1;
    }

    uart_print("Firmware fully downloaded\r\n");

    // DEBUG: Check what's actually in flash at exact boundaries
    uart_print("\r\n=== FLASH DEBUG ===\r\n");
    sprintf(msg, "Slot address: 0x%08lX\r\n", slot_addr);
    uart_print(msg);
    sprintf(msg, "Firmware size: %lu bytes\r\n", fw_total_size);
    uart_print(msg);
    sprintf(msg, "Bytes written: %lu bytes\r\n", fw_bytes_written);
    uart_print(msg);
    sprintf(msg, "Write address ended at: 0x%08lX\r\n", write_addr);
    uart_print(msg);

    // Show first 32 bytes in flash
    uint8_t *flash_bytes = (uint8_t *)slot_addr;
    uart_print("\nFirst 32 bytes in flash:\r\n");
    for (int i = 0; i < 32; i += 16) {
        sprintf(msg, "  %04X: ", i);
        uart_print(msg);
        for (int j = 0; j < 16; j++) {
            sprintf(msg, "%02X ", flash_bytes[i+j]);
            uart_print(msg);
        }
        uart_print("\r\n");
    }

    // Show last 32 bytes in flash (around firmware end)
    uart_print("\nLast 32 bytes around firmware end:\r\n");
    uint32_t end_offset = fw_total_size - 16;
    for (int i = 0; i < 32; i += 16) {
        uint32_t offset = end_offset + i;
        sprintf(msg, "  %04lX: ", offset);
        uart_print(msg);
        for (int j = 0; j < 16 && (offset + j) < (fw_total_size + 16); j++) {
            sprintf(msg, "%02X ", flash_bytes[offset + j]);
            uart_print(msg);
        }
        uart_print("\r\n");
    }
    uart_print("==================\r\n\r\n");

    // Calculate CRC from flash (not from received data)
    uart_print("Calculating CRC from flash...\r\n");
    uint32_t flash_crc = flash_calculate_crc32(slot_addr, fw_total_size);

    sprintf(msg, "Verifying firmware CRC...\r\n"
                "  Expected: 0x%08lX\r\n"
                "  Calculated: 0x%08lX\r\n",
            fw_header.crc32, flash_crc);
    uart_print(msg);

    if (flash_crc != fw_header.crc32) {
        uart_print("CRC mismatch!\r\n");

        // Debug: Compare with running CRC
        sprintf(msg, "  Running CRC was: 0x%08lX\r\n", running_crc);
        uart_print(msg);

        return -1;
    }

    uart_print("CRC verification passed\r\n");

    // DEBUG: Verify what's actually in flash
    uart_print("\r\nVerifying flash content...\r\n");
    uint32_t *flash_ptr = (uint32_t *)slot_addr;
    sprintf(msg, "First 32 bytes at 0x%08lX:\r\n", slot_addr);
    uart_print(msg);
    for (int i = 0; i < 8; i++) {
        sprintf(msg, "  [%04X] 0x%08lX\r\n", i*4, flash_ptr[i]);
        uart_print(msg);
    }

    // Check if flash was actually written
    if (flash_ptr[0] == 0x00000000 && flash_ptr[1] == 0x00000000) {
        uart_print("ERROR: Flash still contains zeros after write!\r\n");
        return -1;
    } else if (flash_ptr[0] == 0xFFFFFFFF && flash_ptr[1] == 0xFFFFFFFF) {
        uart_print("ERROR: Flash still erased after write!\r\n");
        return -1;
    } else {
        uart_print("Flash write verified OK\r\n");
    }

    // Write metadata for the new firmware
    slot_metadata_t slot_meta;
    slot_meta.magic = METADATA_MAGIC;
    slot_meta.version = fw_header.version;
    slot_meta.size = fw_header.size;
    slot_meta.crc32 = fw_header.crc32;
    slot_meta.boot_count = 0;
    slot_meta.state = SLOT_STATE_TESTING;

    if (metadata_update_slot(target_slot, &slot_meta) != 0) {
        uart_print("Failed to write slot metadata\r\n");
        return -1;
    }

    uart_print("Metadata updated\r\n");

    return 0;
}

// Finalize OTA update
int ota_finalize_update(uint8_t slot_id) {
    // Set target slot as active
    if (metadata_set_active_slot(slot_id) != 0) {
        uart_print("Failed to set active slot\r\n");
        return -1;
    }

    char msg[64];
    sprintf(msg, "Active slot set to %c\r\n",
            slot_id == SLOT_A_ID ? 'A' : 'B');
    uart_print(msg);

    return 0;
}
