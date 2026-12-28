/*
 * stm32F446re_tim.c
 *
 *  TIM5 as a free-running 1 microsecond counter.
 *
 *  Assumes the default clock after reset: 16 MHz HSI, APB1 prescaler = 1,
 *  so the timer clock is 16 MHz. If you change the clock setup later,
 *  PSC must change too: PSC = (timer clock in MHz) - 1.
 *
 *  TIM5 (not TIM2) because TIM2_CH3 is needed for motor PWM on PB10,
 *  and TIM5 is the only other 32-bit timer on this chip.
 */

#include "stm32F446re_tim.h"


void TIME_Init_1us(void)
{
	TIM5_PCLK_EN();							// 1. clock to the peripheral

	TIM5->PSC = 15;							// 2. 16 MHz / (15 + 1) = 1 MHz -> 1 tick = 1 us
	TIM5->ARR = 0xFFFFFFFF;					// 3. TIM5 is 32 bit: never wraps in a measurement

	TIM5->EGR |= (1 << TIM_EGR_UG);			// 4. force an update so PSC is loaded now

	TIM5->CR1 |= (1 << TIM_CR1_CEN);		// 5. start counting
}


uint32_t TIME_Now_us(void)
{
	return TIM5->CNT;
}


void TIME_Delay_us(uint32_t us)
{
	uint32_t start = TIM5->CNT;

	// Unsigned subtraction stays correct even when CNT wraps around.
	while ((uint32_t)(TIM5->CNT - start) < us)
	{
		// wait
	}
}
