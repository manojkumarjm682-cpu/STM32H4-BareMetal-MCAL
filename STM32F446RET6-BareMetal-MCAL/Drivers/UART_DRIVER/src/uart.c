#include "uart.h"
#include "uart_reg.h"
#include "uart_private.h"

#include <stdint.h>

#define GPIOA_BASE_ADDRESS 0x40020000UL
#define GPIOB_BASE_ADDRESS 0x40020400UL
#define GPIOC_BASE_ADDRESS 0x40020800UL
#define GPIOD_BASE_ADDRESS 0x40020C00UL

typedef struct
{
    volatile uint32_t MODER;
    volatile uint32_t OTYPER;
    volatile uint32_t OSPEEDR;
    volatile uint32_t PUPDR;
    volatile uint32_t IDR;
    volatile uint32_t ODR;
    volatile uint32_t BSRR;
    volatile uint32_t LCKR;
    volatile uint32_t AFR[2];
} GPIO_RegDef_t;

typedef struct
{
    GPIO_RegDef_t *Port;
    uint8_t Pin;
    uint8_t AlternateFunction;
} UART_PinType;

static USART_RegDef_t *USART_GetPeripheral(USART_ChannelType Channel);
static uint32_t USART_GetPeripheralClock(USART_ChannelType Channel);
static void USART_EnablePeripheralClock(USART_ChannelType Channel);
static void USART_ConfigureGPIO(USART_ChannelType Channel);
static void GPIO_ConfigureAlternateFunction(GPIO_RegDef_t *GPIOx,
                                            uint8_t Pin,
                                            uint8_t AF);

static USART_RegDef_t *USART_GetPeripheral(USART_ChannelType Channel)
{
    switch (Channel)
    {
        case USART_CHANNEL_1: return USART1;
        case USART_CHANNEL_2: return USART2;
        case USART_CHANNEL_3: return USART3;
        case UART_CHANNEL_4:  return UART4;
        case UART_CHANNEL_5:  return UART5;
        case USART_CHANNEL_6: return USART6;
        default:              return NULL;
    }
}

static uint32_t USART_GetPeripheralClock(USART_ChannelType Channel)
{
    if ((Channel == USART_CHANNEL_1) ||
        (Channel == USART_CHANNEL_6))
    {
        return USART_PCLK2_HZ;
    }

    return USART_PCLK1_HZ;
}

static void USART_EnablePeripheralClock(USART_ChannelType Channel)
{
    switch (Channel)
    {
        case USART_CHANNEL_1: RCC_APB2ENR |= (1UL << 4U); break;
        case USART_CHANNEL_6: RCC_APB2ENR |= (1UL << 5U); break;
        case USART_CHANNEL_2: RCC_APB1ENR |= (1UL << 17U); break;
        case USART_CHANNEL_3: RCC_APB1ENR |= (1UL << 18U); break;
        case UART_CHANNEL_4:  RCC_APB1ENR |= (1UL << 19U); break;
        case UART_CHANNEL_5:  RCC_APB1ENR |= (1UL << 20U); break;
        default: break;
    }
}

static void GPIO_ConfigureAlternateFunction(GPIO_RegDef_t *GPIOx,
                                            uint8_t Pin,
                                            uint8_t AF)
{
    uint32_t Shift = (uint32_t)Pin * 2U;
    uint32_t AFRIndex = (uint32_t)Pin / 8U;
    uint32_t AFRShift = ((uint32_t)Pin % 8U) * 4U;

    GPIOx->MODER = (GPIOx->MODER & ~(3UL << Shift)) |
                   (2UL << Shift);
    GPIOx->OTYPER &= ~(1UL << Pin);
    GPIOx->OSPEEDR = (GPIOx->OSPEEDR & ~(3UL << Shift)) |
                     (2UL << Shift);
    GPIOx->PUPDR &= ~(3UL << Shift);
    GPIOx->AFR[AFRIndex] =
        (GPIOx->AFR[AFRIndex] & ~(15UL << AFRShift)) |
        ((uint32_t)AF << AFRShift);
}

