# SAM4S Embedded Winch Controller

Embedded firmware for a DC motor-based winch controller, developed as a proof-of-concept for a factory environment application. Written in C for the **Atmel SAM4S development board** (ATSAM4SD32C microcontroller, 120 MHz).

---

## Overview

This project implements a real-time motor controller that uses a joystick to control the speed and direction of a DC motor driving a winch. The motor supports a maximum speed of **120 RPM** in either direction and uses a shaft encoder with **160 counts/revolution** for speed feedback. Motor speed and direction are displayed live on a 2-line serial LCD.

A potentiometer serves as an analog speed control signal — if the joystick speed command ever exceeds the potentiometer setpoint, the potentiometer value takes over as the speed limit.

---

## Features

- **Joystick control** — reads X/Y axis and button states via SPI at 25 Hz
- **PWM motor output** — ~2.44 kHz signal drives an H-bridge motor driver
- **Analog speed cap** — 12-bit ADC reads a potentiometer at 50 Hz to limit max speed
- **Shaft encoder feedback** — rising-edge interrupt on Port C counts pulses for RPM calculation
- **Live LCD display** — shows shaft encoder count, delta count, RPM, and CW/CCW direction via UART0 at 9600 baud
- **Heartbeat LED** — toggles at 1 Hz to indicate the controller is running
- **Rate-based task scheduler** — all tasks are driven by a 1 ms hardware timer interrupt (no RTOS)

---

## Hardware

| Component | Details |
|---|---|
| Microcontroller | Atmel ATSAM4SD32C @ 120 MHz |
| Development Board | SAM4S Xplained / SAM4S3 board |
| Motor | DC motor, max 120 RPM |
| Shaft Encoder | 160 counts/revolution |
| Joystick | SPI peripheral module |
| Speed Control | Analog potentiometer → ADC Channel 0 |
| Motor Driver | H-bridge (PWM + direction signal on Port C bit 20) |
| Display | 2-line × 16-character serial LCD, UART0, 9600 8N1 |

---

## Task Schedule

| Rate | Task |
|---|---|
| 1000 Hz | Timer ISR — increments millisecond counter |
| 50 Hz | Read ADC (potentiometer speed cap) |
| 25 Hz | Poll joystick via SPI; update PWM duty cycle and motor direction |
| 10 Hz | Display shaft encoder count on LCD row 0 |
| 5 Hz | Compute and display RPM and direction (CW/CCW) on LCD row 1 |
| 1 Hz | Toggle heartbeat LED |

---

## Peripherals Used

- **Timer 0 Channel 0** — 1 ms interrupt (120 MHz / 32 / 3750)
- **SPI** — master mode, ~1 MHz, reads joystick module
- **ADC Channel 0** — 12-bit, software-triggered at 50 Hz
- **PWM Channel 0** — CLKA at 1.25 MHz, period = 511 counts (~2.44 kHz)
- **UART0** — 9600 8N1, drives serial LCD via VT100 escape codes
- **UART1** — 115200 8N1, stdio debug output
- **GPIO Port C** — direction output (bit 20), shaft encoder interrupt (bit 24), heartbeat LED (bit 23)

---

## Building

This project was developed in **Atmel Studio 7** targeting the SAM4S device family.

1. Clone the repository
2. Open the `.cproj` file in Atmel Studio 7
3. Select your target board and build (`F7`)
4. Flash via the onboard EDBG programmer or J-Link

---

## License

This project was developed for academic purposes. Feel free to use it as a reference for SAM4S peripheral configuration.
