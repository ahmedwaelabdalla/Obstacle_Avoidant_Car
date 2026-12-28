/*
 * motor_pwm.h
 *
 *  Speed + direction for both motors, using four PWM channels.
 *
 *  IN1  PA9   TIM1_CH2  AF1    left  backward
 *  IN2  PC7   TIM8_CH2  AF3    left  forward
 *  IN3  PB10  TIM2_CH3  AF1    right forward
 *  IN4  PB5   TIM3_CH2  AF2    right backward
 *
 *  All four run at 20 kHz: 16 MHz / (0+1) / (799+1).
 *  SLEEPA (PA7) and SLEEPB (PB6) stay plain GPIO and must be driven HIGH.
 */

#ifndef SRC_MOTOR_PWM_H_
#define SRC_MOTOR_PWM_H_

#include "stm32F446re.h"
#include "stm32F446re_tim.h"
#include <stdint.h>

#define MOTOR_PWM_ARR		799		// ceiling: 800 counts per PWM period

// Per-motor trim, in percent. Lower the faster motor until the car runs straight.
#define MOTOR_LEFT_TRIM		100
#define MOTOR_RIGHT_TRIM	100

void MOTOR_PWM_Init(void);
void MOTOR_SetLeft(int16_t percent);	// -100 .. +100, positive = forward
void MOTOR_SetRight(int16_t percent);
void MOTOR_Stop(void);
void MOTOR_Brake(void);

#endif /* SRC_MOTOR_PWM_H_ */
