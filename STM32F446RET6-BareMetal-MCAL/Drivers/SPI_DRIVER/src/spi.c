// filepath: /Users/manoj/Desktop/STM32/STM32_H4/STM32H4-BareMetal-MCAL/STM32F446RET6-BareMetal-MCAL/Drivers/SPI_DRIVER/src/spi.c
#include <stddef.h>
#include <stdint.h>

#include "stm32f4xx_gpio.h"
#include "stm32f4xx_rcc.h"
#include "spi_types.h"
#include "spi_reg.h"
#include "spi_cfg.h"
#include "spi.h"

static SPI_Reg_Def_t *SPI_GetPeripheral(SPI_ChannelType Channel)
{
    switch (Channel)
    {
        case SPI_CHANNEL_1: return SPI1;
        case SPI_CHANNEL_2: return SPI2;
        case SPI_CHANNEL_3: return SPI3;
        case SPI_CHANNEL_4: return SPI4;
        default:            return NULL;
    }
}

static void SPI_EnableClock(SPI_ChannelType Channel)
{
    switch (Channel)
    {
        case SPI_CHANNEL_1: SPI1_PCLK_EN(); break;
        case SPI_CHANNEL_2: SPI2_PCLK_EN(); break;
        case SPI_CHANNEL_3: SPI3_PCLK_EN(); break;
        case SPI_CHANNEL_4: SPI4_PCLK_EN(); break;
        default: break;
    }
}

static void SPI_DisableClock(SPI_ChannelType Channel)
{
    switch (Channel)
    {
        case SPI_CHANNEL_1: SPI1_PCLK_DI(); break;
        case SPI_CHANNEL_2: SPI2_PCLK_DI(); break;
        case SPI_CHANNEL_3: SPI3_PCLK_DI(); break;
        case SPI_CHANNEL_4: SPI4_PCLK_DI(); break;
        default: break;
    }
}

static void SPI_ConfigurePin(GPIO_RegDef_t *Port,
                             uint8_t Pin,
                             uint8_t AlternateFunction)
{
    GPIO_Handle_t Handle = {0};

    Handle.pGPIOx = Port;
    Handle.GPIO_PinConfig.GPIO_PinNumber = Pin;
    Handle.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_ALTFN;
    Handle.GPIO_PinConfig.GPIO_PinAltFunMode = AlternateFunction;
    Handle.GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_PP;
    Handle.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;
    Handle.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_VERYHIGH;

    GPIO_Init(&Handle);
}

static void SPI_GPIO_Init(SPI_ChannelType Channel)
{
    switch (Channel)
    {
        case SPI_CHANNEL_1:
            SPI_ConfigurePin(GPIOA, GPIO_PIN_5, GPIO_AF5); /* SCK  */
            SPI_ConfigurePin(GPIOA, GPIO_PIN_6, GPIO_AF5); /* MISO */
            SPI_ConfigurePin(GPIOA, GPIO_PIN_7, GPIO_AF5); /* MOSI */
            break;

        case SPI_CHANNEL_2:
            SPI_ConfigurePin(GPIOB, GPIO_PIN_13, GPIO_AF5);
            SPI_ConfigurePin(GPIOB, GPIO_PIN_14, GPIO_AF5);
            SPI_ConfigurePin(GPIOB, GPIO_PIN_15, GPIO_AF5);
            break;

        case SPI_CHANNEL_3:
            SPI_ConfigurePin(GPIOB, GPIO_PIN_3, GPIO_AF6);
            SPI_ConfigurePin(GPIOB, GPIO_PIN_4, GPIO_AF6);
            SPI_ConfigurePin(GPIOB, GPIO_PIN_5, GPIO_AF6);
            break;

        case SPI_CHANNEL_4:
            SPI_ConfigurePin(GPIOE, GPIO_PIN_2, GPIO_AF5);
            SPI_ConfigurePin(GPIOE, GPIO_PIN_5, GPIO_AF5);
            SPI_ConfigurePin(GPIOE, GPIO_PIN_6, GPIO_AF5);
            break;

        default:
            break;
    }
}

static void SPI_ConfigureChipSelect(void)
{
    GPIO_Handle_t Handle = {0};

    Handle.pGPIOx = GPIOB;
    Handle.GPIO_PinConfig.GPIO_PinNumber = SPI_CS_PIN;
    Handle.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_OUTPUT;
    Handle.GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_PP;
    Handle.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;
    Handle.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_MEDIUM;

    GPIO_Init(&Handle);
    GPIO_WriteToOutputPin(GPIOB, SPI_CS_PIN, GPIO_PIN_SET);
}

static uint8_t SPI_WaitForFlag(SPI_Reg_Def_t *SPIx,
                               uint32_t Flag,
                               uint8_t Set)
{
    uint32_t Timeout = 0U;

    while (((SPIx->SPI_SR & Flag) != 0U) != (Set != 0U))
    {
        if (++Timeout >= SPI_TIMEOUT)
        {
            return 0U;
        }
    }

    return 1U;
}

