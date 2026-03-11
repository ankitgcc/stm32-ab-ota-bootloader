/*
 * metadata_manager.c
 *
 *  Created on: Dec 24, 2025
 *      Author: ankitgote
 */

#include "metadata_manager.h"
#include "flash_manager.h"
#include <string.h>
#include <stdio.h>

extern UART_HandleTypeDef huart1;

// Helper function for UART prints
static void uart_print(const char *s) {
    HAL_UART_Transmit(&huart1, (uint8_t*)s, strlen(s), HAL_MAX_DELAY);
}

// Initialize metadata - create default if not present
int metadata_init(void) {
    bootloader_metadata_t meta;

    // Try to read existing metadata
    if (metadata_read(&meta) == 0) {
        // Check if it's valid
        if (meta.slot_a.magic == METADATA_MAGIC ||
            meta.slot_b.magic == METADATA_MAGIC) {
            uart_print("Metadata found and valid\r\n");
            return 0;
        }
    }

    // No valid metadata, create default
    uart_print("Creating default metadata...\r\n");
    return metadata_factory_reset();
}

// Read entire metadata from flash
int metadata_read(bootloader_metadata_t *meta) {
    if (!meta) return -1;

    bootloader_metadata_t *flash_meta = (bootloader_metadata_t *)METADATA_BASE;
    memcpy(meta, flash_meta, sizeof(bootloader_metadata_t));

    return 0;
}

// Write entire metadata to flash
int metadata_write(const bootloader_metadata_t *meta) {
//    if (!meta) return -1;
    if (!meta || meta->slot_a.magic != METADATA_MAGIC) {
            uart_print("ERROR: Refusing to write invalid metadata structure!\r\n");
            return -1;
        }

    HAL_FLASH_Unlock();

    // Erase metadata page
    if (flash_erase_pages(METADATA_BASE, 1) != 0) {
        HAL_FLASH_Lock();
        return -1;
    }

    // Write metadata
    uint32_t *src = (uint32_t *)meta;
    uint32_t addr = METADATA_BASE;
    uint32_t words = sizeof(bootloader_metadata_t) / 4;

    for (uint32_t i = 0; i < words; i++) {
        if (HAL_FLASH_Program(FLASH_TYPEPROGRAM_WORD, addr, src[i]) != HAL_OK) {
            HAL_FLASH_Lock();
            return -1;
        }
        addr += 4;
    }

    HAL_FLASH_Lock();
    return 0;
}

// Get metadata for specific slot
int metadata_get_slot(uint8_t slot_id, slot_metadata_t *slot_meta) {
    if (!slot_meta || slot_id >= MAX_SLOTS) return -1;

    bootloader_metadata_t meta;
    if (metadata_read(&meta) != 0) return -1;

    if (slot_id == SLOT_A_ID) {
        memcpy(slot_meta, &meta.slot_a, sizeof(slot_metadata_t));
    } else {
        memcpy(slot_meta, &meta.slot_b, sizeof(slot_metadata_t));
    }

    return 0;
}

// Update metadata for specific slot
int metadata_update_slot(uint8_t slot_id, const slot_metadata_t *slot_meta) {
    if (!slot_meta || slot_id >= MAX_SLOTS) return -1;

    bootloader_metadata_t meta;
    if (metadata_read(&meta) != 0) return -1;

    if (slot_id == SLOT_A_ID) {
        memcpy(&meta.slot_a, slot_meta, sizeof(slot_metadata_t));
    } else {
        memcpy(&meta.slot_b, slot_meta, sizeof(slot_metadata_t));
    }

    return metadata_write(&meta);
}

// Set active slot
int metadata_set_active_slot(uint8_t slot_id) {
    if (slot_id >= MAX_SLOTS) return -1;

    bootloader_metadata_t meta;
    if (metadata_read(&meta) != 0) return -1;

    meta.active_slot = slot_id;

    return metadata_write(&meta);
}

// Get active slot
uint8_t metadata_get_active_slot(void) {
    bootloader_metadata_t meta;
    if (metadata_read(&meta) != 0) return SLOT_A_ID; // Default to Slot A

    if (meta.active_slot >= MAX_SLOTS) return SLOT_A_ID;
    return meta.active_slot;
}

// Increment boot count for a slot
int metadata_increment_boot_count(uint8_t slot_id) {
    if (slot_id >= MAX_SLOTS) return -1;

    bootloader_metadata_t meta;
    if (metadata_read(&meta) != 0) return -1;

    if (slot_id == SLOT_A_ID) {
        meta.slot_a.boot_count++;
    } else {
        meta.slot_b.boot_count++;
    }

    return metadata_write(&meta);
}

// Mark slot as valid
int metadata_mark_slot_valid(uint8_t slot_id) {
    if (slot_id >= MAX_SLOTS) return -1;

    bootloader_metadata_t meta;
    if (metadata_read(&meta) != 0) return -1;

    if (slot_id == SLOT_A_ID) {
        meta.slot_a.state = SLOT_STATE_VALID;
        meta.slot_a.boot_count = 0;
    } else {
        meta.slot_b.state = SLOT_STATE_VALID;
        meta.slot_b.boot_count = 0;
    }

    meta.last_valid_slot = slot_id;

    return metadata_write(&meta);
}

