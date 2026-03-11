/*
// * flash_manager.c
// *
// *  Created on: Dec 24, 2025
// *      Author: ankitgote
// */

#include "flash_manager.h"
#include "metadata_manager.h"
#include <string.h>
#include <stdio.h>

extern UART_HandleTypeDef huart1;

static void uart_print(const char *s) {
    HAL_UART_Transmit(&huart1, (uint8_t*)s, strlen(s), HAL_MAX_DELAY);
}

// Erase flash pages
int flash_erase_pages(uint32_t start_addr, uint32_t num_pages) {
    FLASH_EraseInitTypeDef erase_init;
    uint32_t page_error = 0;

    erase_init.TypeErase = FLASH_TYPEERASE_PAGES;
    erase_init.PageAddress = start_addr;
    erase_init.NbPages = num_pages;

    if (HAL_FLASHEx_Erase(&erase_init, &page_error) != HAL_OK) {
        return -1;
    }

    return 0;
}

// Write buffer to flash with word alignment
int flash_write_buffer(uint32_t addr, const uint8_t *buf, uint32_t len) {
    if (!buf || len == 0) return -1;

    // Debug: First write
    static int first_write = 1;
    if (first_write) {
        char msg[128];
        sprintf(msg, "flash_write_buffer called:\r\n");
        uart_print(msg);
        sprintf(msg, "  addr=0x%08lX, len=%lu\r\n", addr, len);
        uart_print(msg);
        sprintf(msg, "  First 16 bytes to write:\r\n  ", addr);
        uart_print(msg);
        for (int i = 0; i < 16 && i < len; i++) {
            sprintf(msg, "%02X ", buf[i]);
            uart_print(msg);
        }
        uart_print("\r\n");
        first_write = 0;
    }

    uint32_t i = 0;
    uint32_t words_written = 0;

    while (i < len) {
        uint32_t word = 0;

        // Build word from buffer (pad with 0xFF if needed)
        for (int b = 0; b < 4; b++) {
            uint32_t idx = i + b;
            uint32_t byte = (idx < len) ? (uint32_t)buf[idx] : 0xFF;
            word |= (byte << (8 * b));
        }

        // Program word
        HAL_StatusTypeDef status = HAL_FLASH_Program(FLASH_TYPEPROGRAM_WORD, addr, word);
        if (status != HAL_OK) {
            char msg[64];
            sprintf(msg, "Flash program failed at 0x%08lX, status=%d\r\n", addr, status);
            uart_print(msg);
            return -1;
        }

        // Verify the write
        uint32_t readback = *(volatile uint32_t *)addr;
        if (readback != word) {
            char msg[128];
            sprintf(msg, "Flash verify failed at 0x%08lX\r\n", addr);
            uart_print(msg);
            sprintf(msg, "  Expected: 0x%08lX\r\n", word);
            uart_print(msg);
            sprintf(msg, "  Got:      0x%08lX\r\n", readback);
            uart_print(msg);
            return -1;
        }

        addr += 4;
        i += 4;
        words_written++;
    }

    return 0;
}

// Read from flash
void flash_read_buffer(uint32_t addr, uint8_t *buf, uint32_t len) {
    if (!buf) return;
    memcpy(buf, (uint8_t *)addr, len);
}

// Erase entire slot
int flash_erase_slot(uint8_t slot_id) {
    uint32_t slot_addr;
    uint32_t slot_size;

    if (slot_id == SLOT_A_ID) {
        slot_addr = SLOT_A_BASE;
        slot_size = SLOT_A_SIZE;
    } else if (slot_id == SLOT_B_ID) {
        slot_addr = SLOT_B_BASE;
        slot_size = SLOT_B_SIZE;
    } else {
        return -1;
    }

    uint32_t num_pages = (slot_size + FLASH_PAGE_SIZE - 1) / FLASH_PAGE_SIZE;

    char msg[64];
    sprintf(msg, "Erasing Slot %c (%lu pages)...\r\n",
            slot_id == SLOT_A_ID ? 'A' : 'B', num_pages);
    uart_print(msg);

    // Note: Caller must unlock flash before calling this
    int ret = flash_erase_pages(slot_addr, num_pages);

    if (ret == 0) {
        uart_print("Erase complete\r\n");
    } else {
        uart_print("Erase failed\r\n");
    }

    return ret;
}

// CRC32 calculation (standard polynomial 0xEDB88320)
uint32_t crc32_update(uint32_t crc, const uint8_t *data, uint32_t len) {
    crc = ~crc;
    for (uint32_t i = 0; i < len; i++) {
        crc ^= data[i];
        for (uint8_t j = 0; j < 8; j++) {
            if (crc & 1)
                crc = (crc >> 1) ^ 0xEDB88320UL;
            else
                crc >>= 1;
        }
    }
    return ~crc;
}


// Calculate CRC32 of flash region
uint32_t flash_calculate_crc32(uint32_t addr, uint32_t len) {
    uint32_t crc = 0;
    uint8_t *ptr = (uint8_t *)addr;

    crc = crc32_update(crc, ptr, len);

    return crc;
}

// Verify CRC of slot against metadata
int flash_verify_slot_crc(uint8_t slot_id) {
    slot_metadata_t slot_meta;
    uint32_t slot_addr;

    if (metadata_get_slot(slot_id, &slot_meta) != 0) {
        uart_print("Failed to read slot metadata\r\n");
        return 0;
    }

    if (slot_meta.state == SLOT_STATE_EMPTY) {
        uart_print("Slot is empty, skipping CRC check\r\n");
        return 0;
    }

    if (slot_meta.size == 0) {
        uart_print("Slot size is 0, skipping CRC check\r\n");
        return 0;
    }

    slot_addr = (slot_id == SLOT_A_ID) ? SLOT_A_BASE : SLOT_B_BASE;

    char msg[64];
    sprintf(msg, "Verifying Slot %c CRC...\r\n",
            slot_id == SLOT_A_ID ? 'A' : 'B');
    uart_print(msg);

    uint32_t calculated_crc = flash_calculate_crc32(slot_addr, slot_meta.size);

    sprintf(msg, "Expected: 0x%08lX, Got: 0x%08lX\r\n",
            slot_meta.crc32, calculated_crc);
    uart_print(msg);

    if (calculated_crc == slot_meta.crc32) {
        uart_print("CRC verification passed\r\n");
        return 1;
    } else {
        uart_print("CRC verification failed\r\n");
        return 0;
    }
}
