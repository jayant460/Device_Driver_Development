/*
 * stm32fr11_i2c.h
 *
 *  Created on: Jan 25, 2026
 *      Author: Jayanth
 */

#include "stm32f411xx.h"

#ifndef INC_STM32FR11_I2C_H_
#define INC_STM32FR11_I2C_H_

/*
 *  Control structure for I2Cx Peripheral
 *
 */

typedef struct
{
	uint32_t 	I2C_SCLSpeed;
	uint8_t 	I2C_DeviceAddr;
	uint8_t 	I2C_ACKCtrl;
	uint16_t	I2C_FMDutyCycle;
}I2C_Config_t;

/*
 * Handle Structure for I2Cx Peripheral
 */

typedef struct
{
	I2C_RegDef_t	*pI2Cx;
	I2C_Config_t	I2C_Config;
}I2C_Handle_t;


/*
 *@I2C_SCLSpeed
 */

#define I2C_SCLSpeed_SM				100000
#define I2C_SCLSpeed_FM4K			400000
#define I2C_SCLSpeed_FM2K			200000

/*
 * @I2C_DeviceAddr
 */
#define I2C_ACK_EN					1
#define I2C_ACK_DI					0

/*
 * @I2C_FMDutyCycle
 */

#define I2C_FM_Duty_2				0
#define I2C_FM_Duty_16_9			1

/*****************************************Supported API's********************************/


/* 1. Peripheral Clock Setup*/

void I2C_PeriClkControl(I2C_RegDef_t *pI2Cx, uint8_t EnorDi);

/* 2. Init and De-Init*/

void I2C_Init(I2C_Handle_t *pI2CHandle);
void I2C_DeInit(I2C_RegDef_t *pI2Cx);


/* 3. Data Send and Receive*/



/* 4. IRQ Configuration and ISR Handling */

void I2C_IRQInterruptConfig(uint8_t IRQNumber, uint8_t EnorDi);
void I2C_IRQPriorityConfig(uint8_t IRQNumber, uint32_t IRQPriority);

// Other Control API's

void I2C_PeripheralControl(SPI_RegDef_t *pSPIx, uint8_t EnorDi);
uint8_t I2C_GetFlgStatus(I2C_RegDef_t *pI2Cx, uint8_t EnorDi);

#endif /* INC_STM32FR11_I2C_H_ */
