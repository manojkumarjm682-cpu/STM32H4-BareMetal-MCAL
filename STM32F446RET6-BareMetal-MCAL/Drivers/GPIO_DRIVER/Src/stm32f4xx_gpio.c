/*
 * stm32h7xx_rcc.c
 *
 *  Created on: May 27, 2026
 *      Author: manoj
 */
#include "stm32f4xx_gpio.h"
#include "stm32f4xx_rcc.h"
#include <stddef.h>

#define EXTI_BASE_ADDRESS       0x40013C00UL
#define SYSCFG_BASE_ADDRESS     0x40013800UL
#define NVIC_ISER_BASE_ADDRESS  0xE000E100UL
#define NVIC_ICER_BASE_ADDRESS  0xE000E180UL
#define NVIC_IPR_BASE_ADDRESS   0xE000E400UL

typedef struct
{
    volatile uint32_t IMR;
    volatile uint32_t EMR;
    volatile uint32_t RTSR;
    volatile uint32_t FTSR;
    volatile uint32_t SWIER;
    volatile uint32_t PR;
} EXTI_RegDef_t;

typedef struct
{
    volatile uint32_t RESERVED0[2];
    volatile uint32_t EXTICR[4];
} SYSCFG_RegDef_t;

#define EXTI    ((EXTI_RegDef_t *)(uintptr_t)EXTI_BASE_ADDRESS)
#define SYSCFG  ((SYSCFG_RegDef_t *)(uintptr_t)SYSCFG_BASE_ADDRESS)

#define NVIC_ISER ((volatile uint32_t *)NVIC_ISER_BASE_ADDRESS)
#define NVIC_ICER ((volatile uint32_t *)NVIC_ICER_BASE_ADDRESS)
#define NVIC_IPR  ((volatile uint8_t  *)NVIC_IPR_BASE_ADDRESS)

#ifndef GPIO_MODE_IT_RT
#define GPIO_MODE_IT_RT   5U
#endif
#ifndef GPIO_MODE_IT_RFT
#define GPIO_MODE_IT_RFT  6U
#endif

/* Return the STM32F4 EXTI IRQ number for a GPIO pin. */
static uint8_t GPIO_EXTI_IRQ(uint8_t pin)
{
    if (pin <= 4U)
    {
        return (uint8_t)(6U + pin);       /* EXTI0 through EXTI4 */
    }
    if (pin <= 9U)
    {
        return 23U;                       /* EXTI5 through EXTI9 */
    }
    return 40U;                           /* EXTI10 through EXTI15 */
}

uint8_t GPIO_BASEADDR_TO_CODE(GPIO_RegDef_t *pGPIOx)
{
    if (pGPIOx == GPIOA) return 0U;
    if (pGPIOx == GPIOB) return 1U;
    if (pGPIOx == GPIOC) return 2U;
    if (pGPIOx == GPIOD) return 3U;
    if (pGPIOx == GPIOE) return 4U;
    if (pGPIOx == GPIOF) return 5U;
    if (pGPIOx == GPIOG) return 6U;
    if (pGPIOx == GPIOH) return 7U;
    if (pGPIOx == GPIOI) return 8U;

    return 0xFFU;
}

void GPIO_PeriClockControl(GPIO_RegDef_t *pGPIOx, uint8_t EnorDi)
{
    uint8_t portCode = GPIO_BASEADDR_TO_CODE(pGPIOx);

    if (portCode > 8U)
    {
        return;
    }

    if (EnorDi == ENABLE)
    {
        RCC->AHB1ENR |= (1UL << portCode);
    }
    else
    {
        RCC->AHB1ENR &= ~(1UL << portCode);
    }
}

void GPIO_GetConfigByMode(uint8_t testMode, GPIO_ConfigMode_t *pConfig)
{
    if (pConfig == NULL)
    {
        return;
    }

    pConfig->GPIO_OutputType = GPIO_OP_TYPE_PP;
    pConfig->GPIO_PullConfig = GPIO_NO_PUPD;

    switch (testMode)
    {
        case TEST2_OPENDRAIN:
            pConfig->GPIO_OutputType = GPIO_OP_TYPE_OD;
            break;

        case TEST3_OPENDRAIN_WITHPU:
            pConfig->GPIO_OutputType = GPIO_OP_TYPE_OD;
            pConfig->GPIO_PullConfig = GPIO_PIN_PU;
            break;

        case TEST4_BUTTON_INPUT:
        case TEST5_BUTTON_ISR:
            pConfig->GPIO_PullConfig = GPIO_PIN_PD;
            break;

        default:
            break;
    }
}

