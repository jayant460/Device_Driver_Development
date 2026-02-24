/*
 * stm32f411_gpio.c
 *
 *  Created on: Dec 24, 2025
 *      Author: Jayanth
 */

#include "stm32f411xx.h"


/* API's supported by this driver*/

/******************GPIO Init ****************************/



void GPIO_Init(GPIO_Handle_t *pGPIOHandle)
{
	uint32_t temp = 0;

	//enable the peripheral clock

	GPIO_PeriClkControl(pGPIOHandle->pGPIOx , ENABLE);

	//1. Configure the mode of GPIO Pin
	if(pGPIOHandle->GPIO_PinConfig.GPIO_PinMode <= GPIO_MODE_ANALOG)
	{
		temp = pGPIOHandle->GPIO_PinConfig.GPIO_PinMode << (2 * pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);
		pGPIOHandle->pGPIOx->MODER &= ~(0x3 << pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);   // Clearing the register
		pGPIOHandle->pGPIOx->MODER |= temp;

	}else
	{
		//This is interrupt handler code
	}
	temp = 0;

	//2. Configure the speed of GPIO Pin
	temp = pGPIOHandle->GPIO_PinConfig.GPIO_PinSpeed << (2 * pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);
	pGPIOHandle->pGPIOx->OSPEEDR &= ~(0x3 << pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);   // Clearing the register
	pGPIOHandle->pGPIOx->OSPEEDR |= temp;

	temp = 0;

	//3. Configure the pupd settings
	temp = pGPIOHandle->GPIO_PinConfig.GPIO_PuPdControl << (2 * pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);
	pGPIOHandle->pGPIOx->PUPOR &= ~(0x3 << pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);
	pGPIOHandle->pGPIOx->PUPOR |= temp;

	temp = 0;

	//4. Configure the output type
	temp = pGPIOHandle->GPIO_PinConfig.GPIO_PinOPtype << (pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);
	pGPIOHandle->pGPIOx->OTYPER &= ~(0x1 << pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);
	pGPIOHandle->pGPIOx->OTYPER |= temp;

	//5. Configure the alternate functionality mode
	if(pGPIOHandle->GPIO_PinConfig.GPIO_PinMode == GPIO_MODE_ALT_FUN)
	{
		uint8_t temp1,temp2;

		temp1 = pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber / 8;
		temp2 = pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber % 8;
		pGPIOHandle->pGPIOx->AFR[temp1] &= ~(0xF << (4 * temp2));
		pGPIOHandle->pGPIOx->AFR[temp1] = (pGPIOHandle->GPIO_PinConfig.GPIO_PinAltFunMode << (4 * temp2));


	}

}

void GPIO_DeInit(GPIO_Reg_Def_t *pGPIOx)
{

		if(pGPIOx == GPIOA)
		{
			GPIOA_Reset_Reg();
		}

		if(pGPIOx == GPIOB)
		{
			GPIOB_Reset_Reg();
		}
		if(pGPIOx == GPIOC)
		{
			GPIOC_Reset_Reg();
		}

		if(pGPIOx == GPIOD)
		{
			GPIOD_Reset_Reg();
		}
}

void GPIO_PeriClkControl(GPIO_Reg_Def_t *pGPIOx, uint8_t EnorDi)
{

	if(EnorDi == ENABLE)
	{
		if(pGPIOx == GPIOA)
		{
			__IO_A_CLK_EN();
		}
		if(pGPIOx == GPIOB)
		{
			__IO_B_CLK_EN();
		}
		if(pGPIOx == GPIOC)
		{
			__IO_C_CLK_EN();
		}
		if(pGPIOx == GPIOD)
		{
			__IO_D_CLK_EN();
		}

	}
	else
	{
		if(pGPIOx == GPIOA)
		{
			__IO_A_CLK_DIS();
		}
		if(pGPIOx == GPIOB)
		{
			__IO_B_CLK_DIS();
		}
		if(pGPIOx == GPIOC)
		{
			__IO_C_CLK_DIS();
		}
		if(pGPIOx == GPIOD)
		{
			__IO_D_CLK_DIS();
		}
	}
}

uint8_t GPIO_ReadFromInputPin(GPIO_Reg_Def_t *pGPIOx, uint8_t PinNumber)
{
	uint8_t value;
	value = (uint8_t)((pGPIOx->IDR >> PinNumber) & 0x00000001);
	return value;
}

uint16_t GPIO_ReadFromInputPort(GPIO_Reg_Def_t *pGPIOx)
{
	uint16_t value;
	value = (uint16_t)pGPIOx->IDR;
	return value;
}

void GPIO_WriteFromOutputPin(GPIO_Reg_Def_t *pGPIOx, uint8_t PinNumber, uint8_t Value)
{
	if(Value == SET)
	{
		pGPIOx->ODR |= 1 << PinNumber;
	}
	else
	{
		pGPIOx->ODR &= ~(1 << PinNumber);
	}
}
void GPIO_WriteFromOutputPort(GPIO_Reg_Def_t *pGPIOx, uint8_t Value)
{
	pGPIOx->ODR = Value;
}

void GPIO_ToggleOutputPin(GPIO_Reg_Def_t *pGPIOx, uint8_t PinNumber)
{
	pGPIOx->ODR ^= (1 << PinNumber);
}