static void USART_ConfigureGPIO(USART_ChannelType Channel)
{
    UART_PinType TX;
    UART_PinType RX;

    switch (Channel)
    {
        case USART_CHANNEL_1:
            RCC_AHB1ENR |= (1UL << 0U);
            TX = (UART_PinType){(GPIO_RegDef_t *)GPIOA_BASE_ADDRESS, 9U, 7U};
            RX = (UART_PinType){(GPIO_RegDef_t *)GPIOA_BASE_ADDRESS, 10U, 7U};
            break;

        case USART_CHANNEL_2:
            RCC_AHB1ENR |= (1UL << 0U);
            TX = (UART_PinType){(GPIO_RegDef_t *)GPIOA_BASE_ADDRESS, 2U, 7U};
            RX = (UART_PinType){(GPIO_RegDef_t *)GPIOA_BASE_ADDRESS, 3U, 7U};
            break;

        case USART_CHANNEL_3:
            RCC_AHB1ENR |= (1UL << 3U);
            TX = (UART_PinType){(GPIO_RegDef_t *)GPIOD_BASE_ADDRESS, 8U, 7U};
            RX = (UART_PinType){(GPIO_RegDef_t *)GPIOD_BASE_ADDRESS, 9U, 7U};
            break;

        case UART_CHANNEL_4:
            RCC_AHB1ENR |= (1UL << 2U);
            TX = (UART_PinType){(GPIO_RegDef_t *)GPIOC_BASE_ADDRESS, 10U, 8U};
            RX = (UART_PinType){(GPIO_RegDef_t *)GPIOC_BASE_ADDRESS, 11U, 8U};
            break;

        case UART_CHANNEL_5:
            RCC_AHB1ENR |= (1UL << 2U) | (1UL << 3U);
            TX = (UART_PinType){(GPIO_RegDef_t *)GPIOC_BASE_ADDRESS, 12U, 8U};
            RX = (UART_PinType){(GPIO_RegDef_t *)GPIOD_BASE_ADDRESS, 2U, 8U};
            break;

        case USART_CHANNEL_6:
            RCC_AHB1ENR |= (1UL << 2U);
            TX = (UART_PinType){(GPIO_RegDef_t *)GPIOC_BASE_ADDRESS, 6U, 8U};
            RX = (UART_PinType){(GPIO_RegDef_t *)GPIOC_BASE_ADDRESS, 7U, 8U};
            break;

        default:
            return;
    }

    GPIO_ConfigureAlternateFunction(TX.Port, TX.Pin, TX.AlternateFunction);
    GPIO_ConfigureAlternateFunction(RX.Port, RX.Pin, RX.AlternateFunction);
}

