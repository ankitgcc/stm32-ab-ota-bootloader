/*
 * ota_manager.h
 *
 *  Created on: Dec 24, 2025
 *      Author: ankitgote
 */

#ifndef OTA_MANAGER_H
#define OTA_MANAGER_H

#include "config.h"

/* ============================================================
 *  OTA MANAGER API
 * ============================================================ */

// Perform OTA update - downloads firmware and writes to inactive slot
int ota_perform_update(void);

// Download firmware from server via HTTP GET
int ota_download_firmware(uint8_t target_slot);

// Verify downloaded firmware
int ota_verify_firmware(uint8_t slot_id, const firmware_header_t *header);

// Finalize OTA update (set slot to TESTING, switch active)
int ota_finalize_update(uint8_t slot_id);

#endif // OTA_MANAGER_H
