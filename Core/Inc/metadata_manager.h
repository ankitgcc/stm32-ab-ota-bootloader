/*
 * metadata_manager.h
 *
 *  Created on: Dec 24, 2025
 *      Author: ankitgote
 */

#ifndef METADATA_MANAGER_H
#define METADATA_MANAGER_H

#include "config.h"

/* ============================================================
 *  METADATA MANAGER API
 * ============================================================ */

// Initialize metadata (call once at bootloader startup)
int metadata_init(void);

// Read entire metadata structure
int metadata_read(bootloader_metadata_t *meta);

// Write entire metadata structure
int metadata_write(const bootloader_metadata_t *meta);

// Get metadata for specific slot
int metadata_get_slot(uint8_t slot_id, slot_metadata_t *slot_meta);

// Update metadata for specific slot
int metadata_update_slot(uint8_t slot_id, const slot_metadata_t *slot_meta);

// Set active slot
int metadata_set_active_slot(uint8_t slot_id);

// Get active slot
uint8_t metadata_get_active_slot(void);

// Increment boot count for a slot
int metadata_increment_boot_count(uint8_t slot_id);

// Mark slot as valid
int metadata_mark_slot_valid(uint8_t slot_id);

// Mark slot as invalid
int metadata_mark_slot_invalid(uint8_t slot_id);

// Mark slot as testing
int metadata_mark_slot_testing(uint8_t slot_id);

// Check if metadata is initialized
int metadata_is_initialized(void);

// Factory reset metadata
int metadata_factory_reset(void);

// Print metadata status (for debugging)
void metadata_print_status(void);

#endif // METADATA_MANAGER_H
