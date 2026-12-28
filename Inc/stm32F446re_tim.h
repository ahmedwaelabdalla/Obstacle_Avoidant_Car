/*
 * stm32F446re_tim.h
 *
 *  Timer register stencil, plus the 1 microsecond timebase.
 *
 *  Which timer does what in this project:
 *    TIM5  - free-running 1 us counter (the timebase, used by the ultrasonic sensor)
 *    TIM1  - motor PWM, channel 2 -> PA9   (IN1, left backward)
 *    TIM8  - motor PWM, channel 2 -> PC7   (IN2, left forward)
 *    TIM2  - motor PWM, channel 3 -> PB10  (IN3, right forward)
 *    TIM3  - motor PWM, channel 2 -> PB5   (IN4, right backward)
 *
 *  The timebase lives on TIM5 and not TIM2 because TIM2_CH3 is the only
 *  timer channel PB10 can reach, and a timer has one counter and one
 *  ceiling shared by all its channels - it cannot be a free-running
 *  stopwatch and a 20 kHz PWM generator at the same time.
 *
 *  Needs "stm32F446re.h" for APB1_BASEADDR, APB2_BASEADDR, RCC and __vo.
 */

#ifndef SRC_STM32F446RE_TIM_H_
#define SRC_STM32F446RE_TIM_H_

#include "stm32F446re.h"
#include <stdint.h>


// Base addresses. TIM2/3/5 hang on APB1, TIM1/8 on APB2.
#define TIM2_BASEADDR		(APB1_BASEADDR + 0x0000U)
#define TIM3_BASEADDR		(APB1_BASEADDR + 0x0400U)
#define TIM5_BASEADDR		(APB1_BASEADDR + 0x0C00U)
#define TIM1_BASEADDR		(APB2_BASEADDR + 0x0000U)
#define TIM8_BASEADDR		(APB2_BASEADDR + 0x0400U)


/*
 * TIM_RegDef_t: the stencil for a timer.
 * The ORDER matters: it must match the register map in the reference manual.
 * Check once: CR1 is at offset 0x00, CNT at 0x24, PSC at 0x28, ARR at 0x2C.
 *
 * One stencil covers all five timers. RCR and BDTR only exist on the
 * advanced timers (TIM1, TIM8); on TIM2/3/5 those two slots do nothing,
 * so writing them there is harmless and reading them gives zero.
 */
typedef struct
{
	__vo uint32_t CR1;			// 0x00
	__vo uint32_t CR2;			// 0x04
	__vo uint32_t SMCR;			// 0x08
	__vo uint32_t DIER;			// 0x0C
	__vo uint32_t SR;			// 0x10
	__vo uint32_t EGR;			// 0x14
	__vo uint32_t CCMR1;		// 0x18  mode for channels 1 and 2
	__vo uint32_t CCMR2;		// 0x1C  mode for channels 3 and 4
	__vo uint32_t CCER;			// 0x20  channel output enables
	__vo uint32_t CNT;			// 0x24  the counter value
	__vo uint32_t PSC;			// 0x28  the prescaler
	__vo uint32_t ARR;			// 0x2C  the auto-reload value (the ceiling)
	__vo uint32_t RCR;			// 0x30  repetition counter - TIM1/TIM8 only
	__vo uint32_t CCR1;			// 0x34  compare value, channel 1
	__vo uint32_t CCR2;			// 0x38  compare value, channel 2
	__vo uint32_t CCR3;			// 0x3C  compare value, channel 3
	__vo uint32_t CCR4;			// 0x40  compare value, channel 4
	__vo uint32_t BDTR;			// 0x44  break and dead-time - TIM1/TIM8 only
	__vo uint32_t DCR;			// 0x48
	__vo uint32_t DMAR;			// 0x4C
	__vo uint32_t OR;			// 0x50

}TIM_RegDef_t;


#define TIM1		( (TIM_RegDef_t*)TIM1_BASEADDR )
#define TIM2		( (TIM_RegDef_t*)TIM2_BASEADDR )
#define TIM3		( (TIM_RegDef_t*)TIM3_BASEADDR )
#define TIM5		( (TIM_RegDef_t*)TIM5_BASEADDR )
#define TIM8		( (TIM_RegDef_t*)TIM8_BASEADDR )


// Clock enable / disable. Bit positions are in RCC_APB1ENR / RCC_APB2ENR.
#define TIM2_PCLK_EN()		( RCC->APB1ENR |=  (1 << 0) )
#define TIM3_PCLK_EN()		( RCC->APB1ENR |=  (1 << 1) )
#define TIM5_PCLK_EN()		( RCC->APB1ENR |=  (1 << 3) )
#define TIM1_PCLK_EN()		( RCC->APB2ENR |=  (1 << 0) )
#define TIM8_PCLK_EN()		( RCC->APB2ENR |=  (1 << 1) )

#define TIM2_PCLK_DI()		( RCC->APB1ENR &= ~(1 << 0) )
#define TIM3_PCLK_DI()		( RCC->APB1ENR &= ~(1 << 1) )
#define TIM5_PCLK_DI()		( RCC->APB1ENR &= ~(1 << 3) )
#define TIM1_PCLK_DI()		( RCC->APB2ENR &= ~(1 << 0) )
#define TIM8_PCLK_DI()		( RCC->APB2ENR &= ~(1 << 1) )


// Bit positions
#define TIM_CR1_CEN			0		// counter enable
#define TIM_CR1_ARPE		7		// auto-reload preload
#define TIM_EGR_UG			0		// update generation (loads PSC and ARR now)
#define TIM_CCER_CC2E		4		// channel 2 output enable
#define TIM_CCER_CC3E		8		// channel 3 output enable
#define TIM_BDTR_MOE		15		// main output enable - TIM1/TIM8 only


// APIs - the 1 microsecond timebase (currently on TIM5)
void TIME_Init_1us(void);			// start the timebase, 1 tick = 1 microsecond
uint32_t TIME_Now_us(void);			// current count in microseconds
void TIME_Delay_us(uint32_t us);	// blocking delay in microseconds


#endif /* SRC_STM32F446RE_TIM_H_ */
