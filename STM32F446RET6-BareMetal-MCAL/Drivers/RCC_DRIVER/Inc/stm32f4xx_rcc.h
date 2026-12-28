/*
 * stm32f4xx_rcc.h
 * Created on: December 26, 2026
 * Author: manoj
 */

#ifndef STM32F4XX_RCC_H_
#define STM32F4XX_RCC_H_

#include <stdint.h>
#include <stddef.h>

#define RCC_BASE_ADDRESS  0x40023800UL

typedef struct
{
    volatile uint32_t CR;             /* 0x00 */
    volatile uint32_t PLLCFGR;        /* 0x04 */
    volatile uint32_t CFGR;           /* 0x08 */
    volatile uint32_t CIR;            /* 0x0C */

    volatile uint32_t AHB1RSTR;       /* 0x10 */
    volatile uint32_t AHB2RSTR;       /* 0x14 */
    volatile uint32_t AHB3RSTR;       /* 0x18 */
    volatile uint32_t RESERVED0;      /* 0x1C */

    volatile uint32_t APB1RSTR;       /* 0x20 */
    volatile uint32_t APB2RSTR;       /* 0x24 */
    volatile uint32_t RESERVED1[2];   /* 0x28-0x2C */

    volatile uint32_t AHB1ENR;        /* 0x30 */
    volatile uint32_t AHB2ENR;        /* 0x34 */
    volatile uint32_t AHB3ENR;        /* 0x38 */
    volatile uint32_t RESERVED2;      /* 0x3C */

    volatile uint32_t APB1ENR;        /* 0x40 */
    volatile uint32_t APB2ENR;        /* 0x44 */
    volatile uint32_t RESERVED3[2];   /* 0x48-0x4C */

    volatile uint32_t AHB1LPENR;      /* 0x50 */
    volatile uint32_t AHB2LPENR;      /* 0x54 */
    volatile uint32_t AHB3LPENR;      /* 0x58 */
    volatile uint32_t RESERVED4;      /* 0x5C */

    volatile uint32_t APB1LPENR;      /* 0x60 */
    volatile uint32_t APB2LPENR;      /* 0x64 */
    volatile uint32_t RESERVED5[2];   /* 0x68-0x6C */

    volatile uint32_t BDCR;           /* 0x70 */
    volatile uint32_t CSR;            /* 0x74 */
    volatile uint32_t RESERVED6[2];   /* 0x78-0x7C */

    volatile uint32_t SSCGR;          /* 0x80 */
    volatile uint32_t PLLI2SCFGR;     /* 0x84 */
    volatile uint32_t PLLSAICFGR;     /* 0x88 */
    volatile uint32_t DCKCFGR;        /* 0x8C */
    volatile uint32_t CKGATENR;       /* 0x90 */
    volatile uint32_t DCKCFGR2;      /* 0x94 */
} RCC_RegDef_t;

#define RCC ((RCC_RegDef_t *)RCC_BASE_ADDRESS)

/* GPIO clock enable/disable: AHB1ENR bits 0-8. */
#define GPIOA_PCLK_EN()  do { RCC->AHB1ENR |=  (1U << 0); } while (0)
#define GPIOB_PCLK_EN()  do { RCC->AHB1ENR |=  (1U << 1); } while (0)
#define GPIOC_PCLK_EN()  do { RCC->AHB1ENR |=  (1U << 2); } while (0)
#define GPIOD_PCLK_EN()  do { RCC->AHB1ENR |=  (1U << 3); } while (0)
#define GPIOE_PCLK_EN()  do { RCC->AHB1ENR |=  (1U << 4); } while (0)
#define GPIOF_PCLK_EN()  do { RCC->AHB1ENR |=  (1U << 5); } while (0)
#define GPIOG_PCLK_EN()  do { RCC->AHB1ENR |=  (1U << 6); } while (0)
#define GPIOH_PCLK_EN()  do { RCC->AHB1ENR |=  (1U << 7); } while (0)
#define GPIOI_PCLK_EN()  do { RCC->AHB1ENR |=  (1U << 8); } while (0)