// Mark slot as invalid
int metadata_mark_slot_invalid(uint8_t slot_id) {
    if (slot_id >= MAX_SLOTS) return -1;

    bootloader_metadata_t meta;
    if (metadata_read(&meta) != 0) return -1;

    if (slot_id == SLOT_A_ID) {
        meta.slot_a.state = SLOT_STATE_INVALID;
    } else {
        meta.slot_b.state = SLOT_STATE_INVALID;
    }

    return metadata_write(&meta);
}

// Mark slot as testing
int metadata_mark_slot_testing(uint8_t slot_id) {
    if (slot_id >= MAX_SLOTS) return -1;

    bootloader_metadata_t meta;
    if (metadata_read(&meta) != 0) return -1;

    if (slot_id == SLOT_A_ID) {
        meta.slot_a.state = SLOT_STATE_TESTING;
        meta.slot_a.boot_count = 0;
    } else {
        meta.slot_b.state = SLOT_STATE_TESTING;
        meta.slot_b.boot_count = 0;
    }

    return metadata_write(&meta);
}

// Check if metadata is initialized
int metadata_is_initialized(void) {
    bootloader_metadata_t meta;
    if (metadata_read(&meta) != 0) return 0;

    return (meta.slot_a.magic == METADATA_MAGIC ||
            meta.slot_b.magic == METADATA_MAGIC);
}

// Factory reset metadata
int metadata_factory_reset(void) {
    bootloader_metadata_t meta;
    memset(&meta, 0, sizeof(bootloader_metadata_t));

    // Initialize Slot A as VALID (golden image)
    meta.slot_a.magic = METADATA_MAGIC;
    meta.slot_a.state = SLOT_STATE_EMPTY; //new
    meta.slot_a.boot_count = 0;
    meta.slot_a.version = 1;
    meta.slot_a.size = 0;
    meta.slot_a.crc32 = 0;

    // Initialize Slot B as EMPTY
    meta.slot_b.magic = METADATA_MAGIC;
    meta.slot_b.state = SLOT_STATE_EMPTY;
    meta.slot_b.boot_count = 0;
    meta.slot_b.version = 0;
    meta.slot_b.size = 0;
    meta.slot_b.crc32 = 0;

    // Set Slot A as active and last valid
    meta.active_slot = SLOT_A_ID;
    meta.last_valid_slot = SLOT_A_ID;

    return metadata_write(&meta);
}

// Print metadata status
void metadata_print_status(void) {
    bootloader_metadata_t meta;
    char buf[128];

    if (metadata_read(&meta) != 0) {
        uart_print("Failed to read metadata\r\n");
        return;
    }

    uart_print("\r\n===== METADATA STATUS =====\r\n");

    sprintf(buf, "Active Slot: %s\r\n",
            meta.active_slot == SLOT_A_ID ? "A" : "B");
    uart_print(buf);

    sprintf(buf, "Last Valid Slot: %s\r\n\r\n",
            meta.last_valid_slot == SLOT_A_ID ? "A" : "B");
    uart_print(buf);

    // Slot A
    uart_print("--- SLOT A ---\r\n");
    sprintf(buf, "State: %s\r\n",
            meta.slot_a.state == SLOT_STATE_VALID ? "VALID" :
            meta.slot_a.state == SLOT_STATE_TESTING ? "TESTING" :
            meta.slot_a.state == SLOT_STATE_INVALID ? "INVALID" : "EMPTY");
    uart_print(buf);

    sprintf(buf, "Version: %lu\r\n", meta.slot_a.version);
    uart_print(buf);

    sprintf(buf, "Size: %lu bytes\r\n", meta.slot_a.size);
    uart_print(buf);

    sprintf(buf, "CRC32: 0x%08lX\r\n", meta.slot_a.crc32);
    uart_print(buf);

    sprintf(buf, "Boot Count: %lu\r\n\r\n", meta.slot_a.boot_count);
    uart_print(buf);

    // Slot B
    uart_print("--- SLOT B ---\r\n");
    sprintf(buf, "State: %s\r\n",
            meta.slot_b.state == SLOT_STATE_VALID ? "VALID" :
            meta.slot_b.state == SLOT_STATE_TESTING ? "TESTING" :
            meta.slot_b.state == SLOT_STATE_INVALID ? "INVALID" : "EMPTY");
    uart_print(buf);

    sprintf(buf, "Version: %lu\r\n", meta.slot_b.version);
    uart_print(buf);

    sprintf(buf, "Size: %lu bytes\r\n", meta.slot_b.size);
    uart_print(buf);

    sprintf(buf, "CRC32: 0x%08lX\r\n", meta.slot_b.crc32);
    uart_print(buf);

    sprintf(buf, "Boot Count: %lu\r\n", meta.slot_b.boot_count);
    uart_print(buf);

    uart_print("===========================\r\n\r\n");
}
