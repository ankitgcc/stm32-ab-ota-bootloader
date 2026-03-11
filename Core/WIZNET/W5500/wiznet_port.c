/*
 * wiznet_port.c
 *
 *  Created on: Nov 19, 2025
 *      Author: ankitgote
 */

#include <stdio.h>
#include <stdint.h>
#include "main.h"

extern SPI_HandleTypeDef hspi2;

void  wizchip_select(void) {
    HAL_GPIO_WritePin(GPIOB, CS_Pin, GPIO_PIN_RESET);  // CS low
}

void  wizchip_deselect(void) {
    HAL_GPIO_WritePin(GPIOB, CS_Pin, GPIO_PIN_SET);    // CS high
}

void  wizchip_write(uint8_t wb) {
    HAL_SPI_Transmit(&hspi2, &wb, 1, HAL_MAX_DELAY);
}

uint8_t wizchip_read(void) {
    uint8_t rb;
    HAL_SPI_Receive(&hspi2, &rb, 1, HAL_MAX_DELAY);
    return rb;
}

void wizchip_read_burst(uint8_t* pBuf, uint16_t len) {
    HAL_SPI_Receive(&hspi2, pBuf, len, HAL_MAX_DELAY);
}

void wizchip_write_burst(uint8_t* pBuf, uint16_t len) {
    HAL_SPI_Transmit(&hspi2, pBuf, len, HAL_MAX_DELAY);
}
