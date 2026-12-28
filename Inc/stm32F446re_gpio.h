/*
 * stm32F446re_gpio.h
 *
 *  Created on: Oct 16, 2026
 *      Author: Asus
 */

#ifndef SRC_STM32F446RE_GPIO_H_
#define SRC_STM32F446RE_GPIO_H_


#include "stm32F446re.h"
#include <stdint.h>


/*
 * GPIO_PinConfig_t: The Pin Settings Form
 *
 * Holds the desired configuration for a single GPIO pin (Pin 0 to 15).
 * You fill this out with your chosen settings and pass it to GPIO_Init(),
 * which translates these values into the actual bit patterns for the registers.
 */


typedef struct
{
	uint8_t GPIO_PinNumber;
	uint8_t GPIO_PinMode;				// The possible Options found at !! @GPIO_Mode_Options !!
	uint8_t GPIO_PinSpeed;				// The possible Options found at !! @GPIO_Speed_options!!
	uint8_t GPIO_PinPuPdControl;		// The possible Options found at !! @GPIO_PullupPulldown_Options!!
	uint8_t GPIO_PinOPType;				//The possible Options found at !! @GPIO_OP_TYPE !!
	uint8_t GPIO_PinAltFunMode;

}GPIO_PinConfig_t;



/*
 * GPIO_Handle_t: The Complete Package
 *
 * Binds "WHICH Port" (pGPIOx) to "HOW to configure the pin" (GPIO_PinConfig).
 * You pass a pointer to this handle (&Handle) to GPIO_Init(), giving the driver
 * everything it needs to locate the hardware port and program the chosen pin settings.
 */


typedef struct
{
	GPIO_RegDef_t  *pGPIOx;
	GPIO_PinConfig_t GPIO_PinConfig;

}GPIO_Handle_t;



// APIs Supported by this driver

	// Clock Peripheral APIs

void GPIO_PeriClockControl(GPIO_RegDef_t *GPIOx, uint32_t EnorDi);

	// Init and De-init

void GPIO_Init(GPIO_Handle_t *pGPIO_Handle);
void GPIO_DeInit(GPIO_RegDef_t *GPIOx);


	// Data read and write
uint8_t GPIO_ReadFromInputPin(GPIO_RegDef_t *GPIOx, uint32_t PinNumber);
uint16_t GPIO_ReadFromInputPort(GPIO_RegDef_t *GPIOx);
void GPIO_WriteToOutputPin(GPIO_RegDef_t *GPIOx, uint32_t PinNumber, uint8_t Value);
void GPIO_WriteToOutputPort(GPIO_RegDef_t *GPIOx, uint16_t Value);
void GPIO_ToggleOutputPin(GPIO_RegDef_t *GPIOx, uint32_t PinNumber);

	// IRQ Configuration and ISR Handling

void GPIO_IRQConfig(uint8_t IRQNumber, uint8_t IRQPriority, uint8_t EnorDi);
void GPIO_IRQHandling(uint32_t PinNumber);



// Defining Possible GPIO MODE
//@GPIO_Mode_Options
#define GPIO_MODE_IN		0
#define GPIO_MODE_OUT		1
#define GPIO_MODE_ALTFN		2
#define GPIO_MODE_ANALOG	3
#define GPIO_MODE_IT_FE		4		// GPIO mode InpuT Falling Edge
#define GPIO_MODE_IT_RE		5		// GPIO mode InpuT Rising Edge
#define GPIO_MODE_IT_RET	6		// GPIO mode Input Rising Edge Triger


//Define Possible output types
//@GPIO_OP_TYPE

#define	GPIO_OP_TYPE_PP		0		// GPIO	output type push pull
#define GPIO_OP_TYPE_OD		1		// GPIO output type open-Drain

// Defining output speed options
//@GPIO_Speed_options

#define	GPIO_SPEED_LOW		0
#define	GPIO_SPEED_MEDIUM	1
#define GPIO_SPEED_HIGH		2
#define GPIO_SPEED_VHIGH	3

// Defining Pull-Pull down registers
//@GPIO_PullupPulldown_Options

#define GPIO_NO_PUPD		0
#define GPIO_PIN_PullU		1
#define GPIO_PIN_PullD		2

// Defining Possible Pin numbers
//@GPIO_PIN_NO
#define GPIO_PIN_NO_0			0
#define GPIO_PIN_NO_1           1
#define GPIO_PIN_NO_2           2
#define GPIO_PIN_NO_3           3
#define GPIO_PIN_NO_4           4
#define GPIO_PIN_NO_5           5
#define GPIO_PIN_NO_6           6
#define GPIO_PIN_NO_7           7
#define GPIO_PIN_NO_8           8
#define GPIO_PIN_NO_9           9
#define GPIO_PIN_NO_10          10
#define GPIO_PIN_NO_11          11
#define GPIO_PIN_NO_12          12
#define GPIO_PIN_NO_13          13
#define GPIO_PIN_NO_14          14
#define GPIO_PIN_NO_15          15






#endif /* SRC_STM32F446RE_GPIO_H_ */
