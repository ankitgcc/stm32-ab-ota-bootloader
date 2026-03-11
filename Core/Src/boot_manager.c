/*
 * boot_manager.c
 *
 *  Created on: Dec 24, 2025
 *      Author: ankitgote
 */

#include "boot_manager.h"
#include "metadata_manager.h"
#include "flash_manager.h"
#include "stm32l1xx_hal.h"
#include <stdio.h>
#include <string.h>


extern UART_HandleTypeDef huart1;

typedef void (*app_entry_t)(void);

static void uart_print(const char *s) {
    HAL_UART_Transmit(&huart1, (uint8_t*)s, strlen(s), HAL_MAX_DELAY);
}


// Check if Slot A is truly empty (all 0xFF)
static int is_slot_empty(uint32_t slot_addr, uint32_t check_size) {
    uint8_t *ptr = (uint8_t *)slot_addr;

    // Check first 1KB - if it's all 0xFF, slot is empty
    if (check_size > 1024) check_size = 1024;

    for (uint32_t i = 0; i < check_size; i++) {
        if (ptr[i] != 0xFF) {
            return 0; // Not empty
        }
    }
    return 1; // Empty
}

// Add this function to boot_manager.c and declare in boot_manager.h
//void boot_manager_first_boot_check(void) {
//    bootloader_metadata_t meta;
//
//    if (metadata_read(&meta) != 0) {
//        uart_print("Cannot read metadata\r\n");
//        return;
//    }
//
//    // Check if Slot A is marked VALID but actually empty
//    if (meta.slot_a.state == SLOT_STATE_VALID &&
//        meta.slot_a.size == 0) {
//
//        uart_print("Slot A marked VALID but size is 0\r\n");
//
//        // Check if flash is actually empty
//        if (is_slot_empty(SLOT_A_BASE, 1024)) {
//            uart_print("Slot A flash is empty - marking as EMPTY\r\n");
//            metadata_mark_slot_invalid(SLOT_A_ID);
//
//            // Update state to EMPTY
//            meta.slot_a.state = SLOT_STATE_EMPTY;
//            metadata_update_slot(SLOT_A_ID, &meta.slot_a);
//        }
//    }
//
//    // Check if both slots are invalid/empty
//    if ((meta.slot_a.state == SLOT_STATE_INVALID ||
//         meta.slot_a.state == SLOT_STATE_EMPTY) &&
//        (meta.slot_b.state == SLOT_STATE_INVALID ||
//         meta.slot_b.state == SLOT_STATE_EMPTY)) {
//
//        uart_print("\r\n");
//        uart_print("====================================\r\n");
//        uart_print("  NO VALID FIRMWARE FOUND\r\n");
//        uart_print("====================================\r\n");
//        uart_print("Please flash application firmware to:\r\n");
//        uart_print("  Slot A: 0x08010000\r\n");
//        uart_print("  OR\r\n");
//        uart_print("  Perform OTA update\r\n");
//        uart_print("====================================\r\n");
//
//        while(1) {
//            HAL_Delay(5000);
//            uart_print("Waiting for firmware...\r\n");
//        }
//    }
//}
// Main boot logic
void boot_manager_run(void) {
    uart_print("\r\n========== BOOT MANAGER ==========\r\n");
//    boot_manager_first_boot_check();  // <-- ADD THIS LINE
    // Display current metadata status
    metadata_print_status();

    // Select which slot to boot
    uint8_t boot_slot = boot_manager_select_slot();

    char msg[64];
    sprintf(msg, "Selected boot slot: %c\r\n",
            boot_slot == SLOT_A_ID ? 'A' : 'B');
    uart_print(msg);

    // Validate the slot
    if (boot_manager_validate_slot(boot_slot)) {
        uart_print("Slot validation passed\r\n");

        // Check if this is a TESTING slot - increment boot count
        slot_metadata_t slot_meta;
        if (metadata_get_slot(boot_slot, &slot_meta) == 0) {
            if (slot_meta.state == SLOT_STATE_TESTING) {
                metadata_increment_boot_count(boot_slot);

                sprintf(msg, "Boot attempt %lu/%d\r\n",
                        slot_meta.boot_count + 1, MAX_BOOT_ATTEMPTS);
                uart_print(msg);

                // If we've successfully booted 3 times, mark as VALID
                if (slot_meta.boot_count + 1 >= MAX_BOOT_ATTEMPTS) {
                    uart_print("Max boot attempts reached, marking as VALID\r\n");
                    metadata_mark_slot_valid(boot_slot);
                }
                //NEW
//                if (slot_meta.boot_count + 1 >= MAX_BOOT_ATTEMPTS) {
//                    uart_print("Max boot attempts reached, marking slot INVALID\r\n");
//                    metadata_mark_slot_invalid(boot_slot);
//                    boot_manager_handle_boot_failure(boot_slot);
//                    return;
//                }

            }
        }

        // Jump to application
        boot_manager_jump_to_app(boot_slot);
    } else {
        uart_print("Slot validation failed\r\n");
        boot_manager_handle_boot_failure(boot_slot);
    }
}

