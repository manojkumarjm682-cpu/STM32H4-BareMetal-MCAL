/**
 ******************************************************************************
 * @file    : main.c
 * @brief   : Control LED with PC13 button interrupt
 * @target  : STM32F446RTE6
 ******************************************************************************
 */

#include "stm32f4xx_gpio.h"

#define LED_PORT    GPIOA
#define LED_PIN     GPIO_PIN_5
#define BUTTON_PORT GPIOC
#define BUTTON_PIN  GPIO_PIN_13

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

    while (1)
    {
        /* LED is controlled by the button interrupt. */
    }
}
