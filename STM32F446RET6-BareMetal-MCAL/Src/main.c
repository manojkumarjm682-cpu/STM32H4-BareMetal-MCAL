/**
 ******************************************************************************
 * @file    : main.c
 * @brief   : Control LED with PC13 button interrupt and send UART message
 * @target  : STM32F446RTE6
 ******************************************************************************
 */

#include "stm32f4xx_gpio.h"
#include "uart.h"
#include <stdint.h>
#include <stdio.h>

#define LED_PORT    GPIOA
#define LED_PIN     GPIO_PIN_5
#define BUTTON_PORT GPIOC
#define BUTTON_PIN  GPIO_PIN_13

#ifndef CORE_CLOCK_HZ
#define CORE_CLOCK_HZ 16000000UL /* Update if the system clock differs */
#endif

#define SYSTICK_CTRL (*(volatile uint32_t *)0xE000E010UL)
#define SYSTICK_LOAD (*(volatile uint32_t *)0xE000E014UL)
#define SYSTICK_VAL  (*(volatile uint32_t *)0xE000E018UL)
#define SYSTICK_COUNTFLAG (1UL << 16U)

static void Delay10ms(void)
{
    SYSTICK_VAL = 0U;
    while ((SYSTICK_CTRL & SYSTICK_COUNTFLAG) == 0U)
    {
        /* Wait for the SysTick counter to wrap */
    }
}

int main(void)
{
    GPIO_Handle_t led = {0};
    GPIO_Handle_t button = {0};

    led.pGPIOx = LED_PORT;
    led.GPIO_PinConfig.GPIO_PinNumber = LED_PIN;
    led.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_OUTPUT;
    led.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_LOW;
    led.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;
    led.GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_PP;
    GPIO_Init(&led);

    button.pGPIOx = BUTTON_PORT;
    button.GPIO_PinConfig.GPIO_PinNumber = BUTTON_PIN;
    button.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_IT_RFT;
    button.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_LOW;
    button.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_PIN_PU;
    GPIO_Init(&button);

    GPIO_WriteToOutputPin(LED_PORT, LED_PIN, GPIO_PIN_RESET);

    SYSTICK_CTRL = 0U;
    SYSTICK_LOAD = (CORE_CLOCK_HZ / 100U) - 1U;
    SYSTICK_VAL = 0U;
    SYSTICK_CTRL = (1UL << 2U) | 1UL; /* Core clock, timer enabled */

    USART_Init();

    uint32_t debugCount = 0U;

    while (1)
    {
        char txBuffer[40];

        (void)snprintf(txBuffer, sizeof(txBuffer),
                       "count = %lu\r\n", (unsigned long)debugCount);
        USART_SendString(USART_CHANNEL_2, txBuffer);

        debugCount++;
        Delay10ms();

        /* LED is controlled by the button interrupt. */
    }
}
