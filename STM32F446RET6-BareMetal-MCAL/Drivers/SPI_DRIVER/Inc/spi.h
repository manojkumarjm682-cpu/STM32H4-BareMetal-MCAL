// filepath: /Users/manoj/Desktop/STM32/STM32_H4/STM32H4-BareMetal-MCAL/STM32F446RET6-BareMetal-MCAL/Drivers/SPI_DRIVER/Inc/spi.h
#ifndef SPI_H
#define SPI_H

#include "spi_types.h"

#define SPI_CR1_CPHA       (1UL << 0U)
#define SPI_CR1_CPOL       (1UL << 1U)
#define SPI_CR1_MSTR       (1UL << 2U)
#define SPI_CR1_BR_MASK    (7UL << 3U)
#define SPI_CR1_SPE        (1UL << 6U)
#define SPI_CR1_LSBFIRST   (1UL << 7U)
#define SPI_CR1_SSI        (1UL << 8U)
#define SPI_CR1_SSM        (1UL << 9U)
#define SPI_CR1_DFF        (1UL << 11U)

#define SPI_SR_RXNE        (1UL << 0U)
#define SPI_SR_TXE         (1UL << 1U)
#define SPI_SR_OVR         (1UL << 6U)
#define SPI_SR_BSY         (1UL << 7U)

typedef struct
{
    uint32_t CR1;
    uint32_t CR2;
    uint32_t SR;
    uint32_t DR;
} SPI_RegisterSnapshotType;

void SPI_init(void);
void SPI_dinit(void);

SPI_StatusType SPI_Transmit(uint32_t Channel, uint8_t Data);
SPI_StatusType SPI_Receive(uint32_t Channel, uint8_t *Data);

SPI_ReturnType SPI_TransmitReceive(uint32_t Channel,
                                   uint8_t TxData,
                                   uint8_t *RxData);

SPI_StatusType SPI_GetRegisterSnapshot(
    uint32_t Channel,
    SPI_RegisterSnapshotType *Snapshot);

void SPI_CS_High(void);
void SPI_CS_Low(void);

#endif