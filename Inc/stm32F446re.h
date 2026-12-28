
/* *  Created on: Oct 15, 2026
 *      Author: Asus
 */

#ifndef INC_STM32F446RE_H_
#include <stdint.h>


#define INC_STM32F446RE_H_
#define INC_STM32F446RE_
#define __vo  volatile


// Base Addresses of FLASH, SRAM, AHBx

#define FLASH_BASEADDR				0x08000000U             // The base address of flash memory
#define SRAM1_BASEADDR				0x20000000U				// The base address of SRAM1
#define SRAM 						SRAM1_BASEADDR          // The base address of SRAM which is main memory
#define SRAM2_BASEADDR				0x2001C000U				// The base address of SRAM2
#define ROM							0x1FFF0000U   			// The base address of system memory ( ROM )
#define	AHB1_BASEADDR			    0x40020000U 			// The base address of AHB1
#define AHB2_BASEADDR				0x50000000U				// The base address of AHB2
#define APB1_BASEADDR				0x40000000U				// The base address of ABP1
#define APB2_BASEADDR               0x40010000U				// The base address of ABP2

// Base addresses of peripherals hanging on AHB1 bus
#define GPIO_BASEADDR				 GPIOA_BASEADDR
#define GPIOA_BASEADDR              (AHB1_BASEADDR + 0x0000U)
#define GPIOB_BASEADDR              (AHB1_BASEADDR + 0x0400U)
#define GPIOC_BASEADDR              (AHB1_BASEADDR + 0x0800U)
#define GPIOD_BASEADDR              (AHB1_BASEADDR + 0x0C00U)
#define GPIOE_BASEADDR              (AHB1_BASEADDR + 0x1000U)
#define GPIOF_BASEADDR              (AHB1_BASEADDR + 0x1400U)
#define GPIOG_BASEADDR              (AHB1_BASEADDR + 0x1800U)
#define GPIOH_BASEADDR              (AHB1_BASEADDR + 0x1C00U)
#define RCC_BASEADDR                (AHB1_BASEADDR + 0x3800U)

// Base addresses of peripherals hanging on APB1 bus
#define I2C1_BASEADDR               (APB1_BASEADDR + 0x5400U)
#define I2C2_BASEADDR               (APB1_BASEADDR + 0x5800U)
#define I2C3_BASEADDR               (APB1_BASEADDR + 0x5C00U)
#define SPI2_BASEADDR               (APB1_BASEADDR + 0x3800U)
#define SPI3_BASEADDR               (APB1_BASEADDR + 0x3C00U)
#define USART2_BASEADDR             (APB1_BASEADDR + 0x4400U)
#define USART3_BASEADDR             (APB1_BASEADDR + 0x4800U)
#define UART4_BASEADDR              (APB1_BASEADDR + 0x4C00U)
#define UART5_BASEADDR              (APB1_BASEADDR + 0x5000U)

// Base addresses of peripherals hanging on APB2 bus
#define SPI1_BASEADDR               (APB2_BASEADDR + 0x3000U)
#define USART1_BASEADDR             (APB2_BASEADDR + 0x1000U)
#define USART6_BASEADDR             (APB2_BASEADDR + 0x1400U)
#define EXTI_BASEADDR               (APB2_BASEADDR + 0x3C00U)
#define SYSCFG_BASEADDR             (APB2_BASEADDR + 0x3800U)



/*
 * GPIO_RegDef_t: The Hardware Stencil
 *
 * Maps 1-to-1 with the physical 32-bit registers of a GPIO port in memory.
 * By casting a port's base address (e.g. GPIOA) to this struct, you can access
 * its registers using names (pGPIOx->MODER, pGPIOx->ODR) instead of raw hex addresses.
 *
 * '__vo' (volatile) prevents the compiler from optimizing out hardware reads/writes.
 */


typedef struct
{
	__vo uint32_t MODER;
	__vo uint32_t OTYPER;
	__vo uint32_t OSPEEDR;
	__vo uint32_t PUPDR;
	__vo uint32_t IDR;
	__vo uint32_t ODR;
	__vo uint32_t BSRR;
	__vo uint32_t LCKR;
	__vo uint32_t AFR[2];


}GPIO_RegDef_t;



/*
 * RCC_Reg_Def_t: The Power & Clock Control Stencil
 *
 * Maps 1-to-1 with the physical registers of the Reset & Clock Control (RCC) block.
 * Used to turn peripheral clocks ON/OFF (e.g. RCC->AHB1ENR for GPIOs) and reset
 * peripherals (RCC->AHB1RSTR) back to default without touching raw addresses.
 *
 * 'RESERVED' gaps keep struct offsets aligned with the chip's internal memory map.
 */


typedef struct
{

	__vo uint32_t CR;
	__vo uint32_t PLLCFGR;
	__vo uint32_t CFGR;
	__vo uint32_t CIR;
	__vo uint32_t AHB1RSTR;
	__vo uint32_t AHB2RSTR;
	__vo uint32_t AHB3RSTR;
	__vo uint32_t RESERVED0;
	__vo uint32_t APB1RSTR;
	__vo uint32_t APB2RSTR;
	__vo uint32_t RESERVED1[2];
	__vo uint32_t AHB1ENR;
	__vo uint32_t AHB2ENR;
	__vo uint32_t AHB3ENR;
	__vo uint32_t RESERVED2;
	__vo uint32_t APB1ENR;
	__vo uint32_t APB2ENR;
	__vo uint32_t RESERVED3[2];
	__vo uint32_t AHB1LPENR;
	__vo uint32_t AHB2LPENR;
	__vo uint32_t AHB3LPENR;
	__vo uint32_t RESERVED4;
	__vo uint32_t APB1LPENR;
	__vo uint32_t APB2LPENR;
	__vo uint32_t RESERVED5[2];
	__vo uint32_t BDCR;
	__vo uint32_t CSR;
	__vo uint32_t RESERVED6[2];
	__vo uint32_t SSCGR;
	__vo uint32_t PLLI2SCFGR;


}RCC_Reg_Def_t;