// Select which slot to boot based on metadata
uint8_t boot_manager_select_slot(void) {
    bootloader_metadata_t meta;

    if (metadata_read(&meta) != 0) {
        uart_print("Failed to read metadata, defaulting to Slot A\r\n");
        return SLOT_A_ID;
    }

    uint8_t active = meta.active_slot;
    slot_metadata_t *active_slot = (active == SLOT_A_ID) ? &meta.slot_a : &meta.slot_b;

    // Check active slot state
    switch (active_slot->state) {
        case SLOT_STATE_VALID:
            uart_print("Active slot is VALID\r\n");
            return active;

        case SLOT_STATE_TESTING:
            if (active_slot->boot_count < MAX_BOOT_ATTEMPTS) {
                uart_print("Active slot is TESTING, attempting boot\r\n");
                return active;
            } else {
                uart_print("Active slot exceeded max boot attempts\r\n");
                metadata_mark_slot_invalid(active);
                return meta.last_valid_slot;
            }

        case SLOT_STATE_INVALID:
            uart_print("Active slot is INVALID, using last valid\r\n");
            return meta.last_valid_slot;

        case SLOT_STATE_EMPTY:
        default:
            uart_print("Active slot is EMPTY, using last valid\r\n");
            return meta.last_valid_slot;
    }
}

// Validate slot before booting
int boot_manager_validate_slot(uint8_t slot_id) {
    uint32_t slot_addr = (slot_id == SLOT_A_ID) ? SLOT_A_BASE : SLOT_B_BASE;
    uint32_t sp    = *(uint32_t *)slot_addr;
    uint32_t reset = *(uint32_t *)(slot_addr + 4);

    char dbg[96];
    sprintf(dbg,
            "VT raw: SP=0x%08lX RESET=0x%08lX\r\n",
            sp, reset);
    uart_print(dbg);

    // 1. Check vector table
    if (!boot_manager_check_vector_table(slot_addr)) {
        uart_print("Vector table check failed\r\n");
        return 0;
    }

    //NEW
    slot_metadata_t meta;
    metadata_get_slot(slot_id, &meta);

    // If metadata says EMPTY but flash isn't empty → still try boot
    if (meta.state == SLOT_STATE_EMPTY) {
        if (!is_slot_empty(slot_addr, 1024)) {
            uart_print("Slot metadata EMPTY but flash contains data, proceeding\r\n");
        } else {
            return 0;
        }
    }

    // 2. Verify CRC
    if (!flash_verify_slot_crc(slot_id)) {
        uart_print("CRC check failed\r\n");
        return 0;
    }

    return 1;
}

// Check if vector table looks sane
int boot_manager_check_vector_table(uint32_t slot_addr) {
    uint32_t sp = *(volatile uint32_t *)(slot_addr);
    uint32_t reset = *(volatile uint32_t *)(slot_addr + 4);

    // Stack pointer should point to SRAM (0x2000xxxx)
    if ((sp & 0xFF000000U) != 0x20000000U) {
        uart_print("Invalid stack pointer\r\n");
        return 0;
    }

    // Reset handler should be in valid flash range
    if (reset < SLOT_A_BASE || reset >= FLASH_END) {
        uart_print("Invalid reset handler address\r\n");
        return 0;
    }

    // Reset handler should have Thumb bit set (LSB = 1)
    if (!(reset & 0x1)) {
        uart_print("Reset handler missing Thumb bit\r\n");
        return 0;
    }

    return 1;
}

// Jump to application
void boot_manager_jump_to_app(uint8_t slot_id) {
    uint32_t slot_addr = (slot_id == SLOT_A_ID) ? SLOT_A_BASE : SLOT_B_BASE;

    char msg[64];
    sprintf(msg, "Jumping to Slot %c @ 0x%08lX...\r\n",
            slot_id == SLOT_A_ID ? 'A' : 'B', slot_addr);
    uart_print(msg);

    HAL_Delay(100); // Give UART time to finish

    uint32_t app_stack = *(volatile uint32_t *)(slot_addr);
    uint32_t app_reset = *(volatile uint32_t *)(slot_addr + 4);

    // Deinitialize HAL
    HAL_RCC_DeInit();
    HAL_DeInit();

    // Disable SysTick
    SysTick->CTRL = 0;
    SysTick->LOAD = 0;
    SysTick->VAL = 0;

    // Disable interrupts
    __disable_irq();

    // Clear all interrupt enables and pending flags
    for (int i = 0; i < 8; i++) {
        NVIC->ICER[i] = 0xFFFFFFFF;
        NVIC->ICPR[i] = 0xFFFFFFFF;
    }

    // Set vector table
    SCB->VTOR = slot_addr;
    __DSB();
    __ISB();

    // Set stack pointer
    __set_MSP(app_stack);

    // Enable interrupts
    __enable_irq();

    // Jump to application
    app_entry_t entry = (app_entry_t)app_reset;
    entry();

    // Should never reach here
    while (1);
}

// Handle boot failure - rollback to last valid slot
void boot_manager_handle_boot_failure(uint8_t failed_slot_id) {
    uart_print("Boot failure detected, initiating rollback...\r\n");

    // Mark failed slot as invalid
    metadata_mark_slot_invalid(failed_slot_id);

    // Get last valid slot
    bootloader_metadata_t meta;
    if (metadata_read(&meta) != 0) {
        uart_print("Critical: Cannot read metadata\r\n");
        while (1); // Halt
    }

    uint8_t fallback_slot = meta.last_valid_slot;

    char msg[64];
    sprintf(msg, "Rolling back to Slot %c\r\n",
            fallback_slot == SLOT_A_ID ? 'A' : 'B');
    uart_print(msg);

    // Validate fallback slot
    if (boot_manager_validate_slot(fallback_slot)) {
        boot_manager_jump_to_app(fallback_slot);
    } else {
        uart_print("Critical: Fallback slot also invalid!\r\n");
        uart_print("System halted. Please reflash.\r\n");
        while (1); // Halt system
    }
}