#define GPIOA_PCLK_DI()  do { RCC->AHB1ENR &= ~(1U << 0); } while (0)
#define GPIOB_PCLK_DI()  do { RCC->AHB1ENR &= ~(1U << 1); } while (0)
#define GPIOC_PCLK_DI()  do { RCC->AHB1ENR &= ~(1U << 2); } while (0)
#define GPIOD_PCLK_DI()  do { RCC->AHB1ENR &= ~(1U << 3); } while (0)
#define GPIOE_PCLK_DI()  do { RCC->AHB1ENR &= ~(1U << 4); } while (0)
#define GPIOF_PCLK_DI()  do { RCC->AHB1ENR &= ~(1U << 5); } while (0)
#define GPIOG_PCLK_DI()  do { RCC->AHB1ENR &= ~(1U << 6); } while (0)
#define GPIOH_PCLK_DI()  do { RCC->AHB1ENR &= ~(1U << 7); } while (0)
#define GPIOI_PCLK_DI()  do { RCC->AHB1ENR &= ~(1U << 8); } while (0)

/* GPIO peripheral resets: AHB1RSTR bits 0-8. */
#define GPIOA_REG_RESET() do { RCC->AHB1RSTR |= (1U << 0); RCC->AHB1RSTR &= ~(1U << 0); } while (0)
#define GPIOB_REG_RESET() do { RCC->AHB1RSTR |= (1U << 1); RCC->AHB1RSTR &= ~(1U << 1); } while (0)
#define GPIOC_REG_RESET() do { RCC->AHB1RSTR |= (1U << 2); RCC->AHB1RSTR &= ~(1U << 2); } while (0)
#define GPIOD_REG_RESET() do { RCC->AHB1RSTR |= (1U << 3); RCC->AHB1RSTR &= ~(1U << 3); } while (0)
#define GPIOE_REG_RESET() do { RCC->AHB1RSTR |= (1U << 4); RCC->AHB1RSTR &= ~(1U << 4); } while (0)
#define GPIOF_REG_RESET() do { RCC->AHB1RSTR |= (1U << 5); RCC->AHB1RSTR &= ~(1U << 5); } while (0)
#define GPIOG_REG_RESET() do { RCC->AHB1RSTR |= (1U << 6); RCC->AHB1RSTR &= ~(1U << 6); } while (0)
#define GPIOH_REG_RESET() do { RCC->AHB1RSTR |= (1U << 7); RCC->AHB1RSTR &= ~(1U << 7); } while (0)
#define GPIOI_REG_RESET() do { RCC->AHB1RSTR |= (1U << 8); RCC->AHB1RSTR &= ~(1U << 8); } while (0)

/* SYSCFG clock and reset: APB2 bit 14. */
#define SYSCFG_PCLK_EN() \
    do { RCC->APB2ENR |= (1U << 14); } while (0)
#define SYSCFG_PCLK_DI() \
    do { RCC->APB2ENR &= ~(1U << 14); } while (0)
#define SYSCFG_PCLK_RESET() \
    do { RCC->APB2RSTR |= (1U << 14); RCC->APB2RSTR &= ~(1U << 14); } while (0)

/* SPI peripheral clocks */
#define SPI1_PCLK_EN() do { RCC->APB2ENR |=  (1U << 12); } while (0)
#define SPI2_PCLK_EN() do { RCC->APB1ENR |=  (1U << 14); } while (0)
#define SPI3_PCLK_EN() do { RCC->APB1ENR |=  (1U << 15); } while (0)
#define SPI4_PCLK_EN() do { RCC->APB2ENR |=  (1U << 13); } while (0)

#define SPI1_PCLK_DI() do { RCC->APB2ENR &= ~(1U << 12); } while (0)
#define SPI2_PCLK_DI() do { RCC->APB1ENR &= ~(1U << 14); } while (0)
#define SPI3_PCLK_DI() do { RCC->APB1ENR &= ~(1U << 15); } while (0)
#define SPI4_PCLK_DI() do { RCC->APB2ENR &= ~(1U << 13); } while (0)

_Static_assert(offsetof(RCC_RegDef_t, AHB1ENR) == 0x30U,
               "RCC AHB1ENR offset incorrect");
_Static_assert(offsetof(RCC_RegDef_t, APB2ENR) == 0x44U,
               "RCC APB2ENR offset incorrect");
_Static_assert(offsetof(RCC_RegDef_t, DCKCFGR2) == 0x94U,
               "RCC DCKCFGR2 offset incorrect");

#endif /* STM32F4XX_RCC_H_ */
