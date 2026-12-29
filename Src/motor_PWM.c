/*
 * motor_pwm.c
 */

#include "motor_PWM.h"


/* ---------- private helpers ---------- */

// Counter, period and start. Identical for all four timers so the
// two wheels chop at the same frequency.
static void pwm_timer_base(TIM_RegDef_t *tim)
{
	tim->PSC = 0;							// 16 MHz straight through
	tim->ARR = MOTOR_PWM_ARR;				// wraps every 800 ticks = 20 kHz

	tim->CR1 |= (1 << TIM_CR1_ARPE);		// ARR is buffered, not changed mid-period
	tim->EGR |= (1 << TIM_EGR_UG);			// force an update so PSC/ARR load now
	tim->CR1 |= (1 << TIM_CR1_CEN);			// start counting
}

// Put channel 2 into PWM mode 1 and let it reach the pin.
static void pwm_channel2(TIM_RegDef_t *tim)
{
	tim->CCMR1 &= ~(0x3 << 8);				// CC2S = 00: channel 2 is an output
	tim->CCMR1 &= ~(0x7 << 12);				// clear OC2M
	tim->CCMR1 |=  (0x6 << 12);				// OC2M = 110: PWM mode 1
	tim->CCMR1 |=  (1   << 11);				// OC2PE: buffer the compare value

	tim->CCR2   = 0;						// start stopped
	tim->CCER  |= (1 << TIM_CCER_CC2E);		// connect channel 2 to its pin
}

static void pwm_channel3(TIM_RegDef_t *tim)
{
	tim->CCMR2 &= ~(0x3 << 0);				// CC3S = 00: channel 3 is an output
	tim->CCMR2 &= ~(0x7 << 4);				// clear OC3M
	tim->CCMR2 |=  (0x6 << 4);				// OC3M = 110: PWM mode 1
	tim->CCMR2 |=  (1   << 3);				// OC3PE

	tim->CCR3   = 0;
	tim->CCER  |= (1 << TIM_CCER_CC3E);
}

// Hand one pin over from software control to its timer.
static void pin_to_af(GPIO_RegDef_t *port, uint8_t pin, uint8_t af)
{
	port->MODER &= ~(0x3u << (pin * 2));
	port->MODER |=  (0x2u << (pin * 2));				// 10 = alternate function

	uint8_t reg = pin / 8;								// AFR[0] pins 0-7, AFR[1] pins 8-15
	uint8_t pos = (pin % 8) * 4;						// 4 bits per pin

	port->AFR[reg] &= ~(0xFu << pos);
	port->AFR[reg] |=  ((uint32_t)af << pos);
}


/* ---------- public ---------- */

void MOTOR_PWM_Init(void)
{
	GPIOA_PCLK_EN();
	GPIOB_PCLK_EN();
	GPIOC_PCLK_EN();

	TIM1_PCLK_EN();
	TIM2_PCLK_EN();
	TIM3_PCLK_EN();
	TIM8_PCLK_EN();

	pin_to_af(GPIOA,  9, 1);		// IN1  PA9   TIM1_CH2
	pin_to_af(GPIOC,  7, 3);		// IN2  PC7   TIM8_CH2
	pin_to_af(GPIOB, 10, 1);		// IN3  PB10  TIM2_CH3
	pin_to_af(GPIOB,  5, 2);		// IN4  PB5   TIM3_CH2

	pwm_channel2(TIM1);
	pwm_channel2(TIM8);
	pwm_channel3(TIM2);
	pwm_channel2(TIM3);

	// TIM1 and TIM8 are advanced timers: their outputs stay dead until
	// this gate is opened. TIM2 and TIM3 have no such gate.
	TIM1->BDTR |= (1 << TIM_BDTR_MOE);
	TIM8->BDTR |= (1 << TIM_BDTR_MOE);

	pwm_timer_base(TIM1);
	pwm_timer_base(TIM8);
	pwm_timer_base(TIM2);
	pwm_timer_base(TIM3);
}


// Convert -100..+100 into a compare value, applying the motor's trim.
static uint32_t duty_from_percent(int16_t percent, uint16_t trim)
{
	if (percent >  100) percent =  100;
	if (percent < -100) percent = -100;

	int32_t mag = (percent < 0) ? -percent : percent;

	return (uint32_t)((mag * (int32_t)trim * MOTOR_PWM_ARR) / 10000);
}


void MOTOR_SetLeft(int16_t percent)
{
	uint32_t duty = duty_from_percent(percent, MOTOR_LEFT_TRIM);

	if (percent >= 0)			// forward: IN1 (PA9) chops, IN2 (PC7) held low
	{
		TIM8->CCR2 = 0;
		TIM1->CCR2 = duty;
	}
	else						// backward: IN2 chops, IN1 held low
	{
		TIM1->CCR2 = 0;
		TIM8->CCR2 = duty;
	}
}


void MOTOR_SetRight(int16_t percent)
{
	uint32_t duty = duty_from_percent(percent, MOTOR_RIGHT_TRIM);

	if (percent >= 0)			// forward: IN4 (PB5) chops, IN3 (PB10) held low
	{
		TIM2->CCR3 = 0;
		TIM3->CCR2 = duty;
	}
	else						// backward: IN3 chops, IN4 held low
	{
		TIM3->CCR2 = 0;
		TIM2->CCR3 = duty;
	}
}


void MOTOR_Stop(void)
{
	TIM1->CCR2 = 0;
	TIM8->CCR2 = 0;
	TIM2->CCR3 = 0;
	TIM3->CCR2 = 0;
}


void MOTOR_Brake(void)
{
	// Compare above the ceiling: the counter tops out at 799 and never
	// reaches 800, so the output never drops. All four inputs high = brake.
	TIM1->CCR2 = MOTOR_PWM_ARR + 1;
	TIM8->CCR2 = MOTOR_PWM_ARR + 1;
	TIM2->CCR3 = MOTOR_PWM_ARR + 1;
	TIM3->CCR2 = MOTOR_PWM_ARR + 1;
}
