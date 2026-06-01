/*
 * spi.h
 *
 *  Created on: May 27, 2026
 *      Author: sanja
 */
#include <stdint.h>

#ifndef SPI_H_
#define SPI_H_

void spi_gpio_init(void);
void spi_config(void);
void spi_transmit(uint8_t *data,uint32_t size);
void spi_receive(uint8_t *data, uint32_t size);
void cs_enable(void);
void cs_disable(void);




#endif /* SPI_H_ */
