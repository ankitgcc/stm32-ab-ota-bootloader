/*
 * network_manager.h
 *
 *  Created on: Dec 24, 2025
 *      Author: ankitgote
 */

#ifndef NETWORK_MANAGER_H
#define NETWORK_MANAGER_H

#include "config.h"
#include "wizchip_conf.h"
#include "main.h"

/* ============================================================
 *  NETWORK MANAGER API
 * ============================================================ */

// Initialize W5500 and network stack
int network_init(SPI_HandleTypeDef *hspi);

// Wait for Ethernet link to come up
int network_wait_for_link(uint32_t timeout_ms);

// Initialize and run DHCP to get IP address
int network_dhcp_init(void);

// Run DHCP state machine (call periodically)
void network_dhcp_run(void);

// Check if we have a valid IP address
int network_is_ready(void);

// Get current network info
void network_get_info(wiz_NetInfo *info);

// Print network status
void network_print_status(void);

#endif // NETWORK_MANAGER_H
