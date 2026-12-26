#ifndef STM32F4XX_GPIO_H_
#define STM32F4XX_GPIO_H_

#include <stdint.h>
#include "stm32f4xx_rcc.h"

/* STM32F446 GPIO ports are on AHB1. */
#define AHB1PERIPH_BASE  0x40020000UL

#define GPIOA_BASE       (AHB1PERIPH_BASE + 0x0000UL)
#define GPIOB_BASE       (AHB1PERIPH_BASE + 0x0400UL)
#define GPIOC_BASE       (AHB1PERIPH_BASE + 0x0800UL)
#define GPIOD_BASE       (AHB1PERIPH_BASE + 0x0C00UL)
#define GPIOE_BASE       (AHB1PERIPH_BASE + 0x1000UL)
#define GPIOF_BASE       (AHB1PERIPH_BASE + 0x1400UL)
#define GPIOG_BASE       (AHB1PERIPH_BASE + 0x1800UL)
#define GPIOH_BASE       (AHB1PERIPH_BASE + 0x1C00UL)
#define GPIOI_BASE       (AHB1PERIPH_BASE + 0x2000UL)

typedef struct
{
    volatile uint32_t MODER;       /* 0x00 */
    volatile uint32_t OTYPER;      /* 0x04 */
    volatile uint32_t OSPEEDR;     /* 0x08 */
    volatile uint32_t PUPDR;       /* 0x0C */
    volatile uint32_t IDR;         /* 0x10 */
    volatile uint32_t ODR;         /* 0x14 */
    volatile uint32_t BSRR;        /* 0x18 */
    volatile uint32_t LCKR;        /* 0x1C */
    volatile uint32_t AFR[2];      /* 0x20, 0x24 */
} GPIO_RegDef_t;

#define GPIOA ((GPIO_RegDef_t *)(uintptr_t)GPIOA_BASE)
#define GPIOB ((GPIO_RegDef_t *)(uintptr_t)GPIOB_BASE)
#define GPIOC ((GPIO_RegDef_t *)(uintptr_t)GPIOC_BASE)
#define GPIOD ((GPIO_RegDef_t *)(uintptr_t)GPIOD_BASE)
#define GPIOE ((GPIO_RegDef_t *)(uintptr_t)GPIOE_BASE)
#define GPIOF ((GPIO_RegDef_t *)(uintptr_t)GPIOF_BASE)
#define GPIOG ((GPIO_RegDef_t *)(uintptr_t)GPIOG_BASE)
#define GPIOH ((GPIO_RegDef_t *)(uintptr_t)GPIOH_BASE)
#define GPIOI ((GPIO_RegDef_t *)(uintptr_t)GPIOI_BASE)

#define ENABLE                  1U
#define DISABLE                 0U
#define GPIO_PIN_SET            ENABLE
#define GPIO_PIN_RESET          DISABLE

/* Hardware MODER values; interrupt modes are driver-level modes. */
#define GPIO_MODE_INPUT         0U
#define GPIO_MODE_OUTPUT        1U
#define GPIO_MODE_ALTFN         2U
#define GPIO_MODE_ANALOG        3U
#define GPIO_MODE_IT_FT         4U
#define GPIO_MODE_IT_RT         5U
#define GPIO_MODE_IT_RFT        6U

#define GPIO_OP_TYPE_PP         0U
#define GPIO_OP_TYPE_OD         1U

#define GPIO_SPEED_LOW          0U
#define GPIO_SPEED_MEDIUM       1U
#define GPIO_SPEED_HIGH         2U
#define GPIO_SPEED_VERYHIGH     3U

#define GPIO_NO_PUPD            0U
#define GPIO_PIN_PU             1U
#define GPIO_PIN_PD             2U

/* Pin numbers are bit indices, 0 through 15. */
#define GPIO_PIN_0              0U
#define GPIO_PIN_1              1U
#define GPIO_PIN_2              2U
#define GPIO_PIN_3              3U
#define GPIO_PIN_4              4U
#define GPIO_PIN_5              5U
#define GPIO_PIN_6              6U
#define GPIO_PIN_7              7U
#define GPIO_PIN_8              8U
#define GPIO_PIN_9              9U
#define GPIO_PIN_10             10U
#define GPIO_PIN_11             11U
#define GPIO_PIN_12             12U
#define GPIO_PIN_13             13U
#define GPIO_PIN_14             14U
#define GPIO_PIN_15             15U

#define GPIO_AF0                0U
#define GPIO_AF1                1U
#define GPIO_AF2                2U
#define GPIO_AF3                3U
#define GPIO_AF4                4U
#define GPIO_AF5                5U
#define GPIO_AF6                6U
#define GPIO_AF7                7U
#define GPIO_AF8                8U
#define GPIO_AF9                9U
#define GPIO_AF10               10U
#define GPIO_AF11               11U
#define GPIO_AF12               12U
#define GPIO_AF13               13U
#define GPIO_AF14               14U
#define GPIO_AF15               15U

/* Cortex-M4 external interrupt number for EXTI lines 10-15. */
#define IRQ_NO_EXTI15_10        40U
#define NO_PR_BITS_IMPLEMENTED  4U

#define TEST1_PUSHPULL           1U
#define TEST2_OPENDRAIN          2U
#define TEST3_OPENDRAIN_WITHPU   3U
#define TEST4_BUTTON_INPUT       4U
#define TEST5_BUTTON_ISR         5U

typedef struct
{
    uint32_t GPIO_PinNumber;
    uint32_t GPIO_PinMode;
    uint32_t GPIO_PinSpeed;
    uint32_t GPIO_PinPuPdControl;
    uint32_t GPIO_PinOPType;
    uint32_t GPIO_PinAltFunMode;
} GPIO_PinConfig_t;

typedef struct
{
    GPIO_RegDef_t *pGPIOx;
    GPIO_PinConfig_t GPIO_PinConfig;
} GPIO_Handle_t;

typedef struct
{
    uint8_t GPIO_OutputType;
    uint8_t GPIO_PullConfig;
} GPIO_ConfigMode_t;

void GPIO_GetConfigByMode(uint8_t testMode, GPIO_ConfigMode_t *pConfig);
int GPIO_TEST(uint8_t testMode);

void GPIO_PeriClockControl(GPIO_RegDef_t *pGPIOx, uint8_t EnorDi);
void GPIO_Init(GPIO_Handle_t *pGPIOHandle);
void GPIO_DeInit(GPIO_RegDef_t *pGPIOx);

uint8_t GPIO_ReadFromInputPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber);
uint16_t GPIO_ReadFromInputPort(GPIO_RegDef_t *pGPIOx);

void GPIO_WriteToOutputPin(GPIO_RegDef_t *pGPIOx,
                           uint8_t PinNumber,
                           uint8_t Value);
void GPIO_WriteToOutputPort(GPIO_RegDef_t *pGPIOx, uint16_t Value);
void GPIO_ToggleOutputPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber);

void GPIO_IRQInterruptConfig(uint8_t IRQNumber, uint8_t EnorDi);
void GPIO_IRQPriorityConfig(uint8_t IRQNumber, uint32_t IRQPriority);

uint8_t GPIO_BASEADDR_TO_CODE(GPIO_RegDef_t *pGPIOx);

#endif /* STM32F4XX_GPIO_H_ */