void SPI_init(void)
{
    for (uint32_t Index = 0U; Index < SPI_NumberOfChannels; Index++)
    {
        const SPI_ConfigType *Config = &SPI_Config[Index];
        SPI_Reg_Def_t *SPIx = SPI_GetPeripheral(Config->Channel);
        uint32_t CR1 = 0U;

        if (SPIx == NULL)
        {
            continue;
        }

        SPI_EnableClock(Config->Channel);
        SPI_GPIO_Init(Config->Channel);

        SPIx->SPI_CR1 = 0U;
        SPIx->SPI_CR2 = 0U;

        if (Config->Mode == SPI_MODE_MASTER)
        {
            CR1 |= SPI_CR1_MSTR | SPI_CR1_SSM | SPI_CR1_SSI;
        }

        CR1 |= ((uint32_t)Config->BaudRate << 3U) & SPI_CR1_BR_MASK;

        if (Config->ClockPolarity == SPI_CLOCK_POLARITY_HIGH)
        {
            CR1 |= SPI_CR1_CPOL;
        }

        if (Config->ClockPhase == SPI_CLOCK_PHASE_2EDGE)
        {
            CR1 |= SPI_CR1_CPHA;
        }

        if (Config->FirstBit == SPI_FIRSTBIT_LSB)
        {
            CR1 |= SPI_CR1_LSBFIRST;
        }

        if (Config->DataSize == SPI_DATA_SIZE_16BIT)
        {
            CR1 |= SPI_CR1_DFF;
        }

        SPIx->SPI_CR1 = CR1;
        SPIx->SPI_CR1 |= SPI_CR1_SPE;
    }

    SPI_ConfigureChipSelect();
}

void SPI_dinit(void)
{
    for (uint32_t Index = 0U; Index < SPI_NumberOfChannels; Index++)
    {
        SPI_Reg_Def_t *SPIx = SPI_GetPeripheral(SPI_Config[Index].Channel);

        if (SPIx != NULL)
        {
            SPIx->SPI_CR1 &= ~SPI_CR1_SPE;
            SPI_DisableClock(SPI_Config[Index].Channel);
        }
    }
}

SPI_ReturnType SPI_TransmitReceive(uint32_t Channel,
                                   uint8_t TxData,
                                   uint8_t *RxData)
{
    SPI_Reg_Def_t *SPIx = SPI_GetPeripheral((SPI_ChannelType)Channel);

    if ((SPIx == NULL) || (RxData == NULL))
    {
        return SPI_RESULT_ERROR;
    }

    if (!SPI_WaitForFlag(SPIx, SPI_SR_TXE, 1U))
    {
        return SPI_RESULT_TIMEOUT;
    }

    *((volatile uint8_t *)&SPIx->SPI_DR) = TxData;

    if (!SPI_WaitForFlag(SPIx, SPI_SR_RXNE, 1U))
    {
        return SPI_RESULT_TIMEOUT;
    }

    *RxData = *((volatile uint8_t *)&SPIx->SPI_DR);

    if (!SPI_WaitForFlag(SPIx, SPI_SR_BSY, 0U))
    {
        return SPI_RESULT_TIMEOUT;
    }

    return SPI_RESULT_OK;
}

SPI_StatusType SPI_Transmit(uint32_t Channel, uint8_t Data)
{
    uint8_t Discarded;

    switch (SPI_TransmitReceive(Channel, Data, &Discarded))
    {
        case SPI_RESULT_OK:      return SPI_STATUS_OK;
        case SPI_RESULT_TIMEOUT: return SPI_STATUS_TIMEOUT;
        default:                 return SPI_STATUS_ERROR;
    }
}

SPI_StatusType SPI_Receive(uint32_t Channel, uint8_t *Data)
{
    SPI_Reg_Def_t *SPIRx = SPI_GetPeripheral((SPI_ChannelType)Channel);

    /* STEP 1: Validate the peripheral and receive buffer. */
    if ((SPIRx == NULL) || (Data == NULL))
    {
        return SPI_STATUS_ERROR;
    }

    /* STEP 2: Wait for the H7 master to clock a byte into the F4. */
    if (!SPI_WaitForFlag(SPIRx, SPI_SR_RXNE, 1U))
    {
        return SPI_STATUS_TIMEOUT;
    }

    /* STEP 3: Read DR; this clears RXNE for the received byte. */
    *Data = *((volatile uint8_t *)&SPIRx->SPI_DR);

    return SPI_STATUS_OK;
}

SPI_StatusType SPI_GetRegisterSnapshot(
    uint32_t Channel,
    SPI_RegisterSnapshotType *Snapshot)
{
    SPI_Reg_Def_t *SPIx = SPI_GetPeripheral((SPI_ChannelType)Channel);

    if ((SPIx == NULL) || (Snapshot == NULL))
    {
        return SPI_STATUS_ERROR;
    }

    Snapshot->CR1 = SPIx->SPI_CR1;
    Snapshot->CR2 = SPIx->SPI_CR2;
    Snapshot->SR  = SPIx->SPI_SR;
    Snapshot->DR  = SPIx->SPI_DR;

    return SPI_STATUS_OK;
}

void SPI_CS_High(void)
{
    GPIO_WriteToOutputPin(GPIOB, SPI_CS_PIN, GPIO_PIN_SET);
}

void SPI_CS_Low(void)
{
    GPIO_WriteToOutputPin(GPIOB, SPI_CS_PIN, GPIO_PIN_RESET);
}