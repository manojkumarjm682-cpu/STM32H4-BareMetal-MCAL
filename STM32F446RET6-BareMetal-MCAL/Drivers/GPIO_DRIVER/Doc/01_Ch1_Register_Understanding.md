# Chapter 1 — Understanding STM32F4 GPIO Registers

## Table of Contents

- [1. Introduction](#1-introduction)
- [2. GPIO Registers and Memory Mapping](#2-gpio-registers-and-memory-mapping)
- [3. GPIO Register Overview](#3-gpio-register-overview)
- [4. MODER: Pin Mode](#4-moder-pin-mode)
- [5. OTYPER: Output Type](#5-otyper-output-type)
- [6. OSPEEDR: Output Speed](#6-ospeedr-output-speed)
- [7. PUPDR: Pull-Up and Pull-Down](#7-pupdr-pull-up-and-pull-down)
- [8. IDR: Input Data](#8-idr-input-data)
- [9. ODR: Output Data](#9-odr-output-data)
- [10. BSRR: Atomic Pin Set and Reset](#10-bsrr-atomic-pin-set-and-reset)
- [11. LCKR: Configuration Lock](#11-lckr-configuration-lock)
- [12. AFRL and AFRH: Alternate Functions](#12-afrl-and-afrh-alternate-functions)
- [13. GPIO Clock and Interrupt Notes](#13-gpio-clock-and-interrupt-notes)
- [14. Summary](#14-summary)

---

## 1. Introduction

GPIO means **General-Purpose Input/Output**. On the STM32F446, GPIO pins can be configured as digital inputs, digital outputs, alternate-function pins, or analog pins.

The CPU configures GPIO by reading and writing memory-mapped peripheral registers. Understanding those registers helps explain what a GPIO driver does.

This chapter describes STM32F4 GPIO register behavior. Confirm pin availability and alternate-function mappings against the datasheet for your exact MCU package and board.

---

## 2. GPIO Registers and Memory Mapping

The STM32F446 GPIO peripherals are on **AHB1**. The GPIOA peripheral base address is `0x40020000`; each GPIO port has a separate address.

| Port | Base address |
|---|---:|
| GPIOA | `0x40020000` |
| GPIOB | `0x40020400` |
| GPIOC | `0x40020800` |
| GPIOD | `0x40020C00` |
| GPIOE | `0x40021000` |
| GPIOF | `0x40021400` |
| GPIOG | `0x40021800` |
| GPIOH | `0x40021C00` |
| GPIOI | `0x40022000` |

These are family register-map addresses. A port or pin appearing in the register map does not guarantee that it is bonded out on your package.

Before accessing a GPIO port, enable its clock in `RCC_AHB1ENR`. GPIO reset control is in `RCC_AHB1RSTR`.

---

## 3. GPIO Register Overview

Each GPIO port has its own register set.

| Register | Offset | Purpose |
|---|---:|---|
| `MODER` | `0x00` | Selects pin mode |
| `OTYPER` | `0x04` | Selects push-pull or open-drain |
| `OSPEEDR` | `0x08` | Selects output slew-rate range |
| `PUPDR` | `0x0C` | Selects no pull, pull-up, or pull-down |
| `IDR` | `0x10` | Reads input levels |
| `ODR` | `0x14` | Stores output latch values |
| `BSRR` | `0x18` | Sets or resets output bits |
| `LCKR` | `0x1C` | Locks selected pin configuration |
| `AFR[0]` | `0x20` | Alternate functions for pins 0–7 |
| `AFR[1]` | `0x24` | Alternate functions for pins 8–15 |

The GPIO register structure in the driver should preserve this order and these offsets.

---

## 4. MODER: Pin Mode

`MODER` uses two bits per pin. For pin `n`, its mode field starts at bit `2 × n`.

| Field value | Mode |
|---|---|
| `00` | Input |
| `01` | General-purpose output |
| `10` | Alternate function |
| `11` | Analog |

For example, pin 5 uses bits `[11:10]`.

To configure PA5 as a general-purpose output, clear its two-bit field and set it to `01`:

```c
uint32_t shift = 2U * GPIO_PIN_5;

GPIOA->MODER = (GPIOA->MODER & ~(3UL << shift))
             | (GPIO_MODE_OUTPUT << shift);
```

`MODER` selects the pin’s mode. Output type, speed, and pull configuration are controlled by separate registers.

---

## 5. OTYPER: Output Type

`OTYPER` uses one bit per pin:

| Bit value | Type |
|---|---|
| `0` | Push-pull |
| `1` | Open-drain |

This setting applies when the pin is used as an output, including alternate-function output use.

### Push-pull

Push-pull can actively drive the output high or low. The actual pin voltage and current depend on the supply, load, and electrical limits.

### Open-drain

Open-drain can pull the pin low or release it to high impedance; it does not actively drive the pin high. A pull-up is needed if the line must reach a high level. The pull-up may be external or, where appropriate, the GPIO’s internal pull-up.

I²C uses open-drain signaling so devices can share the bus without actively driving conflicting high and low levels. Select suitable external pull-ups based on the bus voltage, capacitance, and speed. Check the MCU’s electrical limits.

---

## 6. OSPEEDR: Output Speed

`OSPEEDR` uses two bits per pin:

| Field value | Setting |
|---|---|
| `00` | Low |
| `01` | Medium |
| `10` | High |
| `11` | Very high |

This setting controls the output driver’s slew-rate characteristics. It does **not** set the GPIO toggle frequency, CPU speed, or peripheral clock.

Use the lowest setting that meets the signal’s timing and electrical requirements. Faster edges can increase electromagnetic emissions and signal ringing.

For example, configure PA5 for very-high output speed:

```c
uint32_t shift = 2U * GPIO_PIN_5;

GPIOA->OSPEEDR = (GPIOA->OSPEEDR & ~(3UL << shift))
               | (GPIO_SPEED_VERYHIGH << shift);
```

---

## 7. PUPDR: Pull-Up and Pull-Down

`PUPDR` uses two bits per pin:

| Field value | Configuration |
|---|---|
| `00` | No pull-up or pull-down |
| `01` | Pull-up |
| `10` | Pull-down |
| `11` | Reserved |

A pull resistor provides a default pin level when no external circuit is driving the input. Internal pulls are weak and may not suit every circuit; use an external resistor when the application requires it.

For example, configure PA5 with an internal pull-up:

```c
uint32_t shift = 2U * GPIO_PIN_5;

GPIOA->PUPDR = (GPIOA->PUPDR & ~(3UL << shift))
             | (GPIO_PIN_PU << shift);
```

A floating input has no reliable defined logic level and may respond to leakage or electrical noise. Pull configuration should match the external circuit; it does not replace checking the board schematic.

---

## 8. IDR: Input Data

`IDR` reflects the digital input level detected at each pin. Each pin uses one bit; the upper 16 bits are not GPIO pin inputs.

Read PA5:

```c
uint8_t state = (uint8_t)((GPIOA->IDR >> GPIO_PIN_5) & 1UL);
```

`IDR` is read-only to software. The GPIO hardware updates it based on the pin’s digital input level. Configure the pin appropriately and account for external circuitry when interpreting the value.

---

## 9. ODR: Output Data

`ODR` stores the output latch value for each pin. In general-purpose output mode, a set bit requests a high output and a cleared bit requests a low output. In alternate-function mode, the selected peripheral controls the output signal instead.

Set PA5 high using a read-modify-write operation:

```c
GPIOA->ODR |= (1UL << GPIO_PIN_5);
```

Clear PA5:

```c
GPIOA->ODR &= ~(1UL << GPIO_PIN_5);
```

Read `ODR` to inspect the output latch value; it is not necessarily a measurement of the electrical voltage at the pin. Use `IDR` to read the pin level.

---

## 10. BSRR: Atomic Pin Set and Reset

`BSRR` allows software to set or reset output bits with a single register write:

- Bits `[15:0]` set the corresponding pins.
- Bits `[31:16]` reset the corresponding pins.

Set PA5:

```c
GPIOA->BSRR = (1UL << GPIO_PIN_5);
```

Reset PA5:

```c
GPIOA->BSRR = (1UL << (GPIO_PIN_5 + 16U));
```

Unlike an `ODR` read-modify-write, a `BSRR` write does not require software to read `ODR` first. This avoids that particular read-modify-write race. It does not mean the CPU cannot be interrupted before or after the register write.

---

## 11. LCKR: Configuration Lock

`LCKR` can lock configuration for selected pins. Its lower 16 bits select pins, and bit 16 is the lock key (`LCKK`).

The lock uses a specific key sequence: write the selected pin mask with `LCKK` set, write it with `LCKK` cleared, write it with `LCKK` set again, then perform the required reads to complete the sequence. Follow the STM32F446 reference manual for the exact sequence and confirmation behavior.

A locked pin’s configuration cannot be changed until reset. Locking is optional and is rarely needed in basic GPIO applications.

---

## 12. AFRL and AFRH: Alternate Functions

The driver represents the two alternate-function registers as `AFR[0]` and `AFR[1]`:

| Driver field | Register | Pins |
|---|---|---|
| `AFR[0]` | AFRL | 0–7 |
| `AFR[1]` | AFRH | 8–15 |

Each pin has a four-bit alternate-function selection, AF0 through AF15. For pin `n`:

```c
uint32_t afrIndex = n / 8U;
uint32_t afrShift = (n % 8U) * 4U;
```

For example, the following selects AF7 for PA9:

```c
uint32_t afrIndex = 9U / 8U;
uint32_t afrShift = (9U % 8U) * 4U;

GPIOA->AFR[afrIndex] =
    (GPIOA->AFR[afrIndex] & ~(0xFUL << afrShift))
    | (GPIO_AF7 << afrShift);
```

The example only selects the AF number. PA9 must also be configured for alternate-function mode in `MODER`, and AF7 must be valid for the desired PA9 signal. Verify pin-to-function mappings in the STM32F446 datasheet.

---

## 13. GPIO Clock and Interrupt Notes

Enable the port’s AHB1 clock before configuring or using its GPIO registers. For example, GPIOA uses bit 0 of `RCC_AHB1ENR`.

External interrupts use additional peripherals; they are not configured only through the GPIO register set:

- `SYSCFG_EXTICR` selects which GPIO port is connected to an EXTI line.
- EXTI registers configure the line’s interrupt/event behavior and edge selection.
- The NVIC enables and prioritizes the corresponding interrupt.

Consult the STM32F446 reference manual for the correct EXTI and NVIC setup.

---

## 14. Summary

- `MODER` selects input, output, alternate-function, or analog mode.
- `OTYPER` selects push-pull or open-drain behavior.
- `OSPEEDR` selects output slew-rate characteristics, not toggle frequency.
- `PUPDR` selects no pull, pull-up, or pull-down.
- `IDR` reads the digital pin level; `ODR` stores the output latch value.
- `BSRR` sets or resets pins with a single register write.
- `AFR[0]` and `AFR[1]` select alternate functions for pins 0–7 and 8–15.
- Enable the GPIO port clock before using its registers.
- Check the exact package pinout, board wiring, and STM32F446 datasheet before choosing pins.