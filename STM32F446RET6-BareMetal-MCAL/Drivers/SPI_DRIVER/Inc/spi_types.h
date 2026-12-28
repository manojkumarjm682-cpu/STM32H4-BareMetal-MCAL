// filepath: /Users/manoj/Desktop/STM32/STM32_H4/STM32H4-BareMetal-MCAL/STM32F446RET6-BareMetal-MCAL/Drivers/SPI_DRIVER/Inc/spi_types.h
#ifndef SPI_TYPES_H
#define SPI_TYPES_H

#include <stdint.h>

#define E_OK       0
#define E_NOT_OK   1
#define SPI_CS_PIN 6U
#define SPI_TIMEOUT (1000000UL)

typedef enum
{
    SPI_CHANNEL_1 = 0,
    SPI_CHANNEL_2,
    SPI_CHANNEL_3,
    SPI_CHANNEL_4
} SPI_ChannelType;

typedef enum
{
    SPI_MODE_MASTER = 0,
    SPI_MODE_SLAVE
} SPI_ModeType;

/* BR[2:0] encodings: fPCLK / 2 through fPCLK / 256 */
typedef enum
{
    SPI_BAUDRATE_DIV2 = 0,
    SPI_BAUDRATE_DIV4,
    SPI_BAUDRATE_DIV8,
    SPI_BAUDRATE_DIV16,
    SPI_BAUDRATE_DIV32,
    SPI_BAUDRATE_DIV64,
    SPI_BAUDRATE_DIV128,
    SPI_BAUDRATE_DIV256
} SPI_BaudRateType;

typedef enum
{
    SPI_CLOCK_POLARITY_LOW = 0,
    SPI_CLOCK_POLARITY_HIGH
} SPI_ClockPolarityType;

typedef enum
{
    SPI_CLOCK_PHASE_1EDGE = 0,
    SPI_CLOCK_PHASE_2EDGE
} SPI_ClockPhaseType;

typedef enum
{
    SPI_DATA_SIZE_8BIT = 8,
    SPI_DATA_SIZE_16BIT = 16
} SPI_DataSizeType;

typedef enum
{
    SPI_FIRSTBIT_MSB = 0,
    SPI_FIRSTBIT_LSB
} SPI_FirstBitType;

typedef enum
{
    SPI_STATUS_OK = E_OK,
    SPI_STATUS_ERROR = E_NOT_OK,
    SPI_STATUS_TIMEOUT = 2
} SPI_StatusType;

typedef enum
{
    SPI_RESULT_OK = 0,
    SPI_RESULT_ERROR,
    SPI_RESULT_TIMEOUT
} SPI_ReturnType;

#endif