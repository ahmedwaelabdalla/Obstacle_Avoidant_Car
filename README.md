Autonomous Obstacle-Avoiding Robot Car (STM32, bare-metal C)

A small autonomous robot that drives forward, detects obstacles with an ultrasonic sensor and steers around them. Everything runs on an STM32 Nucleo-F446RE, written in bare-metal C with no HAL and no RTOS: the GPIO driver, clock setup, PWM motor control and sensor timing are implemented directly on the peripheral registers.


Demo

What it does
Drives forward at a set speed using PWM on both motors.
Measures the distance ahead with the HC-SR04 every cycle.
If an obstacle is closer than the threshold (OBSTACLE_CM), it stops, reverses briefly, turns, and checks again.
Resumes forward motion when the path is clear.
Hardware
Part	Role
STM32 Nucleo-F446RE (Cortex-M4, 180 MHz)	Controller
L298N dual H-bridge	Drives the two DC motors; direction via GPIO, speed via PWM
HC-SR04 ultrasonic sensor	Distance measurement (trigger pulse out, echo pulse in)
2x DC gear motors + chassis	Drive
Battery pack	Motors powered separately from the board

Software

Written from scratch at register level, using memory-mapped I/O to the peripherals:

Clock (RCC): enables the peripheral clocks and configures the system clock.
GPIO driver: own functions for mode, output type, speed and pull configuration; used for motor direction pins and the sensor trigger/echo pins.
PWM (timer): a general-purpose timer in PWM mode sets motor speed through the L298N enable pins.
Ultrasonic timing: sends a 10 µs trigger pulse, measures the echo pulse width with a timer and converts it to centimetres.
Control loop: a simple state machine (FORWARD -> STOP -> REVERSE -> TURN -> FORWARD) in main.c.
src/
  main.c        control loop and state machine
  gpio.c/.h     register-level GPIO driver
  rcc.c/.h      clock configuration
  pwm.c/.h      timer PWM for motor speed
  hcsr04.c/.h   ultrasonic trigger/echo measurement
  l298n.c/.h    motor direction and speed helpers


Build and flash
IDE: STM32CubeIDE (project files included) or arm-none-eabi-gcc with the provided Makefile.
Flash through the on-board ST-LINK.
Debugging was done with GDB on the target (breakpoints in the sensor timing and state machine).
Testing

Tested on the real hardware: repeated runs against obstacles at different distances and angles, checking that the car stops before contact and that the measured distance matches a ruler within a few centimetres. 

What I learned
Configuring STM32 peripherals directly from the reference manual instead of through a library.
Timing-sensitive sensor handling and why the echo measurement needs a hardware timer.
Tuning PWM duty cycle and turn duration so the behaviour is reliable, not just "working once".
Next steps
Interrupt-driven echo capture (input capture + NVIC) instead of polling.
UART debug output of distance readings.
A ROS 2 + Gazebo simulation of the same behaviour for sim-to-real comparison.

Author
Ahmed Abdalla, Mechatronics Engineering BSc, Óbuda University, Budapest.