// Defining the GPIOx by typecasting to GPIO_RegDef_t so can be accesses easily for modufying
// speed or mode for ex

#define GPIOA       ( (GPIO_RegDef_t*)GPIOA_BASEADDR )
#define GPIOB       ( (GPIO_RegDef_t*)GPIOB_BASEADDR )
#define GPIOC       ( (GPIO_RegDef_t*)GPIOC_BASEADDR )
#define GPIOD       ( (GPIO_RegDef_t*)GPIOD_BASEADDR )
#define GPIOE       ( (GPIO_RegDef_t*)GPIOE_BASEADDR )
#define GPIOF       ( (GPIO_RegDef_t*)GPIOF_BASEADDR )
#define GPIOG       ( (GPIO_RegDef_t*)GPIOG_BASEADDR )
#define GPIOH       ( (GPIO_RegDef_t*)GPIOH_BASEADDR )
#define GPIOI       ( (GPIO_RegDef_t*)GPIOI_BASEADDR )
#define RCC			( (RCC_Reg_Def_t*)RCC_BASEADDR   )



// Clock Enable Macros for GPIOx Peripherals

#define GPIOA_PCLK_EN()   ( RCC ->AHB1ENR |= (1 << 0) )
#define GPIOB_PCLK_EN()   ( RCC ->AHB1ENR |= (1 << 1) )
#define GPIOC_PCLK_EN()   ( RCC ->AHB1ENR |= (1 << 2) )
#define GPIOD_PCLK_EN()   ( RCC ->AHB1ENR |= (1 << 3) )
#define GPIOE_PCLK_EN()   ( RCC ->AHB1ENR |= (1 << 4) )
#define GPIOF_PCLK_EN()   ( RCC ->AHB1ENR |= (1 << 5) )
#define GPIOG_PCLK_EN()   ( RCC ->AHB1ENR |= (1 << 6) )
#define GPIOH_PCLK_EN()   ( RCC ->AHB1ENR |= (1 << 7) )


// Clock Disable Macros for GPIOx peripherals

#define GPIOA_PCLK_DI()  ( RCC ->AHB1ENR &= ~(1 << 0) )
#define GPIOB_PCLK_DI()  ( RCC ->AHB1ENR &= ~(1 << 1) )
#define GPIOC_PCLK_DI()  ( RCC ->AHB1ENR &= ~(1 << 2) )
#define GPIOD_PCLK_DI()  ( RCC ->AHB1ENR &= ~(1 << 3) )
#define GPIOE_PCLK_DI()  ( RCC ->AHB1ENR &= ~(1 << 4) )
#define GPIOF_PCLK_DI()  ( RCC ->AHB1ENR &= ~(1 << 5) )
#define GPIOG_PCLK_DI()  ( RCC ->AHB1ENR &= ~(1 << 6) )
#define GPIOH_PCLK_DI()  ( RCC ->AHB1ENR &= ~(1 << 7) )


/*
 * Macros to reset GPIOx peripherals
 */
#define GPIOA_REG_RESET()               do{ (RCC->AHB1RSTR |= (1 << 0)); (RCC->AHB1RSTR &= ~(1 << 0)); }while(0)
#define GPIOB_REG_RESET()               do{ (RCC->AHB1RSTR |= (1 << 1)); (RCC->AHB1RSTR &= ~(1 << 1)); }while(0)
#define GPIOC_REG_RESET()               do{ (RCC->AHB1RSTR |= (1 << 2)); (RCC->AHB1RSTR &= ~(1 << 2)); }while(0)
#define GPIOD_REG_RESET()               do{ (RCC->AHB1RSTR |= (1 << 3)); (RCC->AHB1RSTR &= ~(1 << 3)); }while(0)
#define GPIOE_REG_RESET()               do{ (RCC->AHB1RSTR |= (1 << 4)); (RCC->AHB1RSTR &= ~(1 << 4)); }while(0)
#define GPIOF_REG_RESET()               do{ (RCC->AHB1RSTR |= (1 << 5)); (RCC->AHB1RSTR &= ~(1 << 5)); }while(0)
#define GPIOG_REG_RESET()               do{ (RCC->AHB1RSTR |= (1 << 6)); (RCC->AHB1RSTR &= ~(1 << 6)); }while(0)
#define GPIOH_REG_RESET()               do{ (RCC->AHB1RSTR |= (1 << 7)); (RCC->AHB1RSTR &= ~(1 << 7)); }while(0)




// Some Random Macros

#define ENABLE	  	  			1
#define DISABLE 	  			0
#define SET 					ENABLE
#define RESET  					DISABLE
#define GPIO_PIN_SET			SET
#define GPIO_PIN_RESET			RESET


#endif
