/*
 * stm32f411.h
 *
 *  Created on: Dec 24, 2025
 *      Author: Jayanth
 */


#ifndef INC_STM32F411XX_H_
#define INC_STM32F411XX_H_

#include <stdint.h>
#define __vo volatile

/* Base address of Flash and SRAM memories*/

#define FLASH_BASEADDR  0x08000000U      /* Base address of Flash Address*/
#define SRAM1_BASEADDR  0x20000000U      /* Base address of SRAM1 Address of 128KB*/
#define ROM				0x1FFF0000U      /* Base address of System memory Address*/
#define SRAM            SRAM1_BASEADDR

#define PERIPH_BASEADDR      	0x40000000U
#define APB1PERIPH_BASEADDR		PERIPH_BASEADDR
#define APB2PERIPH_BASEADDR 	0x40010000U
#define AHB1PERIPH_BASEADDR     0x40020000U
#define AHB2PERIPH_BASEADDR     0x50000000U
#define RCC_BASEADDR			0x40023800UL

/* GPIO Base Address*/

#define GPIOA_BASEADDR				    (AHB1PERIPH_BASEADDR + 0x0000)
#define GPIOB_BASEADDR				    (AHB1PERIPH_BASEADDR + 0x0400)
#define GPIOC_BASEADDR				    (AHB1PERIPH_BASEADDR + 0x0800)
#define GPIOD_BASEADDR				    (AHB1PERIPH_BASEADDR + 0x0C00)
#define GPIOE_BASEADDR				    (AHB1PERIPH_BASEADDR + 0x1000)
#define GPIOH_BASEADDR				    (AHB1PERIPH_BASEADDR + 0x1C00)

#define GPIOA							(GPIO_Reg_Def_t*)GPIOA_BASEADDR
#define GPIOB							(GPIO_Reg_Def_t*)GPIOB_BASEADDR
#define GPIOC							(GPIO_Reg_Def_t*)GPIOC_BASEADDR
#define GPIOD							(GPIO_Reg_Def_t*)GPIOD_BASEADDR



/* SPI Base address */

#define SPI1_BASEADDR					(APB2PERIPH_BASEADDR + 0x3000)
#define SPI4_BASEADDR					(APB2PERIPH_BASEADDR + 0x3400)
#define SPI5_BASEADDR					(APB2PERIPH_BASEADDR + 0x5000)
#define SPI2_BASEADDR					(APB1PERIPH_BASEADDR + 0x3800)
#define SPI3_BASEADDR					(APB1PERIPH_BASEADDR + 0x3C00)

#define  SPI1							((SPI_RegDef_t *)SPI1_BASEADDR)
#define  SPI2							((SPI_RegDef_t *)SPI2_BASEADDR)
#define  SPI3							((SPI_RegDef_t *)SPI3_BASEADDR)
#define  SPI4							((SPI_RegDef_t *)SPI4_BASEADDR)
#define  SPI5							((SPI_RegDef_t *)SPI5_BASEADDR)


#define I2C1_BASEADDR					(APB1PERIPH_BASEADDR + 0x5400)
#define I2C2_BASEADDR					(APB1PERIPH_BASEADDR + 0x5800)
#define I2C3_BASEADDR					(APB1PERIPH_BASEADDR + 0x5C00)


#define I2C1							((I2C_RegDef_t*)I2C1_BASEADDR)
#define I2C2							((I2C_RegDef_t*)I2C2_BASEADDR)
#define I2C3							((I2C_RegDef_t*)I2C3_BASEADDR)


/* Peripheral register definition structure of GPIO*/

typedef struct
{
	__vo uint32_t MODER;    /* Address offset : 0x00*/
	__vo uint32_t OTYPER;
	__vo uint32_t OSPEEDR;
	__vo uint32_t PUPOR;
	__vo uint32_t IDR;
	__vo uint32_t ODR;
	__vo uint32_t BSRR;
	__vo uint32_t LCKR;
	__vo uint32_t AFR[2];

}GPIO_Reg_Def_t;

