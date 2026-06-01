#include "stm32f4xx.h"
#include <stdint.h>
#include "spi.h"

#define MULBYTE_BYTE_EN 0x40
#define READ_OP  0x80

#define DATAFORMAT4G  0x01
#define DATAFORMATAD  0x31

#define POWERCTRL     0x2D
#define RESET         0x00
#define MEASUREMODE   0x08

void adxl_read(uint8_t address, uint8_t *rxdata)
{

	//SET READ OPERATION
    address |= READ_OP;

    //ENABLE MULTIPLE BYTE
    address |= MULBYTE_BYTE_EN;

    cs_enable();

    spi_transmit(&address,1);

    spi_receive(rxdata,6);

    cs_disable();
}


void adxl_write(uint8_t address, uint8_t value)
{
	uint8_t data[2];

	data[0] = address | MULBYTE_BYTE_EN;
	data[1] = value;

	cs_enable();

	spi_transmit(data,2);

	cs_disable();
}

void adxl_init()
{
	spi_gpio_init();

	spi_config();

	//set data format in adxl345
	adxl_write(DATAFORMATAD,DATAFORMAT4G);

	//power reset
	adxl_write(POWERCTRL,RESET);

	//measure mode in power ctrl
	adxl_write(POWERCTRL,MEASUREMODE);

}







