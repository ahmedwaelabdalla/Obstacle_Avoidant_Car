#include <stdint.h>
#include "stm32F446re.h"
#include "stm32F446re_gpio.h"
#include "stm32F446re_tim.h"
#include "motor_pwm.h"

// ==========================================
// Pin Mapping:
// SleepA      -> D11 --> PA_7  (Left motor enable)
// INA1      -> D8  --> PA_9  (Left motor direction 1)
// INA2     -> D9  --> PC_7  (Left motor direction 2)
// INB1     -> D6  --> PB_10 (Right motor direction 1)
// INB2     -> D4  --> PB5  (Right motor direction 2)
// SleepB      -> D10 --> PB_6  (Right motor enable)
// Trig     -> D7  --> PA_8  (Ultrasonic trigger)
// Echo     -> D2  --> PA_10 (Ultrasonic echo)
// ==========================================


/*
 * To move forward:
 * Left motor: Forward: Red positive. Backword: black positive
 * Right motor: Forward: red Positive. Backword: black positive
 */


#define ECHO_TIMEOUT_US		30000	// 30 ms: longer than this means "no object"
#define STOP_DISTANCE_CM	30		// closer than this -> avoid

volatile uint32_t distance_cm;		// 0 = no object


/**************************************************************************************
 * @fn          - delay
 * @brief       - Busy-wait delay (~250 ms at 16 MHz)
 *************************************************************************************/
void delay(void)
{
	for (volatile uint32_t i = 0; i < 500000; i++);
}


/**************************************************************************************
 * @fn          - get_distance_cm
 * @brief       - One ultrasonic measurement, returns distance in cm (0 = no object)
 *************************************************************************************/
uint32_t get_distance_cm(void)
{
	uint32_t result = 0;

	// 1. Trig pulse: high for 10 us, then low
	GPIO_WriteToOutputPin(GPIOA, GPIO_PIN_NO_8, GPIO_PIN_SET);
	TIME_Delay_us(10);
	GPIO_WriteToOutputPin(GPIOA, GPIO_PIN_NO_8, GPIO_PIN_RESET);

	// 2. wait for Echo to go high (with a timeout)
	uint32_t t0 = TIME_Now_us();
	while (GPIO_ReadFromInputPin(GPIOA, GPIO_PIN_NO_10) == 0)
	{
		if ((uint32_t)(TIME_Now_us() - t0) > ECHO_TIMEOUT_US)
		{
			break;
		}
	}

	if (GPIO_ReadFromInputPin(GPIOA, GPIO_PIN_NO_10) != 0)		// Echo really went high
	{
		// 3. time how long Echo stays high (with a timeout)
		uint32_t start = TIME_Now_us();
		while (GPIO_ReadFromInputPin(GPIOA, GPIO_PIN_NO_10) != 0)
		{
			if ((uint32_t)(TIME_Now_us() - start) > ECHO_TIMEOUT_US)
			{
				break;
			}
		}
		uint32_t elapsed = (uint32_t)(TIME_Now_us() - start);

		// 4. distance in cm (only if Echo went low before the timeout)
		if (elapsed <= ECHO_TIMEOUT_US)
		{
			result = elapsed / 58;
		}
	}

	// 5. pause so an old echo can't confuse the next measurement
	TIME_Delay_us(60000);

	return result;
}


void CAR_Forward(int16_t speed)   { MOTOR_SetLeft( speed); MOTOR_SetRight( speed); }
void CAR_Backward(int16_t speed)  { MOTOR_SetLeft(-speed); MOTOR_SetRight(-speed); }
void CAR_Left(int16_t speed)      { MOTOR_SetLeft(-speed); MOTOR_SetRight( speed); }
void CAR_Right(int16_t speed)     { MOTOR_SetLeft( speed); MOTOR_SetRight(-speed); }


int main(void)
{

	// Enable peripheral clocks for GPIO ports A, B, and C
 	GPIO_PeriClockControl(GPIOA, ENABLE);
	GPIO_PeriClockControl(GPIOB, ENABLE);
	GPIO_PeriClockControl(GPIOC, ENABLE);

	// SleepA  -> D11 (PA7)
	GPIO_Handle_t GPIO_HBridge_EnA;
	GPIO_HBridge_EnA.pGPIOx = GPIOA;
	GPIO_HBridge_EnA.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_7;
	GPIO_HBridge_EnA.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_OUT;
	GPIO_HBridge_EnA.GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_PP;
	GPIO_HBridge_EnA.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;
	GPIO_HBridge_EnA.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_MEDIUM;
	GPIO_Init(&GPIO_HBridge_EnA);

	//SleepB -> D10 (PB6)
	GPIO_Handle_t GPIO_HBridge_EnB;
	GPIO_HBridge_EnB.pGPIOx = GPIOB;
	GPIO_HBridge_EnB.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_6;
	GPIO_HBridge_EnB.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_OUT;
	GPIO_HBridge_EnB.GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_PP;
	GPIO_HBridge_EnB.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;
	GPIO_HBridge_EnB.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_MEDIUM;
	GPIO_Init(&GPIO_HBridge_EnB);

	// Trig -> D7 (PA8)
	GPIO_Handle_t GPIO_Trig = {0};
	GPIO_Trig.pGPIOx = GPIOA;
	GPIO_Trig.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_8;
	GPIO_Trig.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_OUT;
	GPIO_Trig.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;
	GPIO_Trig.GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_PP;
	GPIO_Trig.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_MEDIUM;
	GPIO_Init(&GPIO_Trig);

	// Echo -> D2 (PA10)
	GPIO_Handle_t GPIO_Echo = {0};
	GPIO_Echo.pGPIOx = GPIOA;
	GPIO_Echo.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_10;
	GPIO_Echo.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_IN;
	GPIO_Echo.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;
	GPIO_Echo.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_MEDIUM;
	GPIO_Init(&GPIO_Echo);

	// Initialize Enables HIGH
	GPIO_WriteToOutputPin(GPIOA, GPIO_PIN_NO_7, ENABLE);   // SleepA
	GPIO_WriteToOutputPin(GPIOB, GPIO_PIN_NO_6, ENABLE);   // SleeoB

	GPIO_WriteToOutputPin(GPIOA, GPIO_PIN_NO_8, GPIO_PIN_RESET);   // Trig starts low

	TIME_Init_1us();	// start the 1 microsecond stopwatch
	MOTOR_PWM_Init();

	MOTOR_Brake();
	delay();

	while (1)
	{
		distance_cm = get_distance_cm();

		if (distance_cm > 0 && distance_cm < STOP_DISTANCE_CM)
		{
			// obstacle: stop, back up, turn
			MOTOR_Brake();
			delay();
			delay();
			CAR_Backward(70);
			delay();
			MOTOR_Brake();
			delay();
			delay();
			CAR_Right(70);
			delay();
			MOTOR_Brake();
			delay();
			delay();



		}
		else
		{
			CAR_Forward(70);
		}
	}
}
