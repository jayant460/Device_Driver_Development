/*
 * stm32f411_spi.c
 *
 *  Created on: Jan 11, 2026
 *      Author: Jayanth
 */

#include "stm32f411_spi.h"

/* 1. Peripheral Clock Setup*/

void SPI_PeriClkControl(SPI_RegDef_t *pSPIx, uint8_t EnorDi)
{
	if(EnorDi == ENABLE)
		{
			if(pSPIx == SPI1)
			{
				__SPI1_CLK_EN();
			}
			if(pSPIx == SPI2)
			{
				__SPI2_CLK_EN();
			}
			if(pSPIx == SPI3)
			{
				__SPI3_CLK_EN();
			}
			if(pSPIx == SPI4)
			{
				__SPI4_CLK_EN();
			}
			if(pSPIx == SPI5)
			{
				__SPI5_CLK_EN();
			}

		}
		else
		{
			if(pSPIx == SPI1)
			{
				__SPI1_CLK_DIS();
			}
			if(pSPIx == SPI2)
			{
				__SPI2_CLK_DIS();
			}
			if(pSPIx == SPI3)
			{
				__SPI3_CLK_DIS();
			}
			if(pSPIx == SPI4)
			{
				__SPI4_CLK_DIS();
			}
			if(pSPIx == SPI5)
			{
				__SPI5_CLK_DIS();
			}
		}
}

/* 2. Init and De-Init*/

void SPI_Init(SPI_Handle_t *pSPIHandle)
{
	//Enable the clock

	SPI_PeriClkControl(pSPIHandle->pSPIx , ENABLE);

	//Configure the SPI CR1 Register

	uint32_t tempreg = 0;

	//1. Configure the device mode
	tempreg |= pSPIHandle->SPIConfig.SPI_DeviceMode << SPI_CR1_MASTER;

	//2. Configure the Bus Config

	if(pSPIHandle->SPIConfig.SPI_BusConfig == SPI_BUSCONFIG_FD)
	{
		tempreg &= ~(1 << SPI_CR1_BIDIMODE);
		//BIDI mode should be cleared
	}
	if(pSPIHandle->SPIConfig.SPI_BusConfig == SPI_BUSCONFIG_HD)
	{
		tempreg |= (1 << SPI_CR1_BIDIMODE);
		//BIDI mode should be set
	}
	if(pSPIHandle->SPIConfig.SPI_BusConfig == SPI_BUSCONFIG_SIMPLEx_RXONLY)
	{
		//BIDI mode should be set
		tempreg &= ~(1 << SPI_CR1_BIDIMODE);
		// RXONLY bit must be set
		tempreg |= (1 << SPI_CR1_RXONLY);
	}

	//3. Configure the Clock Speed (Refer Baud rate)

	tempreg |= pSPIHandle->SPIConfig.SPI_SclkSpeed << SPI_CR1__BR; // Default prescalar div2 i.e Max speed = Bus speed /2

	//4. Configure the DFF

	tempreg |= pSPIHandle->SPIConfig.SPI_DFF << SPI_CR1_DFF;

	//5. Configure the SPI_CPOL

	tempreg |= pSPIHandle->SPIConfig.SPI_CPOL << SPI_CR1_CPOL;

	//6. Configure the SPI_CPHA

	tempreg |= pSPIHandle->SPIConfig.SPI_CPHA << SPI_CR1_CPHA;

	pSPIHandle->pSPIx->CR1 = tempreg;

}

//void SPI_DeInit(SPI_RegDef_t *pSPIOx);

/* Helper function to check the status of TXE Buffer Flag*/

uint8_t SPI_GetFlagStatus(SPI_RegDef_t *pSPIOx , uint32_t Flagname)
{
	if(pSPIOx->SR & Flagname)
	{
		return FLAG_SET;
	}
	return FLAG_RESET;
}


/* 3. Send Data---> Below API is the blocking call*/

void SPI_SendData(SPI_RegDef_t *pSPIOx, uint8_t *pTxBuffer, uint32_t TxBufferLen )
{
	while(TxBufferLen > 0)
	{
		//1. wait until TXE flag is set
		while(SPI_GetFlagStatus(pSPIOx,SPI_TXE_FLAG) == FLAG_RESET);

		//2. Check the DFF bit in CR1
		if(pSPIOx->CR1 & (1 << SPI_CR1_DFF))
		{
			//16 bit DFF
			//1. Load the data in the DR
			pSPIOx->DR = *(uint16_t*)(pTxBuffer);
			TxBufferLen--;
			TxBufferLen--;
			(uint16_t*)(pTxBuffer)++;
		}
		else
		{
			//8 bit DFF
			//1. Load the data in the DR
			pSPIOx->DR = *(pTxBuffer);
			TxBufferLen--;
			pTxBuffer++;

		}
	}
}
//void SPI_ReceiveData(SPI_RegDef_t *pSPIOx, uint8_t *pRxBuffer);

/* 4. IRQ Configuration and ISR Hadling */



void SPI_PeripheralControl(SPI_RegDef_t *pSPIx, uint8_t EnorDi)
{
	if(EnorDi == ENABLE)
	{
		pSPIx->CR1 |= (1 << SPI_CR1_SPE);
	}
	else
	{
		pSPIx->CR1 &= ~(1 << SPI_CR1_SPE);
	}

}