void GPIO_Init(GPIO_Handle_t *pGPIOHandle)
{
    if (pGPIOHandle == NULL || pGPIOHandle->pGPIOx == NULL)
    {
        return;
    }

    GPIO_RegDef_t *port = pGPIOHandle->pGPIOx;
    GPIO_PinConfig_t *cfg = &pGPIOHandle->GPIO_PinConfig;
    uint32_t pin = cfg->GPIO_PinNumber;

    if (pin > 15U || GPIO_BASEADDR_TO_CODE(port) > 8U)
    {
        return;
    }

    GPIO_PeriClockControl(port, ENABLE);

    uint32_t pin2 = 2UL * pin;
    uint32_t pinMask = 1UL << pin;

    /* Configure GPIO mode, or route an interrupt-mode pin to EXTI. */
    if (cfg->GPIO_PinMode <= GPIO_MODE_ANALOG)
    {
        port->MODER = (port->MODER & ~(3UL << pin2))
                    | ((cfg->GPIO_PinMode & 3UL) << pin2);
    }
    else
    {
        if (cfg->GPIO_PinMode < GPIO_MODE_IT_FT ||
            cfg->GPIO_PinMode > GPIO_MODE_IT_RFT)
        {
            return;
        }

        uint8_t portCode = GPIO_BASEADDR_TO_CODE(port);
        uint32_t exticrIndex = pin / 4U;
        uint32_t exticrShift = (pin % 4U) * 4U;

        SYSCFG_PCLK_EN();
        port->MODER &= ~(3UL << pin2);

        SYSCFG->EXTICR[exticrIndex] =
            (SYSCFG->EXTICR[exticrIndex] & ~(0xFUL << exticrShift))
            | ((uint32_t)portCode << exticrShift);

        if (cfg->GPIO_PinMode == GPIO_MODE_IT_FT)
        {
            EXTI->FTSR |= pinMask;
            EXTI->RTSR &= ~pinMask;
        }
        else if (cfg->GPIO_PinMode == GPIO_MODE_IT_RT)
        {
            EXTI->RTSR |= pinMask;
            EXTI->FTSR &= ~pinMask;
        }
        else
        {
            EXTI->RTSR |= pinMask;
            EXTI->FTSR |= pinMask;
        }

        EXTI->PR = pinMask;       /* Clear pending bit: write 1 to clear. */
        EXTI->IMR |= pinMask;

        uint8_t irq = GPIO_EXTI_IRQ((uint8_t)pin);
        GPIO_IRQPriorityConfig(irq, 15U);
        GPIO_IRQInterruptConfig(irq, ENABLE);
    }

    /* Output type. */
    port->OTYPER = (port->OTYPER & ~pinMask)
                 | ((cfg->GPIO_PinOPType & 1UL) << pin);

    /* Speed. */
    port->OSPEEDR = (port->OSPEEDR & ~(3UL << pin2))
                  | ((cfg->GPIO_PinSpeed & 3UL) << pin2);

    /* Pull-up/pull-down. */
    port->PUPDR = (port->PUPDR & ~(3UL << pin2))
                | ((cfg->GPIO_PinPuPdControl & 3UL) << pin2);

    /* Alternate function selection. */
    if (cfg->GPIO_PinMode == GPIO_MODE_ALTFN)
    {
        uint32_t afrIndex = pin / 8U;
        uint32_t afrShift = (pin % 8U) * 4U;

        port->AFR[afrIndex] = (port->AFR[afrIndex] & ~(0xFUL << afrShift))
                            | ((cfg->GPIO_PinAltFunMode & 0xFUL) << afrShift);
    }
}

void GPIO_DeInit(GPIO_RegDef_t *pGPIOx)
{
    uint8_t portCode = GPIO_BASEADDR_TO_CODE(pGPIOx);

    if (portCode <= 8U)
    {
        RCC->AHB1RSTR |= (1UL << portCode);
        RCC->AHB1RSTR &= ~(1UL << portCode);
    }
}

uint8_t GPIO_ReadFromInputPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber)
{
    if (pGPIOx == NULL || PinNumber > 15U)
    {
        return 0U;
    }

    return (uint8_t)((pGPIOx->IDR >> PinNumber) & 1UL);
}

uint16_t GPIO_ReadFromInputPort(GPIO_RegDef_t *pGPIOx)
{
    return (pGPIOx == NULL) ? 0U : (uint16_t)pGPIOx->IDR;
}

