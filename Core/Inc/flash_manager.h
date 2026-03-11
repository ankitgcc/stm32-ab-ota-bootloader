/*
 * flash_manager.h
 *
 *  Created on: Dec 24, 2025
 *      Author: ankitgote
 */

#ifndef FLASH_MANAGER_H
#define FLASH_MANAGER_H

#include "config.h"
#include "stm32l1xx_hal.h"

/* ============================================================
 *  FLASH MANAGER API
 * ============================================================ */

// Erase flash pages starting from address
int flash_erase_pages(uint32_t start_addr, uint32_t num_pages);

// Write buffer to flash (handles word alignment)
int flash_write_buffer(uint32_t addr, const uint8_t *buf, uint32_t len);

// Read from flash
void flash_read_buffer(uint32_t addr, uint8_t *buf, uint32_t len);

// Erase entire slot
int flash_erase_slot(uint8_t slot_id);

// Calculate CRC32 of data in flash
uint32_t flash_calculate_crc32(uint32_t addr, uint32_t len);

// Verify CRC of slot
int flash_verify_slot_crc(uint8_t slot_id);

// CRC32 helper (incremental)
uint32_t crc32_update(uint32_t crc, const uint8_t *data, uint32_t len);

#endif // FLASH_MANAGER_H
