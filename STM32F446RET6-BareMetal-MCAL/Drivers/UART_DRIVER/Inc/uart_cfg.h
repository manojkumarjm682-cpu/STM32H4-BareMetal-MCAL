#ifndef USART_CFG_H_
#define USART_CFG_H_

#include <stdint.h>
#include "uart_types.h"

/* Change these to the actual peripheral clock frequencies in your project. */
#ifndef USART_PCLK1_HZ
#define USART_PCLK1_HZ 16000000UL
#endif

#ifndef USART_PCLK2_HZ
#define USART_PCLK2_HZ 16000000UL
#endif

typedef struct
{
    USART_ChannelType Channel;
    USART_BaudRateType BaudRate;
    USART_WordLengthType WordLength;
    USART_StopBitsType StopBits;
    USART_ParityType Parity;
    USART_ModeType Mode;
    USART_OversamplingType Oversampling;
} USART_ConfigType;

extern const USART_ConfigType USART_Config[];
extern const uint8_t USART_NumberOfChannels;

#endif