void USART_Init(void)
{
    for (uint32_t i = 0U; i < USART_NumberOfChannels; i++)
    {
        USART_ChannelType Channel = USART_Config[i].Channel;
        USART_RegDef_t *USARTx = USART_GetPeripheral(Channel);
        uint32_t BaudRate = (uint32_t)USART_Config[i].BaudRate;
        uint32_t ClockHz = USART_GetPeripheralClock(Channel);
        uint32_t Divisor;

        if ((USARTx == NULL) || (BaudRate == 0U) || (ClockHz == 0U))
        {
            continue;
        }

        USART_EnablePeripheralClock(Channel);
        USART_ConfigureGPIO(Channel);

        USARTx->CR1 &= ~USART_CR1_UE;

        if (USART_Config[i].Oversampling == USART_OVERSAMPLING_8)
        {
            Divisor = (ClockHz + (BaudRate * 4U)) / (BaudRate * 8U);
            USARTx->BRR = ((Divisor & ~7UL) << 1U) | (Divisor & 7UL);
            USARTx->CR1 |= USART_CR1_OVER8;
        }
        else
        {
            USARTx->BRR = (ClockHz + (BaudRate / 2U)) / BaudRate;
            USARTx->CR1 &= ~USART_CR1_OVER8;
        }

        USARTx->CR1 &= ~(USART_CR1_M | USART_CR1_PCE |
                         USART_CR1_PS | USART_CR1_TE |
                         USART_CR1_RE);

        if (USART_Config[i].WordLength == USART_WORD_LENGTH_9)
        {
            USARTx->CR1 |= USART_CR1_M;
        }

        if (USART_Config[i].Parity == USART_PARITY_EVEN)
        {
            USARTx->CR1 |= USART_CR1_PCE;
        }
        else if (USART_Config[i].Parity == USART_PARITY_ODD)
        {
            USARTx->CR1 |= USART_CR1_PCE | USART_CR1_PS;
        }

        if ((USART_Config[i].Mode == USART_MODE_TX) ||
            (USART_Config[i].Mode == USART_MODE_TX_RX))
        {
            USARTx->CR1 |= USART_CR1_TE;
        }

        if ((USART_Config[i].Mode == USART_MODE_RX) ||
            (USART_Config[i].Mode == USART_MODE_TX_RX))
        {
            USARTx->CR1 |= USART_CR1_RE;
        }

        USARTx->CR2 =
            (USARTx->CR2 & ~(3UL << USART_CR2_STOP_Pos)) |
            ((uint32_t)USART_Config[i].StopBits << USART_CR2_STOP_Pos);

        USARTx->CR1 |= USART_CR1_UE;
    }
}

void USART_DeInit(USART_ChannelType Channel)
{
    USART_RegDef_t *USARTx = USART_GetPeripheral(Channel);

    if (USARTx != NULL)
    {
        USARTx->CR1 &= ~USART_CR1_UE;
    }
}

void USART_SendByte(USART_ChannelType Channel, uint8_t Data)
{
    USART_RegDef_t *USARTx = USART_GetPeripheral(Channel);

    if (USARTx == NULL)
    {
        return;
    }

    while ((USARTx->SR & USART_SR_TXE) == 0U) { }
    USARTx->DR = Data;
}

void USART_SendBuffer(USART_ChannelType Channel,
                      const uint8_t *Buffer,
                      uint32_t Length)
{
    if (Buffer == NULL)
    {
        return;
    }

    for (uint32_t i = 0U; i < Length; i++)
    {
        USART_SendByte(Channel, Buffer[i]);
    }
}

void USART_SendString(USART_ChannelType Channel, const char *String)
{
    if (String == NULL)
    {
        return;
    }

    while (*String != '\0')
    {
        USART_SendByte(Channel, (uint8_t)*String++);
    }
}

void USART_SendNumber(USART_ChannelType Channel, uint32_t Number)
{
    char Buffer[10];
    uint32_t Index = 0U;

    do
    {
        Buffer[Index++] = (char)('0' + (Number % 10U));
        Number /= 10U;
    } while (Number != 0U);

    while (Index > 0U)
    {
        USART_SendByte(Channel, (uint8_t)Buffer[--Index]);
    }
}

uint8_t USART_ReceiveByte(USART_ChannelType Channel)
{
    USART_RegDef_t *USARTx = USART_GetPeripheral(Channel);

    if (USARTx == NULL)
    {
        return 0U;
    }

    while ((USARTx->SR & USART_SR_RXNE) == 0U) { }
    return (uint8_t)(USARTx->DR & 0xFFU);
}

bool USART_ReceiveByteNonBlocking(USART_ChannelType Channel, uint8_t *Data)
{
    USART_RegDef_t *USARTx = USART_GetPeripheral(Channel);

    if ((USARTx == NULL) || (Data == NULL) ||
        ((USARTx->SR & USART_SR_RXNE) == 0U))
    {
        return false;
    }

    *Data = (uint8_t)(USARTx->DR & 0xFFU);
    return true;
}