/*RCC register definition structure */

typedef struct
{
	__vo uint32_t RCC_CR;
	__vo uint32_t RCC_PLLCFGR;
	__vo uint32_t RCC_CFGR;
	__vo uint32_t RCC_CIR;
	__vo uint32_t RCC_AHB1RSTR;
	__vo uint32_t RCC_AHB2RSTR;
	     uint32_t Reserved1[2];
	__vo uint32_t RCC_APB1RSTR;
	__vo uint32_t RCC_APB2RSTR;
	     uint32_t Reserved2[2];
	__vo uint32_t RCC_AHB1ENR;
	__vo uint32_t RCC_AHB2ENR;
         uint32_t Reserved3[2];
    __vo uint32_t RCC_APB1ENR;
    __vo uint32_t RCC_APB2ENR;
	     uint32_t Reserved4[2];
	__vo uint32_t RCC_AHB1LPENR;
	__vo uint32_t RCC_AHB2LPENR;
	 	 uint32_t Reserved5[2];
	__vo uint32_t RCC_APB1LPENR;
	__vo uint32_t RCC_APB2LPENR;
	 	 uint32_t Reserved6[2];
	__vo uint32_t RCC_BDCR;
	__vo uint32_t RCC_C8R;
	 	 uint32_t Reserved7[2];
	__vo uint32_t RCC_SSCGR;
	__vo uint32_t RCC_PLLI2SCFGR;
		 uint32_t Reserved8;
	__vo uint32_t RCC_DCKCFGR;

}RCC_Regdef_t;


#define RCC 							((RCC_Regdef_t *)RCC_BASEADDR)


/* Peripheral register definition structure of SPI*/

typedef struct
{
	__vo uint32_t CR1;
	__vo uint32_t CR2;
	__vo uint32_t SR;
	__vo uint32_t DR;
	__vo uint32_t CRCPR;
	__vo uint32_t RXCRCR;
	__vo uint32_t TXCRCR;
	__vo uint32_t I2SCFGR;
	__vo uint32_t I2SPR;

}SPI_RegDef_t;


/* Peripheral register definition structure of I2C*/

typedef struct
{
	__vo uint32_t I2C_CR1;
	__vo uint32_t I2C_CR2;
	__vo uint32_t I2C_OAR1;
	__vo uint32_t I2C_OAR2;
	__vo uint32_t I2C_DR;
	__vo uint32_t I2C_SR1;
	__vo uint32_t I2C_SR2;
	__vo uint32_t I2C_CCR;
	__vo uint32_t I2C_TRISE;
	__vo uint32_t I2C_FLTR;

}I2C_RegDef_t;


/*Clock enable Macro for GPIOx Peripherals*/

#define __IO_A_CLK_EN()			(RCC->RCC_AHB1ENR |= (1 << 0))
#define __IO_B_CLK_EN()			(RCC->RCC_AHB1ENR |= (1 << 1))
#define __IO_C_CLK_EN()			(RCC->RCC_AHB1ENR |= (1 << 2))
#define __IO_D_CLK_EN()			(RCC->RCC_AHB1ENR |= (1 << 3))

/*Clock enable Macro for SPIx Peripherals*/

#define __SPI1_CLK_EN()			(RCC->RCC_APB2ENR |= (1 << 12))
#define __SPI2_CLK_EN()			(RCC->RCC_APB1ENR |= (1 << 14))
#define __SPI3_CLK_EN()			(RCC->RCC_APB1ENR |= (1 << 15))
#define __SPI4_CLK_EN()			(RCC->RCC_APB2ENR |= (1 << 13))
#define __SPI5_CLK_EN()			(RCC->RCC_APB2ENR |= (1 << 20))

/*Clock enable Macro for I2Cx Peripherals*/

