# Autonomous Obstacle-Avoiding Robot Car (STM32, bare-metal C)

A small robot car that drives forward, measures the distance ahead with an ultrasonic sensor, and backs up and turns when an obstacle is closer than 30 cm.

It runs on an STM32 Nucleo-F446RE in bare-metal C, with no HAL and no RTOS. The GPIO driver, the timer code, the motor PWM and the sensor timing work directly on the peripheral registers.

## How it behaves

1. Measure the distance with the HC-SR04.
2. If the path is clear, drive forward at 70% duty cycle.
3. If an obstacle is closer than 30 cm: brake, reverse, brake, turn right, brake, then measure again.

The threshold is `STOP_DISTANCE_CM` in `Src/main.c`.

## Hardware

| Part | Role |
|---|---|
| STM32 Nucleo-F446RE | Controller, running on the default 16 MHz internal clock |
| DRV8837 motor drivers | Drive the left and right DC motors |
| HC-SR04 | Ultrasonic distance sensor |

### Pin mapping

| Signal | Board pin | MCU pin | Peripheral |
|---|---|---|---|
| Left motor IN1 | D8 | PA9 | TIM1_CH2 |
| Left motor IN2 | D9 | PC7 | TIM8_CH2 |
| Right motor IN1 | D6 | PB10 | TIM2_CH3 |
| Right motor IN2 | D4 | PB5 | TIM3_CH2 |
| Left driver SLEEP | D11 | PA7 | GPIO output |
| Right driver SLEEP | D10 | PB6 | GPIO output |
| HC-SR04 Trig | D7 | PA8 | GPIO output |
| HC-SR04 Echo | D2 | PA10 | GPIO input |

## Software

- **Motor PWM:** four timer channels at 20 kHz. Direction depends on which driver input is switched; setting all inputs high brakes the motors.
- **Microsecond timebase:** TIM5 runs as a free-running 32-bit counter with 1 tick = 1 µs.
- **Distance measurement:** a 10 µs trigger pulse, then the echo pulse is timed with TIM5 and divided by 58 to get centimetres. A 30 ms timeout stops the car from hanging when there is no echo.
- **Why four timers for PWM:** the chosen motor pins are on different timers. TIM2 is needed for PB10, so the timebase uses TIM5, the other 32-bit timer.

```
Inc/
  stm32F446re.h         register definitions
  stm32F446re_gpio.h    GPIO driver interface
  stm32F446re_tim.h     timer registers and timebase interface
  motor_PWM.h           motor control interface
Src/
  main.c                sensor measurement and avoidance loop
  stm32F446re_gpio.c    GPIO driver
  stm32F446re_tim.c     1 µs timebase
  motor_PWM.c           20 kHz PWM, direction, stop and brake
Startup/                startup code
```

## Build and flash

Import the folder into STM32CubeIDE as an existing project, build it, and flash it through the on-board ST-LINK.

## Known limits

- The car always turns right and does not compare directions.
- Distance measurement and delays block the main loop.

## Next steps

- Measure the echo with timer input capture and interrupts instead of polling.
- Send distance readings over UART for debugging.

## Author

Ahmed Abdalla, BSc Mechatronics Engineering student, Óbuda University, Budapest
