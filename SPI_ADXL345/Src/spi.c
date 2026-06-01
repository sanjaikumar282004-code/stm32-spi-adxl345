#include "stm32f4xx.h"
#include <stdint.h>


void cs_enable(void)
{
	//low to PA9
	GPIOA->ODR &= ~(1U<<9);
}

void cs_disable(void)
{
	//low to PA9
	GPIOA->ODR |= (1U<<9);
}

void spi_receive(uint8_t *data, uint32_t size)
{

	while(size)
	{
		SPI1->DR=0;//DUMMYDATA

		//wait for receive buffer empty
		while((SPI1->SR & (1U<<0))==0);

		*data++ = SPI1->DR;

		size--;
	}


}

void spi_transmit(uint8_t *data,uint32_t size)
{
	uint32_t i=0;
	uint8_t temp;
	while(i<size)
	{
		while((SPI1->SR & (1U<<1))==0);//CHECK TRASMIT BUFFER EMPTY

		SPI1->DR = data[i];

		i++;
	}
	while((SPI1->SR & (1U<<1))==0);//CHECK TRASMIT BUFFER EMPTY

	//waiting busy
	while((SPI1->SR & (1U<<7))!=0);


	//clearing overrun flag
	temp=SPI1->DR;
	temp=SPI1->SR;
}


void spi_config(void)
{
	//ENABLE SPI1
	RCC->APB2ENR |= (1U<<12);

	//setting control of spi with cr1 register

	//SETTING BAUD RATE
	SPI1->CR1 |= (1U<<3);
	SPI1->CR1 &= ~(1U<<4);
	SPI1->CR1 &= ~(1U<<5);

	//setting the bus mode
	SPI1->CR1 |= (1U<<0); //CPHA
	SPI1->CR1 |= (1U<<1); //CPOL

	//SET AS FULL DUPLEX
	SPI1->CR1 &= ~(1U<<10);

	//SETTING MSB FIRST
	SPI1->CR1 &= ~(1U<<7);

	//MASTER CONFIGURATION
	SPI1->CR1 |= (1U<<2); //MASTER

	//SETTING DATA FRAME FORMAT TO 8 BIT
	SPI1->CR1 &= ~(1U<<11);

	//SOFTWARE SLAVE SELECT
	SPI1->CR1 |= (1U<<9);
	SPI1->CR1 |= (1U<<8);

	//ENABLE SPI
	SPI1->CR1 |= (1U<<6);

}

void spi_gpio_init(void)
{
	//enable gpioa
	RCC->AHB1ENR |= (1U<<0);

	//SET PA5, PA6 AND PA7 TO AF MODE
	GPIOA->MODER |= (1U<<11);
	GPIOA->MODER &= ~(1U<<10);

	GPIOA->MODER |= (1U<<13);
	GPIOA->MODER &= ~(1U<<12);

	GPIOA->MODER |= (1U<<15);
	GPIOA->MODER &= ~(1U<<14);


	//PA9 AS OUTPUT FOR SLAVE SELECTION
	GPIOA->MODER |= (1U<<18);
	GPIOA->MODER &= ~(1U<<19);

	//AF SELECTION FOR PA5,PA6 AND PA7
	GPIOA->AFR[0] &= ~(1U<<31);
	GPIOA->AFR[0] |= (1U<<30);
	GPIOA->AFR[0] &= ~(1U<<29);
	GPIOA->AFR[0] |= (1U<<28);

	GPIOA->AFR[0] &= ~(1U<<27);
	GPIOA->AFR[0] |= (1U<<26);
	GPIOA->AFR[0] &= ~(1U<<25);
	GPIOA->AFR[0] |= (1U<<24);

	GPIOA->AFR[0] &= ~(1U<<23);
	GPIOA->AFR[0] |= (1U<<22);
	GPIOA->AFR[0] &= ~(1U<<21);
	GPIOA->AFR[0] |= (1U<<20);





}


