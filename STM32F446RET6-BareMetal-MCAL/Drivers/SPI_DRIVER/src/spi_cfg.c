// filepath: /Users/manoj/Desktop/STM32/STM32_H4/STM32H4-BareMetal-MCAL/STM32F446RET6-BareMetal-MCAL/Drivers/SPI_DRIVER/src/spi_cfg.c
#include"spi_cfg.h"

const SPI_ConfigType SPI_Config[] =
{
    {
        .Channel       = SPI_CHANNEL_1,
        .Mode          = SPI_MODE_SLAVE,
        .BaudRate      = SPI_BAUDRATE_DIV64,
        .ClockPolarity = SPI_CLOCK_POLARITY_LOW,
        .ClockPhase    = SPI_CLOCK_PHASE_1EDGE,
        .DataSize      = SPI_DATA_SIZE_8BIT,
        .FirstBit      = SPI_FIRSTBIT_MSB
    }
};

const uint8_t SPI_NumberOfChannels =
    (uint8_t)(sizeof(SPI_Config) / sizeof(SPI_Config[0]));