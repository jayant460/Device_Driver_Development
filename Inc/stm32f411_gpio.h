/*
 * stm32f411_gpio.h
 *
 *  Created on: Dec 24, 2025
 *      Author: Jayanth
 */

#ifndef INC_STM32F411_GPIO_H_
#define INC_STM32F411_GPIO_H_

#include "stm32f411xx.h"

/* Configuration for a GPIO Pin*/

typedef struct
{
	uint8_t GPIO_PinNumber;
	uint8_t GPIO_PinMode;
	uint8_t GPIO_PinSpeed;
	uint8_t GPIO_PuPdControl;
	uint8_t GPIO_PinOPtype;
	uint8_t GPIO_PinAltFunMode;
}GPIO_PinConfig_t;

/* Handle structure for a GPIO Pin*/
typedef struct
{
	GPIO_Reg_Def_t *pGPIOx;
	GPIO_PinConfig_t GPIO_PinConfig;
}GPIO_Handle_t;

/* GPIO PIN NUMBERS
 *  @GPIOx
 */

#define GPIO_PIN_NO_0				0
#define GPIO_PIN_NO_1				1
#define GPIO_PIN_NO_2				2
#define GPIO_PIN_NO_3				3
#define GPIO_PIN_NO_4				4
#define GPIO_PIN_NO_5				5
#define GPIO_PIN_NO_6				6
#define GPIO_PIN_NO_7				7
#define GPIO_PIN_NO_8				8
#define GPIO_PIN_NO_9				9
#define GPIO_PIN_NO_10				10
#define GPIO_PIN_NO_11				11
#define GPIO_PIN_NO_12				12
#define GPIO_PIN_NO_13				13
#define GPIO_PIN_NO_14				14
#define GPIO_PIN_NO_15				15

/* GPIO pin possible modes
 *  @GPIOx
 */

#define GPIO_MODE_IN					0
#define GPIO_MODE_OUT					1
#define GPIO_MODE_ALT_FUN				2
#define GPIO_MODE_ANALOG				3
#define GPIO_MODE_IT_FL					4
#define GPIO_MODE_IT_RE					5
#define GPIO_MODE_IT_FL_RE				6

/* GPIO Pin possible output types
 *  @GPIOx
 */

#define GPIO_OP_TYP_PP					0
#define GPIO_OP_TYP_OD					1

/* GPIO Pin possible out speed modes
 *  @GPIOx
 */

#define GPIO_OP_SPD_LOW					0
#define GPIO_OP_SPD_MED					1
#define GPIO_OP_SPD_HIGH				2
#define GPIO_OP_SPD_VERY_HIGH			3

/* GPIO Pin pull up AND pull down configuration
 *  @GPIOx
 */

#define GPIO_NO_PU_PD					0
#define GPIO_PU							1
#define GPIO_PD							2



								/* API's supported by this driver*/

void GPIO_Init(GPIO_Handle_t *pGPIOHandle);
void GPIO_DeInit(GPIO_Reg_Def_t *pGPIOx);

void GPIO_PeriClkControl(GPIO_Reg_Def_t *pGPIOx, uint8_t EnorDi);

uint8_t GPIO_ReadFromInputPin(GPIO_Reg_Def_t *pGPIOx, uint8_t PinNumber);
uint16_t GPIO_ReadFromInputPort(GPIO_Reg_Def_t *pGPIOx);
void GPIO_WriteFromOutputPin(GPIO_Reg_Def_t *pGPIOx, uint8_t PinNumber, uint8_t Value);
void GPIO_WriteFromOutputPort(GPIO_Reg_Def_t *pGPIOx, uint8_t Value);

void GPIO_ToggleOutputPin(GPIO_Reg_Def_t *pGPIOx, uint8_t PinNumber);
void GPIO_IRQConfig(uint8_t IRQNumber, uint8_t IRQPriority, uint8_t EnorDis);
void GPIO_IRQHandling(uint8_t PinNumber);


#endif /* INC_STM32F411_GPIO_H_ */
