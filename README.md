# STM32 A/B OTA Bootloader

A modular bootloader implementation for the STM32L152RE microcontroller that supports **dual firmware slots (A/B)** and **Over-The-Air (OTA) firmware updates**.
The project demonstrates how reliable firmware updates can be implemented with rollback capability and modular firmware architecture.

This bootloader was developed as a learning project to explore **bootloader design, flash management, and OTA update systems in embedded firmware**.

---

## Overview

Firmware updates are a critical requirement in modern embedded systems.
This project implements a custom bootloader capable of:

* Managing **multiple firmware slots**
* Downloading new firmware images over a network
* Verifying firmware integrity
* Safely switching between firmware images

The bootloader stores metadata in flash memory to track firmware status and determine which firmware slot should be executed.

---

## Features

* Dual firmware slot architecture (**Slot A / Slot B**)
* OTA firmware update capability
* Flash memory management
* Firmware metadata management
* Boot validation before application jump
* Modular firmware architecture
* Ethernet based firmware download using WIZnet W5500

---

## Boot Process

At power-on the bootloader performs the following sequence:

1. System reset / power on
2. Bootloader execution begins
3. Firmware metadata is read from flash
4. Active firmware slot is determined
5. Firmware validity is verified
6. Control jumps to the selected application firmware

If the selected firmware is invalid or corrupted, the bootloader can fall back to an alternate firmware slot.

![1767185326846](https://github.com/user-attachments/assets/04cb6cac-10c9-4cd3-9ea3-96b030d84014)

---

## Flash Memory Layout

Example flash layout used in this project:

```
0x08000000   Bootloader
0x08010000   Firmware Slot A
0x08047800   Firmware Slot B
0x0807F000   Metadata Storage
```

The exact layout can be modified through the linker script.

---

## Project Architecture

The bootloader is implemented using a modular design where each component has a specific responsibility.

| Module             | Responsibility                                  |
| ------------------ | ----------------------------------------------- |
| `boot_manager`     | Boot decision logic and firmware slot selection |
| `flash_manager`    | Flash erase, read, and write operations         |
| `metadata_manager` | Firmware metadata storage and retrieval         |
| `network_manager`  | Network communication for firmware download     |
| `ota_manager`      | OTA update workflow and firmware installation   |

This modular architecture improves maintainability and allows individual components to be tested independently.

---

## Project Structure

```
Core/
 ├── Inc/        Header files
 └── Src/        Source files

Drivers/         STM32 HAL and CMSIS drivers

Startup/         MCU startup assembly code

WIZNET/          WIZnet Ethernet driver

STM32L152RETX_FLASH.ld
STM32L152RETX_RAM.ld
Linker scripts defining memory layout

bootloader.ioc
STM32CubeMX configuration file
```

---

## Hardware

Target microcontroller: STM32L152RE

Additional hardware:

* WIZnet W5500 Ethernet module
* STM32 development board
* USB-TTL converter for debug logs
* Jumper wires

---

## Development Environment

This project was developed using:

* STM32CubeIDE
* STM32CubeMX
* STM32 HAL library

---
