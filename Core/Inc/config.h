/*
 * config.h
 *
 *  Created on: Dec 24, 2025
 *      Author: ankitgote
 */

#ifndef CONFIG_H
#define CONFIG_H

#include <stdint.h>

/* ============================================================
 *  MEMORY MAP CONFIGURATION
 * ============================================================ */

// Bootloader
#define BOOTLOADER_BASE         0x08000000
#define BOOTLOADER_SIZE         0x00010000  // 64 KB

// Application Slot A (Golden Image)
#define SLOT_A_BASE             0x08010000
#define SLOT_A_SIZE             0x00037800  // ~222 KB

// Application Slot B (New Firmware)
#define SLOT_B_BASE             0x08047800
#define SLOT_B_SIZE             0x00037800  // ~222 KB

// Metadata
#define METADATA_BASE           0x0807F000
#define METADATA_SIZE           0x00001000  // 4 KB

// Flash end
//#define FLASH_END               0x08080000

/* ============================================================
 *  SLOT CONFIGURATION
 * ============================================================ */

#define SLOT_A_ID               0
#define SLOT_B_ID               1
#define MAX_SLOTS               2

#define MAX_BOOT_ATTEMPTS       3

/* ============================================================
 *  MAGIC NUMBERS
 * ============================================================ */

#define METADATA_MAGIC          0xDEADBEEF
#define FIRMWARE_MAGIC          0x5354464B  // "STFK"

/* ============================================================
 *  SLOT STATES
 * ============================================================ */

typedef enum {
    SLOT_STATE_EMPTY = 0,
    SLOT_STATE_VALID = 1,
    SLOT_STATE_TESTING = 2,
    SLOT_STATE_INVALID = 3
} slot_state_t;

/* ============================================================
 *  NETWORK CONFIGURATION
 * ============================================================ */

#define SERVER_IP_0             192
#define SERVER_IP_1             168
#define SERVER_IP_2             4
#define SERVER_IP_3             107
#define SERVER_PORT             8080
#define SERVER_RESOURCE         "/blinky_final.bin"

#define OTA_SOCKET_ID           1
#define DHCP_SOCKET_ID          0
#define RX_BUFFER_SIZE          1024

/* ============================================================
 *  DATA STRUCTURES
 * ============================================================ */

// Firmware header (prepended to binary on server)
typedef struct {
    uint32_t magic;           // Must be FIRMWARE_MAGIC
    uint32_t version;         // Firmware version number
    uint32_t size;            // Firmware size (excluding this header)
    uint32_t crc32;           // CRC32 of firmware data
    uint32_t reserved[4];     // Future use
} firmware_header_t;

// Per-slot metadata
typedef struct {
    uint32_t magic;           // Must be METADATA_MAGIC
    uint32_t version;         // Firmware version
    uint32_t size;            // Firmware size
    uint32_t crc32;           // CRC32 checksum
    uint32_t boot_count;      // Boot attempts since last validation
    uint32_t state;           // slot_state_t
    uint32_t reserved[10];    // Future use
} slot_metadata_t;

// Global bootloader metadata
typedef struct {
    slot_metadata_t slot_a;       // Slot A metadata
    slot_metadata_t slot_b;       // Slot B metadata
    uint32_t active_slot;         // Current active slot (0=A, 1=B)
    uint32_t last_valid_slot;     // Last known valid slot for rollback
    uint32_t reserved[8];         // Future use
} bootloader_metadata_t;

#define FIRMWARE_HEADER_SIZE    sizeof(firmware_header_t)

#endif // CONFIG_H
