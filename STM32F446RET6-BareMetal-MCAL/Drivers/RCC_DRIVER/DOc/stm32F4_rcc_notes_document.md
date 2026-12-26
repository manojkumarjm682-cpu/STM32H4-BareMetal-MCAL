# STM32F446 RCC (Reset and Clock Control) Notes

**Created:** December 26, 2026  
**Target MCU:** STM32F446RET6 — verify the exact part number printed on your MCU.

## What is RCC?

RCC controls the MCU’s clock sources, clock distribution, peripheral clock enables, and peripheral resets. Peripherals such as GPIO, SPI, USART, I2C, and timers need their clocks enabled before use.

## STM32F446 clock architecture

The STM32F446 uses the STM32F4 bus layout—not the STM32H7 AHB4 layout.

```text
HSI / HSE / PLL
       ↓
     SYSCLK
       ↓
 AHB prescaler → HCLK
       ├── AHB peripherals
       ├── Cortex-M4 system
       └── APB prescalers
             ├── PCLK1 (APB1)
             └── PCLK2 (APB2)
```

| Bus | Examples |
|---|---|
| AHB1 | GPIO ports, DMA, CRC |
| AHB2 | USB OTG FS |
| AHB3 | Flexible memory controller |
| APB1 | I2C, SPI2/SPI3, USART2/3, timers |
| APB2 | SYSCFG, SPI1/SPI4, USART1/6, ADC, timers |

The precise peripherals and clock bits are listed in the STM32F446 reference manual.

## Clock sources

| Source | Description |
|---|---|
| HSI | Internal high-speed oscillator; 16 MHz on STM32F446 |
| HSE | External high-speed clock source, typically a crystal or oscillator |
| PLL | Uses HSI or HSE to generate a higher-frequency clock |
| LSI | Internal low-speed clock, used by features such as the independent watchdog |
| LSE | External 32.768 kHz clock, commonly used for the RTC |

After reset, the MCU starts from HSI. The default bus prescalers are divide-by-1, so the initial system and bus clocks are based on HSI unless startup code changes them.

## PLL overview

The PLL uses the `PLLCFGR` register. Its configuration includes the PLL input source, `PLLM`, `PLLN`, `PLLP`, and `PLLQ`.

Conceptually:

```text
PLL input frequency = PLL source frequency / PLLM
VCO frequency       = PLL input frequency × PLLN
PLL output          = VCO frequency / PLLP
```

Use the limits and formulas in the STM32F446 datasheet and reference manual when configuring the PLL. Do not select the PLL as SYSCLK until it is configured and reports ready.

The STM32F446 can operate up to 180 MHz under the required voltage, flash-latency, and overdrive conditions. Do not assume that setting the PLL alone makes a clock configuration safe.

## Important RCC registers

The RCC peripheral base address is `0x40023800`.

| Register | Purpose |
|---|---|
| `RCC_CR` | Enables and reports oscillator/PLL status |
| `RCC_PLLCFGR` | Configures the main PLL |
| `RCC_CFGR` | Selects SYSCLK and configures AHB/APB prescalers |
| `RCC_CIR` | Clock interrupt control and status |
| `RCC_AHB1RSTR` | Resets AHB1 peripherals, including GPIO |
| `RCC_AHB2RSTR` | Resets AHB2 peripherals |
| `RCC_AHB3RSTR` | Resets AHB3 peripherals |
| `RCC_APB1RSTR` | Resets APB1 peripherals |
| `RCC_APB2RSTR` | Resets APB2 peripherals |
| `RCC_AHB1ENR` | Enables AHB1 peripheral clocks, including GPIO |
| `RCC_AHB2ENR` | Enables AHB2 peripheral clocks |
| `RCC_AHB3ENR` | Enables AHB3 peripheral clocks |
| `RCC_APB1ENR` | Enables APB1 peripheral clocks |
| `RCC_APB2ENR` | Enables APB2 peripheral clocks |
| `RCC_BDCR` | Backup-domain and LSE control |
| `RCC_CSR` | LSI control and reset flags |

For STM32F446, GPIO clocks are enabled through `AHB1ENR`, not `AHB4ENR`.

## GPIO clock enable

GPIOA–GPIOI clock-enable bits are bits 0–8 of `RCC_AHB1ENR`.

```c
RCC->AHB1ENR |= (1U << 0); /* Enable GPIOA clock */
```

Enable the relevant GPIO clock before accessing that port’s registers. Although the family register map includes GPIO ports, only use pins bonded out on your exact package and board.

## Peripheral reset

GPIO reset bits are in `RCC_AHB1RSTR`, at the same bit positions as their AHB1 clock-enable bits.

A reset briefly sets and then clears the peripheral’s reset bit. Resetting a peripheral returns its registers to their reset state; it does not configure the peripheral for use.

## APB timer clocks

When an APB prescaler is greater than 1, timer peripherals on that APB bus may receive a timer clock different from the corresponding PCLK. Check the STM32F446 clock-tree documentation and `TIMPRE` configuration in `RCC_DCKCFGR` when calculating timer frequencies.

## Recommended peripheral initialization order

1. Enable the peripheral clock in the correct RCC enable register.
2. Configure the peripheral registers.
3. Use the peripheral.
4. Configure clock sources and prescalers only with the required readiness checks and safe transition order.

## Driver organization

```text
Drivers/
├── RCC_DRIVER/
│   ├── Inc/
│   │   └── stm32f4xx_rcc.h
│   └── Src/
│       └── stm32f4xx_rcc.c
└── GPIO_DRIVER/
    ├── Inc/
    │   └── stm32f4xx_gpio.h
    └── Src/
        └── stm32f4xx_gpio.c
```

Keep MCU-specific register definitions and clock operations in the driver layer rather than duplicating raw register access throughout application code.

## Documentation references

Use the STM32F446 reference manual **RM0390** for RCC register descriptions and clock-tree details, and the STM32F446 datasheet for electrical limits, package pinout, and maximum operating conditions.

