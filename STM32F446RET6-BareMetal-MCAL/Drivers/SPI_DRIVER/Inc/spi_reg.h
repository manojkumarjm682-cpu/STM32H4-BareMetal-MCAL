// filepath: /Users/manoj/Desktop/STM32/STM32_H4/STM32H4-BareMetal-MCAL/STM32F446RET6-BareMetal-MCAL/Drivers/SPI_DRIVER/Inc/spi_reg.h
#ifndef SPI_REG_H
#define SPI_REG_H

#include <stdint.h>

#define SPI1_BASE_ADDRESS (0x40013000UL)
#define SPI2_BASE_ADDRESS (0x40003800UL)
#define SPI3_BASE_ADDRESS (0x40003C00UL)
#define SPI4_BASE_ADDRESS (0x40013400UL)

typedef struct
{
    volatile uint32_t SPI_CR1;       /* 0x00 */
    volatile uint32_t SPI_CR2;       /* 0x04 */
    volatile uint32_t SPI_SR;        /* 0x08 */
    volatile uint32_t SPI_DR;        /* 0x0C */
    volatile uint32_t SPI_CRCPR;     /* 0x10 */
    volatile uint32_t SPI_RXCRCR;    /* 0x14 */
    volatile uint32_t SPI_TXCRCR;    /* 0x18 */
    volatile uint32_t SPI_I2SCFGR;   /* 0x1C */
    volatile uint32_t SPI_I2SPR;     /* 0x20 */
} SPI_Reg_Def_t;

#define SPI1 ((SPI_Reg_Def_t *)SPI1_BASE_ADDRESS)
#define SPI2 ((SPI_Reg_Def_t *)SPI2_BASE_ADDRESS)
#define SPI3 ((SPI_Reg_Def_t *)SPI3_BASE_ADDRESS)
#define SPI4 ((SPI_Reg_Def_t *)SPI4_BASE_ADDRESS)

#endif