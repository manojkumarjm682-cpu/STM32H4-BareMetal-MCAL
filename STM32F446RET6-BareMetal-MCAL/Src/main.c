
/**
 ******************************************************************************
 * @file    : main.c
 * @brief   : LED blinking using GPIO registers
 * @target  : STM32F446RTE6
 ******************************************************************************
 */

#include <stdint.h>

/* RCC register definitions */
#define RCC_BASE       0x40023800UL
#define RCC_AHB1ENR    (*(volatile uint32_t *)(RCC_BASE + 0x30UL))

/* GPIOA register definitions */
#define GPIOA_BASE     0x40020000UL
#define GPIOA_MODER    (*(volatile uint32_t *)(GPIOA_BASE + 0x00UL))
#define GPIOA_OTYPER   (*(volatile uint32_t *)(GPIOA_BASE + 0x04UL))
#define GPIOA_OSPEEDR  (*(volatile uint32_t *)(GPIOA_BASE + 0x08UL))
#define GPIOA_PUPDR    (*(volatile uint32_t *)(GPIOA_BASE + 0x0CUL))
#define GPIOA_ODR      (*(volatile uint32_t *)(GPIOA_BASE + 0x14UL))
#define GPIOA_BSRR     (*(volatile uint32_t *)(GPIOA_BASE + 0x18UL))

/* LED configuration */
#define LED_PIN        5U
#define LED_PIN_MASK   (1UL << LED_PIN)

/* Simple software delay */
static void Delay(volatile uint32_t count)
{
    while (count > 0U)
    {
        count--;
    }
}

/* GPIO initialization */
static void GPIO_LED_Init(void)
{
    /* 1. Enable GPIOA peripheral clock */
    RCC_AHB1ENR |= (1UL << 0U);

    /* Read back to allow clock enable to take effect */
    (void)RCC_AHB1ENR;

    /* 2. Configure PA5 as General Purpose Output */
    GPIOA_MODER &= ~(3UL << (LED_PIN * 2U));
    GPIOA_MODER |=  (1UL << (LED_PIN * 2U));

    /* 3. Configure Push-Pull output */
    GPIOA_OTYPER &= ~LED_PIN_MASK;

    /* 4. Configure Low speed */
    GPIOA_OSPEEDR &= ~(3UL << (LED_PIN * 2U));

    /* 5. No pull-up, no pull-down */
    GPIOA_PUPDR &= ~(3UL << (LED_PIN * 2U));

    /* 6. Initially switch LED OFF */
    GPIOA_BSRR = (LED_PIN_MASK << 16U);
}

int main(void)
{
    /* Initialize LED GPIO */
    GPIO_LED_Init();

    /* Infinite loop */
    while (1)
    {
        /* LED ON */
        GPIOA_BSRR = LED_PIN_MASK;

        Delay(5000000U);

        /* LED OFF */
        GPIOA_BSRR = (LED_PIN_MASK << 16U);

        Delay(5000000U);
    }
}
