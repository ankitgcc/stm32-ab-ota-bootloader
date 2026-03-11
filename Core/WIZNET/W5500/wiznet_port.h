/*
 * wiznet_port.h
 *
 *  Created on: Nov 19, 2025
 *      Author: ankitgote
 */

#ifndef WIZNET_W5500_WIZNET_PORT_H_
#define WIZNET_W5500_WIZNET_PORT_H_

void  wizchip_select(void);
void  wizchip_deselect(void);
void  wizchip_write(uint8_t wb);
uint8_t wizchip_read(void);
void wizchip_read_burst(uint8_t* pBuf, uint16_t len);
void wizchip_write_burst(uint8_t* pBuf, uint16_t len);


#endif /* WIZNET_W5500_WIZNET_PORT_H_ */