#define __I2C1_CLK_EN()			(RCC->RCC_APB1ENR |= (1 << 21))
#define __I2C2_CLK_EN()			(RCC->RCC_APB1ENR |= (1 << 22))
#define __I2C3_CLK_EN()			(RCC->RCC_APB1ENR |= (1 << 23))

/*Clock disable Macro for GPIOx Peripherals*/

#define __IO_A_CLK_DIS()			(RCC->RCC_AHB1ENR &= ~(1 << 0))
#define __IO_B_CLK_DIS()			(RCC->RCC_AHB1ENR &= ~(1 << 1))
#define __IO_C_CLK_DIS()			(RCC->RCC_AHB1ENR &= ~(1 << 2))
#define __IO_D_CLK_DIS()			(RCC->RCC_AHB1ENR &= ~(1 << 3))

/*Clock disable Macro for SPIx Peripherals*/

#define __SPI1_CLK_DIS()			(RCC->RCC_APB2ENR &= ~(1 << 12))
#define __SPI2_CLK_DIS()			(RCC->RCC_APB1ENR &= ~(1 << 14))
#define __SPI3_CLK_DIS()			(RCC->RCC_APB1ENR &= ~(1 << 15))
#define __SPI4_CLK_DIS()			(RCC->RCC_APB2ENR &= ~(1 << 13))
#define __SPI5_CLK_DIS()			(RCC->RCC_APB2ENR &= ~(1 << 20))

/*Clock enable Macro for I2Cx Peripherals*/

#define __I2C1_CLK_DIS()			(RCC->RCC_APB1ENR &= ~(1 << 21))
#define __I2C2_CLK_DIS()			(RCC->RCC_APB1ENR &= ~(1 << 22))
#define __I2C3_CLK_DIS()			(RCC->RCC_APB1ENR &= ~(1 << 23))



/* Macros to disable GPIOx Periherals*/

#define GPIOA_Reset_Reg()			do{ (RCC->RCC_AHB1RSTR |= (1 << 0)); (RCC->RCC_AHB1RSTR &= ~(1 << 0)); }while(0)
#define GPIOB_Reset_Reg()		    do{ (RCC->RCC_AHB1RSTR |= (1 << 1)); (RCC->RCC_AHB1RSTR &= ~(1 << 1)); }while(0)
#define GPIOC_Reset_Reg()			do{ (RCC->RCC_AHB1RSTR |= (1 << 2)); (RCC->RCC_AHB1RSTR &= ~(1 << 2)); }while(0)
#define GPIOD_Reset_Reg()		    do{ (RCC->RCC_AHB1RSTR |= (1 << 3)); (RCC->RCC_AHB1RSTR &= ~(1 << 3)); }while(0)



/*some generic macros*/

#define ENABLE 					1
#define DISABLE 				0
#define SET						ENABLE
#define RESET					DISABLE
#define FLAG_RESET				RESET
#define FLAG_SET				SET

/* Bit position definitions of SPI Peripheral--> CR1*/

#define SPI_CR1_CPHA		0
#define SPI_CR1_CPOL		1
#define SPI_CR1_MASTER		2
#define SPI_CR1__BR			3   // Bit 3 to 5
#define SPI_CR1_SPE			6
#define SPI_CR1_LSBFIRST	7
#define SPI_CR1_SSI			8
#define SPI_CR1_SSM			9
#define SPI_CR1_RXONLY		10
#define SPI_CR1_DFF			11
#define SPI_CR1_CRXNEXT		12
#define SPI_CR1_CRC_EN		13
#define SPI_CR1_BIDIOE		14
#define SPI_CR1_BIDIMODE	15

/* Bit position definitions of SPI Peripheral--> SR*/

#define SPI_SR_TXE			1

#include "stm32f411_gpio.h"
#include "stm32f411_spi.h"
#include "stm32f411_i2c.h"

#endif /* INC_STM32F411XX_H_ */
