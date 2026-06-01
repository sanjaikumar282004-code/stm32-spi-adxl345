#include "stm32f4xx.h"
#include <stdio.h>
#include <stdint.h>
#include "spi.h"
#include "uart.h"
#include "adxl.h"



#define START_ADD 0x32

int16_t x,y,z;
uint8_t data_rx[6];

int main()
{
	uart_init();

	adxl_init();


	while(1)
	{
		adxl_read(START_ADD,data_rx);

		x= ((data_rx[1]<<8) | (data_rx[0]));
		y= ((data_rx[3]<<8) | (data_rx[2]));
		z= ((data_rx[5]<<8) | (data_rx[4]));

		printf("X = %d\r\n",(int)x);
		printf("Y = %d\r\n",(int)y);
		printf("Z = %d\r\n\n",(int)z);

		for(int i=0;i<1000000;i++);



	}

}







