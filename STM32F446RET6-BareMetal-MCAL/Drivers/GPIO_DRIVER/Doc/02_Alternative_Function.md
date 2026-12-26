# Chapter 2 — STM32F4 GPIO Alternate Functions

## Table of Contents

- [2.1 Introduction](#21-introduction)
- [2.2 Why Alternate Functions Are Needed](#22-why-alternate-functions-are-needed)
- [2.3 MODER and AFR](#23-moder-and-afr)
- [2.4 Finding an AF Mapping](#24-finding-an-af-mapping)
- [2.5 Example: USART2_TX on PA2](#25-example-usart2_tx-on-pa2)
- [2.6 Example: SPI1_SCK on PA5](#26-example-spi1_sck-on-pa5)
- [2.7 GPIO Settings and Peripheral Configuration](#27-gpio-settings-and-peripheral-configuration)
- [2.8 Summary](#28-summary)

---

## 2.1 Introduction

A GPIO pin can be configured in one of four modes:

- Input
- General-purpose output
- Alternate function
- Analog

In alternate-function mode, a pin is connected internally to a supported peripheral signal. This lets peripherals such as USART, SPI, I2C, timers, CAN, USB, and SAI communicate through the MCU’s external pins.

The available peripherals and pin mappings depend on the exact MCU and package. This chapter is about the **STM32F446**, not STM32H7.

---

## 2.2 Why Alternate Functions Are Needed

A physical pin may support several functions. For example, a pin may be usable as a GPIO or may carry a signal from a peripheral.

The GPIO configuration selects whether the pin operates as a regular GPIO or uses an alternate function. The alternate-function selection then chooses the supported peripheral signal for that pin.

Only select a function listed for that specific pin in the STM32F446 datasheet. Do not assume that a mapping from an STM32H7 or another STM32 part also applies to the F446.

---

## 2.3 MODER and AFR

These registers have different roles:

- `MODER` selects the pin’s operating mode. Alternate-function mode is `10`.
- `AFR[0]` and `AFR[1]` select an alternate-function number, AF0 through AF15.

In the GPIO driver, `AFR[0]` represents AFRL (pins 0–7), and `AFR[1]` represents AFRH (pins 8–15). Each pin has a four-bit AF field.

For pin `n`:

```c
uint32_t afrIndex = n / 8U;
uint32_t afrShift = (n % 8U) * 4U;
```

The AF number is specified by the datasheet. It is not calculated from the pin number.

---

## 2.4 Finding an AF Mapping

To configure an alternate-function signal:

1. Choose the peripheral and signal required by the application.
2. Find pins supporting that signal in the **STM32F446 datasheet**.
3. Check that the selected pin is available on your package and board.
4. Record the AF number shown for that pin and signal.
5. Configure the GPIO pin for alternate-function mode and select that AF number.
6. Configure the peripheral itself using its peripheral registers.

Use the datasheet’s STM32F446 alternate-function table. For register details, consult the STM32F446 reference manual, RM0390.

---

## 2.5 Example: USART2_TX on PA2

On the STM32F446, PA2 supports `USART2_TX` on AF7. Confirm the mapping for your exact package in its datasheet.

This configures PA2’s GPIO mode and AF selection:

```c
uint32_t pin = GPIO_PIN_2;
uint32_t modeShift = 2U * pin;
uint32_t afrIndex = pin / 8U;
uint32_t afrShift = (pin % 8U) * 4U;

/* Enable GPIOA's AHB1 clock before accessing its registers. */
GPIOA_PCLK_EN();

/* Select AF7 in PA2's AFR field. */
GPIOA->AFR[afrIndex] =
    (GPIOA->AFR[afrIndex] & ~(0xFUL << afrShift))
    | (GPIO_AF7 << afrShift);

/* Select alternate-function mode for PA2. */
GPIOA->MODER =
    (GPIOA->MODER & ~(3UL << modeShift))
    | (GPIO_MODE_ALTFN << modeShift);
```

This does **not** configure USART2’s baud rate, word length, or enable state. Those are configured separately in the USART peripheral.

---

## 2.6 Example: SPI1_SCK on PA5

On the STM32F446, PA5 supports `SPI1_SCK` on AF5. Confirm the mapping for your exact package in its datasheet.

```c
uint32_t pin = GPIO_PIN_5;
uint32_t modeShift = 2U * pin;
uint32_t afrIndex = pin / 8U;
uint32_t afrShift = (pin % 8U) * 4U;

GPIOA_PCLK_EN();

GPIOA->AFR[afrIndex] =
    (GPIOA->AFR[afrIndex] & ~(0xFUL << afrShift))
    | (GPIO_AF5 << afrShift);

GPIOA->MODER =
    (GPIOA->MODER & ~(3UL << modeShift))
    | (GPIO_MODE_ALTFN << modeShift);
```

The SPI peripheral must also be configured and enabled separately.

---

## 2.7 GPIO Settings and Peripheral Configuration

Selecting an alternate function only routes the pin signal; it does not configure or enable the peripheral.

Depending on the signal, configure the GPIO’s:

- Output type with `OTYPER`
- Output speed with `OSPEEDR`
- Pull-up or pull-down with `PUPDR`
- AF selection with `AFR[0]` or `AFR[1]`
- Mode with `MODER`

The peripheral also needs its own clock and register configuration. Enable the peripheral clock through the appropriate RCC enable register.

In alternate-function mode, the selected peripheral controls the pin’s peripheral signal. GPIO electrical settings such as output type, speed, and pull configuration may still affect the pin. `ODR` and `BSRR` are not used to drive the alternate-function output signal.

A typical setup order is:

1. Enable the GPIO port clock.
2. Configure the GPIO electrical settings and AF field.
3. Configure the pin’s `MODER` field for alternate-function mode.
4. Enable and configure the peripheral through its RCC and peripheral registers.

Follow the relevant peripheral documentation and board requirements when choosing pull and speed settings.

---

## 2.8 Summary

- Alternate-function mode connects a GPIO pin to a supported peripheral signal.
- `MODER` selects alternate-function mode; `AFR[0]` or `AFR[1]` selects the AF number.
- The AF number comes from the **STM32F446 datasheet** and is specific to the pin and signal.
- The AF number is not calculated or guessed.
- AFR routing does not configure or enable the peripheral.
- Check the exact package pinout and board wiring before using a pin.