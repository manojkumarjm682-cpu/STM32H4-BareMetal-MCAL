# STM32F446 GPIO Driver — Technical Reference

## Table of Contents

1. [Introduction](#1-introduction)
2. [GPIO Fundamentals](#2-gpio-fundamentals)
3. [Driver Architecture](#3-driver-architecture)
4. [Register Map](#4-register-map)
5. [GPIO Configuration](#5-gpio-configuration)
6. [Alternate Functions](#6-alternate-functions)
7. [EXTI and NVIC](#7-exti-and-nvic)
8. [Driver API](#8-driver-api)
9. [Bare-Metal Usage Examples](#9-bare-metal-usage-examples)
10. [Important Notes and Troubleshooting](#10-important-notes-and-troubleshooting)

---

## 1. Introduction

This document describes the GPIO hardware and bare-metal GPIO driver for the **STM32F446** family.

The STM32F446 uses the STM32F4 bus and register layout. Its GPIO peripherals are on **AHB1**; they are not on the STM32H7 AHB4 bus. Check the datasheet for the exact MCU ordering code, package pinout, and board connections before selecting pins.

---

## 2. GPIO Fundamentals

GPIO means **General-Purpose Input/Output**. A GPIO pin can be configured as:

- Input
- General-purpose output
- Alternate function
- Analog

The port registers configure the pin’s mode, output type, speed, pull configuration, data, and alternate function. The GPIO pin’s available features depend on the exact part, package, and board.

### Output types

**Push-pull** can actively drive the output high or low. The actual pin voltage and current depend on the supply, external load, and MCU electrical limits.

**Open-drain** can pull the output low or release it to high impedance; it does not actively drive the pin high. A pull-up is needed when the line must reach a high level. I²C commonly uses open-drain signaling with appropriately selected pull-ups.

### Output speed

`OSPEEDR` selects the output driver’s slew-rate setting. It does not configure GPIO toggle frequency or a peripheral’s clock. Choose the lowest setting that meets the signal’s timing and electrical requirements.

---

## 3. Driver Architecture

The application calls driver functions, and the driver configures the STM32F4 peripheral registers.

```text
Application
    │
    ▼
GPIO driver API
    │
    ├── RCC clock control
    ├── GPIO register configuration
    └── EXTI/NVIC configuration when requested
    │
    ▼
STM32F446 peripherals and physical pins
```

The driver is bare-metal and does not require FreeRTOS or another RTOS. Application code is responsible for `main()`, interrupt handlers, timing, and any required peripheral initialization.

---

## 4. Register Map

### 4.1 GPIO port addresses

The STM32F446 GPIO port base addresses are:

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

These are family register-map addresses. They do not guarantee that every port or pin is bonded out on a particular package.

GPIO clocks are enabled through `RCC_AHB1ENR`; GPIO port reset bits are in `RCC_AHB1RSTR`.

### 4.2 GPIO register offsets

| Register | Offset | Purpose |
|---|---:|---|
| `MODER` | `0x00` | Selects pin mode |
| `OTYPER` | `0x04` | Selects push-pull or open-drain |
| `OSPEEDR` | `0x08` | Selects output slew rate |
| `PUPDR` | `0x0C` | Selects no pull, pull-up, or pull-down |
| `IDR` | `0x10` | Reads input levels |
| `ODR` | `0x14` | Stores output latch values |
| `BSRR` | `0x18` | Sets or resets output bits |
| `LCKR` | `0x1C` | Locks selected pin configuration |
| `AFR[0]` | `0x20` | Alternate functions for pins 0–7 |
| `AFR[1]` | `0x24` | Alternate functions for pins 8–15 |

The driver’s `GPIO_RegDef_t` structure must preserve these offsets and register order.

---

## 5. GPIO Configuration

### 5.1 Pin modes

`MODER` uses two bits per pin:

| Field value | Mode |
|---|---|
| `00` | Input |
| `01` | General-purpose output |
| `10` | Alternate function |
| `11` | Analog |

For pin `n`, its field starts at bit `2 × n`.

### 5.2 Output type

`OTYPER` uses one bit per pin:

| Bit value | Output type |
|---|---|
| `0` | Push-pull |
| `1` | Open-drain |

### 5.3 Speed and pulls

`OSPEEDR` uses two bits per pin:

| Field value | Driver macro |
|---|---|
| `00` | `GPIO_SPEED_LOW` |
| `01` | `GPIO_SPEED_MEDIUM` |
| `10` | `GPIO_SPEED_HIGH` |
| `11` | `GPIO_SPEED_VERYHIGH` |

`PUPDR` also uses two bits per pin:

| Field value | Driver macro |
|---|---|
| `00` | `GPIO_NO_PUPD` |
| `01` | `GPIO_PIN_PU` |
| `10` | `GPIO_PIN_PD` |
| `11` | Reserved |

Internal pulls are weak and their characteristics are specified in the MCU documentation. Do not assume a fixed resistance. Use an external resistor when the circuit requires defined electrical characteristics.

### 5.4 Driver initialization example

The project’s header uses `GPIO_Handle_t` and `GPIO_PinConfig_t`. The driver enables the selected GPIO port clock during `GPIO_Init()`.

```c
#include "stm32f4xx_gpio.h"

static void led_init(void)
{
    GPIO_Handle_t led = {0};

    led.pGPIOx = GPIOB;
    led.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_0;
    led.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_OUTPUT;
    led.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_LOW;
    led.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;
    led.GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_PP;

    GPIO_Init(&led);
}
```

This example assumes PB0 is available and connected appropriately on the board. Verify the board schematic and package pinout.

---

## 6. Alternate Functions

In alternate-function mode, `MODER` is set to `10`, and `AFR[0]` or `AFR[1]` selects an AF number from AF0 through AF15.

For pin `n`:

```c
uint32_t afrIndex = n / 8U;
uint32_t afrShift = (n % 8U) * 4U;
```

The AF number is specific to the pin and peripheral signal. Find it in the STM32F446 datasheet; do not assume mappings from another STM32 family apply.

For example, PA2 can be used as USART2_TX on AF7 on the STM32F446. Configure the GPIO pin and configure USART2 separately. Selecting an AF does not enable or initialize the peripheral.

---

## 7. EXTI and NVIC

### 7.1 EXTI routing

GPIO external interrupts use the `SYSCFG` and `EXTI` peripherals:

1. Enable the GPIO port clock.
2. Enable the SYSCFG clock.
3. Use `SYSCFG_EXTICR` to connect a GPIO port to the corresponding EXTI line.
4. Configure the EXTI trigger edge and unmask the line.
5. Enable the corresponding IRQ in the NVIC.
6. Implement the correct interrupt handler and clear the EXTI pending flag.

An EXTI line number corresponds to the GPIO pin number. Only one GPIO port can be selected for a given EXTI line at a time.

On STM32F4, clear an EXTI pending bit by writing `1` to that bit in `EXTI_PR`. Do not clear it using a read-modify-write operation.

### 7.2 STM32F446 EXTI IRQ groups

| EXTI lines | IRQ number | Handler |
|---|---:|---|
| 0 | 6 | `EXTI0_IRQHandler` |
| 1 | 7 | `EXTI1_IRQHandler` |
| 2 | 8 | `EXTI2_IRQHandler` |
| 3 | 9 | `EXTI3_IRQHandler` |
| 4 | 10 | `EXTI4_IRQHandler` |
| 5–9 | 23 | `EXTI9_5_IRQHandler` |
| 10–15 | 40 | `EXTI15_10_IRQHandler` |

The project header defines `IRQ_NO_EXTI15_10` as 40. Confirm IRQ numbers and handler names against the STM32F446 documentation when using other lines.

### 7.3 Interrupt priority

The Cortex-M4 NVIC uses lower numerical values for higher priorities. This project defines `NO_PR_BITS_IMPLEMENTED` as 4, so the driver’s priority API supports values from 0 to 15.

The GPIO driver’s current `GPIO_Init()` implementation assigns priority 15 and enables the NVIC interrupt for interrupt-mode pins. If the application needs a different priority, configure it after initialization.

An interrupt handler must service the relevant EXTI line and clear its pending flag. Keep interrupt handlers short; perform longer work in the main loop or another suitable bare-metal mechanism.

---

## 8. Driver API

The following declarations are provided by `stm32f4xx_gpio.h`.

### Clock and initialization

```c
void GPIO_PeriClockControl(GPIO_RegDef_t *pGPIOx, uint8_t EnorDi);
void GPIO_Init(GPIO_Handle_t *pGPIOHandle);
void GPIO_DeInit(GPIO_RegDef_t *pGPIOx);
```

### Input operations

```c
uint8_t GPIO_ReadFromInputPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber);
uint16_t GPIO_ReadFromInputPort(GPIO_RegDef_t *pGPIOx);
```

### Output operations

```c
void GPIO_WriteToOutputPin(GPIO_RegDef_t *pGPIOx,
                           uint8_t PinNumber,
                           uint8_t Value);

void GPIO_WriteToOutputPort(GPIO_RegDef_t *pGPIOx, uint16_t Value);
void GPIO_ToggleOutputPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber);
```

`GPIO_WriteToOutputPin()` uses `BSRR` for a single set/reset register write. `GPIO_WriteToOutputPort()` writes the port’s `ODR`; it replaces the output latch value for the whole port.

### Interrupt and utility functions

```c
void GPIO_IRQInterruptConfig(uint8_t IRQNumber, uint8_t EnorDi);
void GPIO_IRQPriorityConfig(uint8_t IRQNumber, uint32_t IRQPriority);
uint8_t GPIO_BASEADDR_TO_CODE(GPIO_RegDef_t *pGPIOx);
```

The project also declares `GPIO_GetConfigByMode()` and `GPIO_TEST()`. `GPIO_TEST()` contains board-specific test assumptions; review its pin choices before using it on a different board.

---

## 9. Bare-Metal Usage Examples

### 9.1 Configure and control an output

```c
#include "stm32f4xx_gpio.h"

int main(void)
{
    GPIO_Handle_t led = {0};

    led.pGPIOx = GPIOB;
    led.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_0;
    led.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_OUTPUT;
    led.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_LOW;
    led.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;
    led.GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_PP;

    GPIO_Init(&led);

    while (1)
    {
        GPIO_WriteToOutputPin(GPIOB, GPIO_PIN_0, GPIO_PIN_SET);

        /* Replace this placeholder with a board-appropriate delay. */
        for (volatile uint32_t i = 0U; i < 100000U; ++i) { }

        GPIO_WriteToOutputPin(GPIOB, GPIO_PIN_0, GPIO_PIN_RESET);

        for (volatile uint32_t i = 0U; i < 100000U; ++i) { }
    }
}
```

The loop delay is not a calibrated timebase. Use a timer or another clock-based delay if accurate timing is required.

### 9.2 Configure an input

```c
#include "stm32f4xx_gpio.h"

static void button_init(void)
{
    GPIO_Handle_t button = {0};

    button.pGPIOx = GPIOC;
    button.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_13;
    button.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_INPUT;
    button.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_LOW;
    button.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;

    GPIO_Init(&button);
}

static uint8_t button_read(void)
{
    return GPIO_ReadFromInputPin(GPIOC, GPIO_PIN_13);
}
```

Choose the pull configuration based on the board circuit. Do not assume PC13 is connected to a button or that its active level is the same on every board.

### 9.3 Configure an EXTI handler

For interrupt-mode configuration, use the GPIO mode and EXTI support provided by the project. The following illustrates the handler-side pending-bit check for PC13; it does not replace the required GPIO, SYSCFG, EXTI, and NVIC initialization.

```c
void EXTI15_10_IRQHandler(void)
{
    if ((EXTI->PR & (1UL << 13U)) != 0U)
    {
        EXTI->PR = (1UL << 13U); /* Write 1 to clear EXTI13 pending flag. */

        /* Set a volatile event flag here; handle application work in main. */
    }
}
```

If the application accesses EXTI directly, it must have a correct EXTI register definition and initialization. Avoid adding a second conflicting EXTI definition if one already exists in the project.

### 9.4 Configure an alternate-function pin

Use `GPIO_MODE_ALTFN` and the AF number specified for that pin and signal in the STM32F446 datasheet. The GPIO driver configures the pin routing; the application must separately enable and configure the peripheral.

---

## 10. Important Notes and Troubleshooting

| Symptom | Possible cause or check |
|---|---|
| Pin does not respond | Confirm the port clock, pin mode, package pinout, and board connection. |
| Input value is unstable | Check the external circuit and configure an appropriate pull-up or pull-down. |
| Output voltage is unexpected | Check output type, load, supply, and electrical limits; use `IDR` to sample the pin level. |
| Alternate-function signal is absent | Verify the pin-to-AF mapping, GPIO mode, peripheral clock, and peripheral configuration. |
| EXTI interrupt does not fire | Check SYSCFG routing, EXTI trigger and mask, NVIC enable, vector name, and pending-bit handling. |
| Signal has ringing or excessive EMI | Consider a lower `OSPEEDR` setting and review the board’s signal integrity. |

### Key points

- STM32F446 GPIO ports use **AHB1**, not AHB4.
- The GPIO register block has nine registers through `AFR[1]`.
- Use the STM32F446 datasheet to verify pin availability and AF mappings.
- Enable the port clock before configuring or using its GPIO registers.
- `BSRR` sets or resets pins with one register write; it does not mean the CPU cannot be interrupted around that write.
- This driver is bare-metal and does not require FreeRTOS.

---

**Target family:** STM32F4  
**Example MCU:** STM32F446  
**Register references:** STM32F446 reference manual RM0390 and the applicable STM32F446 datasheet.