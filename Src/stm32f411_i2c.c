/*
 * stm32f411_i2c.c
 *
 *  Created on: Jan 26, 2026
 *      Author: Jayanth
 */



#include "stm32f411_i2c.h"

uint32_t RCC_GetPLLOutputClk(void);
uint16_t AHB_PreScaler[9] = {2,4,8,16,32,64,128,256,512};
uint8_t APB1_PreScaler[4] = {2,4,8,16};

/* 1. Peripheral Clock Setup*/

void I2C_PeriClkControl(I2C_RegDef_t *pI2Cx, uint8_t EnorDi)
{
	if(EnorDi == ENABLE)
	{
		if(pI2Cx == I2C1)
		{
			__I2C1_CLK_EN();
		}
		if(pI2Cx == I2C2)
		{
			__I2C2_CLK_EN();
		}
		if(pI2Cx == I2C3)
		{
			__I2C3_CLK_EN();
		}
	}
	else
	{
		if(pI2Cx == I2C1)
		{
			__I2C1_CLK_DIS();
		}
		if(pI2Cx == I2C2)
		{
			__I2C2_CLK_DIS();
		}
		if(pI2Cx == I2C3)
		{
			__I2C3_CLK_DIS();
		}

	}
}

// Dummy function for PLL clock as input
uint32_t RCC_GetPLLOutputClk()
{
	return 1;
}

uint32_t RCC_GetPCLK1Val(void)
{
	uint32_t pclk1,Sys_Clk;

	uint8_t clksrc, temp,ahbps,apb1ps;

	clksrc = ((RCC->RCC_CFGR >> 2) & 0x3);

	if(clksrc == 0)
	{
		Sys_Clk = 16000000;
	}
	if(clksrc == 1)
	{
		Sys_Clk = 8000000;
	}
	if(clksrc == 2)
	{
		Sys_Clk = 8000000;
	}
	if(clksrc == 2)
	{
		Sys_Clk = RCC_GetPLLOutputClk();
	}

	//AHB
	temp = ((RCC->RCC_CFGR >> 4) &0xF);

	if (temp < 8)
	{
		ahbps = 1;
	}
	else
	{
		ahbps = AHB_PreScaler[temp - 8];
	}
	//APB1
	temp = ((RCC->RCC_CFGR >> 10) &0x7);

	if (temp < 4)
	{
		apb1ps = 1;
	}
	else
	{
		apb1ps = APB1_PreScaler[temp - 4];
	}

	pclk1 = (Sys_Clk / ahbps) / apb1ps;

	return pclk1;

}

/* 2. Initialization of I2C Peripheral */

void I2C_Init(I2C_Handle_t *pI2CHandle)
{
	uint32_t tempreg = 0;

	//Ack Control bit
	tempreg |= pI2CHandle->I2C_Config.I2C_ACKCtrl << 10 ;
	pI2CHandle->pI2Cx->I2C_CR1 = tempreg;

	//Configure the FREQ field of CR2
	tempreg = 0;
	tempreg |= RCC_GetPCLK1Val() / 10000000u;
	pI2CHandle->pI2Cx->I2C_CR2 = (tempreg & 0x3F);

	//program the device own address
	tempreg = 0;
	tempreg |=  pI2CHandle->I2C_Config.I2C_DeviceAddr << 1;
	tempreg |= (1 << 14);
	pI2CHandle->pI2Cx->I2C_OAR1 = tempreg;

	//CCR Calculation
	uint16_t ccr_val = 0;
	tempreg = 0;
	if(pI2CHandle->I2C_Config.I2C_SCLSpeed <= I2C_SCLSpeed_SM)
	{
		// mode is standard mode
		ccr_val = RCC_GetPCLK1Val() / 2 *pI2CHandle->I2C_Config.I2C_SCLSpeed;
		tempreg |= (ccr_val & 0xFFF);
	}
	else
	{
		// mode is fast mode
		tempreg |= (1 << 15);
		tempreg |= pI2CHandle->I2C_Config.I2C_FMDutyCycle << 14;

		if(pI2CHandle->I2C_Config.I2C_FMDutyCycle == I2C_FM_Duty_2)
		{
			ccr_val = RCC_GetPCLK1Val() / (3 *pI2CHandle->I2C_Config.I2C_SCLSpeed);
		}
		else
		{
			ccr_val = RCC_GetPCLK1Val() / (25 *pI2CHandle->I2C_Config.I2C_SCLSpeed);
		}
		tempreg |= (ccr_val & 0xFFF);
	}
	pI2CHandle->pI2Cx->I2C_CCR = tempreg;


}