void GPIO_WriteToOutputPin(GPIO_RegDef_t *pGPIOx,
                           uint8_t PinNumber,
                           uint8_t Value)
{
    if (pGPIOx == NULL || PinNumber > 15U)
    {
        return;
    }

    /* BSRR provides atomic set/reset writes. */
    pGPIOx->BSRR = (Value == GPIO_PIN_SET)
                 ? (1UL << PinNumber)
                 : (1UL << (PinNumber + 16U));
}

void GPIO_WriteToOutputPort(GPIO_RegDef_t *pGPIOx, uint16_t Value)
{
    if (pGPIOx != NULL)
    {
        pGPIOx->ODR = Value;
    }
}

void GPIO_ToggleOutputPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber)
{
    if (pGPIOx != NULL && PinNumber <= 15U)
    {
        pGPIOx->ODR ^= (1UL << PinNumber);
    }
}

void GPIO_IRQInterruptConfig(uint8_t IRQNumber, uint8_t EnorDi)
{
    if (IRQNumber >= 96U)
    {
        return;
    }

    uint32_t registerIndex = IRQNumber / 32U;
    uint32_t bit = 1UL << (IRQNumber % 32U);

    if (EnorDi == ENABLE)
    {
        NVIC_ISER[registerIndex] = bit;
    }
    else
    {
        NVIC_ICER[registerIndex] = bit;
    }
}

void GPIO_IRQPriorityConfig(uint8_t IRQNumber, uint32_t IRQPriority)
{
    if (IRQNumber >= 96U)
    {
        return;
    }

    uint32_t priorityShift = 8U - NO_PR_BITS_IMPLEMENTED;
    NVIC_IPR[IRQNumber] = (uint8_t)((IRQPriority & 0x0FUL) << priorityShift);
}

/*
 * Minimal non-RTOS test setup.
 * Call this from main after system initialization. It does not start a scheduler.
 */
int GPIO_TEST(uint8_t testMode)
{
    GPIO_ConfigMode_t config;
    GPIO_GetConfigByMode(testMode, &config);

    if (testMode == TEST4_BUTTON_INPUT ||
        testMode == TEST5_BUTTON_ISR)
    {
        GPIO_Handle_t button = {0};
        button.pGPIOx = GPIOC;
        button.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_13;
        button.GPIO_PinConfig.GPIO_PinMode =
            (testMode == TEST5_BUTTON_ISR) ? GPIO_MODE_IT_RT : GPIO_MODE_INPUT;
        button.GPIO_PinConfig.GPIO_PinPuPdControl = config.GPIO_PullConfig;
        GPIO_Init(&button);

        GPIO_Handle_t led = {0};
        led.pGPIOx = GPIOB;
        led.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_0;
        led.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_OUTPUT;
        led.GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_PP;
        GPIO_Init(&led);

        return 0;
    }

    if (testMode < TEST1_PUSHPULL || testMode > TEST3_OPENDRAIN_WITHPU)
    {
        return -1;
    }

    const uint8_t ports[] = {1U, 4U, 1U};
    const uint8_t pins[] = {0U, 1U, 14U};

    for (uint32_t i = 0U; i < 3U; ++i)
    {
        GPIO_Handle_t led = {0};
        led.pGPIOx = (ports[i] == 1U) ? GPIOB : GPIOE;
        led.GPIO_PinConfig.GPIO_PinNumber = pins[i];
        led.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_OUTPUT;
        led.GPIO_PinConfig.GPIO_PinOPType = config.GPIO_OutputType;
        led.GPIO_PinConfig.GPIO_PinPuPdControl = config.GPIO_PullConfig;
        GPIO_Init(&led);
    }

    return 0;
}

/* Example handler for PC13 / EXTI15_10. */
void EXTI15_10_IRQHandler(void)
{
    const uint32_t buttonMask = 1UL << GPIO_PIN_13;

    if ((EXTI->PR & buttonMask) != 0U)
    {
        EXTI->PR = buttonMask;

        /* Active-low: pressed reads RESET. */
        if (GPIO_ReadFromInputPin(GPIOC, GPIO_PIN_13) == GPIO_PIN_RESET)
        {
            GPIO_WriteToOutputPin(GPIOA, GPIO_PIN_5, GPIO_PIN_SET);
        }
        else
        {
            GPIO_WriteToOutputPin(GPIOA, GPIO_PIN_5, GPIO_PIN_RESET);
        }
    }
}

