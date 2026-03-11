/*
 * boot_manager.h
 *
 *  Created on: Dec 24, 2025
 *      Author: ankitgote
 */

#ifndef BOOT_MANAGER_H
#define BOOT_MANAGER_H

#include "config.h"

/* ============================================================
 *  BOOT MANAGER API
 * ============================================================ */

// Main boot decision logic
void boot_manager_run(void);

// Determine which slot to boot
uint8_t boot_manager_select_slot(void);

// Validate slot before booting
int boot_manager_validate_slot(uint8_t slot_id);

// Check vector table sanity
int boot_manager_check_vector_table(uint32_t slot_addr);

// Jump to application in specified slot
void boot_manager_jump_to_app(uint8_t slot_id);

// Handle boot failure and rollback
void boot_manager_handle_boot_failure(uint8_t slot_id);

// Check if any valid firmware exists
int boot_manager_has_valid_firmware(void);

#endif // BOOT_MANAGER_H
