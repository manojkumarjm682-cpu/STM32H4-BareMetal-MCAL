# STM32F4 GPIO Driver Development

## Table of Contents

- [Introduction](#introduction)
- [Why Do We Need GPIO?](#why-do-we-need-gpio)
- [What Can GPIO Do?](#what-can-gpio-do)
- [How Does GPIO Work on STM32F4?](#how-does-gpio-work-on-stm32f4)
- [Summary](#summary)

---

## Introduction

A microcontroller processes instructions and data, but embedded applications also need to interact with external hardware. On the STM32F446, GPIO pins provide configurable digital and analog connections to components such as LEDs, buttons, and sensors.

GPIO stands for **General-Purpose Input/Output**. A GPIO pin can be configured for a supported function by setting the corresponding peripheral registers. The pin’s available functions depend on the exact MCU package and board connections.

---

## Why Do We Need GPIO?

GPIO is commonly used to:

- Read a push button or digital sensor output.
- Control an LED, relay, or other compatible digital input.
- Select an alternate function for a peripheral signal.
- Configure a pin for an analog peripheral, such as an ADC input.

Peripherals such as USART, SPI, I2C, timers, and CAN can use pins configured for alternate functions. Check the STM32F446 datasheet’s pinout and alternate-function tables before selecting pins.

---

## What Can GPIO Do?

On the STM32F4, each GPIO pin can be configured for one of these modes:

- **Input** – Reads the pin level through `IDR`.
- **Output** – Drives the pin using `ODR` or the atomic set/reset register, `BSRR`.
- **Alternate function** – Connects the pin to a supported peripheral signal.
- **Analog** – Configures the pin for analog use and disables its digital input path.

Output pins can also be configured as **push-pull** or **open-drain**. Input and output pins can use no internal pull, a pull-up, or a pull-down. Select output speed according to the electrical requirements of the signal; higher speed is not automatically better.

---

## How Does GPIO Work on STM32F4?

The CPU configures GPIO by reading and writing memory-mapped peripheral registers. On the STM32F446, GPIO peripherals are on **AHB1**, and the corresponding port clock must be enabled in `RCC_AHB1ENR` before the port is used.

Each GPIO port has these main registers:

| Register | Purpose |
|---|---|
| `MODER` | Selects input, output, alternate-function, or analog mode |
| `OTYPER` | Selects push-pull or open-drain output type |
| `OSPEEDR` | Selects output speed |
| `PUPDR` | Selects no pull, pull-up, or pull-down |
| `IDR` | Reads input pin levels |
| `ODR` | Reads or writes output levels |
| `BSRR` | Sets or resets output bits atomically |
| `LCKR` | Locks selected pin configuration |
| `AFR[0]`, `AFR[1]` | Select alternate functions for pins 0–7 and 8–15 |

`MODER` uses two bits per pin:

| Bits | Mode |
|---|---|
| `00` | Input |
| `01` | General-purpose output |
| `10` | Alternate function |
| `11` | Analog |

For external interrupts, a GPIO pin is routed through `SYSCFG` to an `EXTI` line. The selected edge and interrupt behavior are configured in the EXTI registers, and the corresponding interrupt must also be enabled in the NVIC.

Use the STM32F446 datasheet to confirm that a pin exists on the selected package and supports the desired alternate function. Do not assume every port or pin in the family register map is available on the board.

---

## Summary

GPIO provides configurable connections between the STM32F446 and external circuitry. The STM32F4 GPIO driver configures port clocks and registers for input, output, alternate-function, and analog use.

The next chapter covers GPIO registers in more detail, including how the driver configures individual pins.