/******************************************************************************
* @file    usart_reg.h
* @brief   STM32H7 USART Register Definitions
* @author  Manoj Kumar
******************************************************************************/

#ifndef USART_REG_H_
#define USART_REG_H_

#include <stdint.h>

typedef struct
{
   volatile uint32_t SR;       /* 0x00 */
   volatile uint32_t DR;       /* 0x04 */
   volatile uint32_t BRR;      /* 0x08 */
   volatile uint32_t CR1;      /* 0x0C */
   volatile uint32_t CR2;      /* 0x10 */
   volatile uint32_t CR3;      /* 0x14 */
   volatile uint32_t GTPR;     /* 0x18 */
} USART_RegDef_t;

#define USART1_BASE_ADDRESS  0x40011000UL
#define USART2_BASE_ADDRESS  0x40004400UL
#define USART3_BASE_ADDRESS  0x40004800UL
#define UART4_BASE_ADDRESS   0x40004C00UL
#define UART5_BASE_ADDRESS   0x40005000UL
#define USART6_BASE_ADDRESS  0x40011400UL

#define USART1 ((USART_RegDef_t *)USART1_BASE_ADDRESS)
#define USART2 ((USART_RegDef_t *)USART2_BASE_ADDRESS)
#define USART3 ((USART_RegDef_t *)USART3_BASE_ADDRESS)
#define UART4  ((USART_RegDef_t *)UART4_BASE_ADDRESS)
#define UART5  ((USART_RegDef_t *)UART5_BASE_ADDRESS)
#define USART6 ((USART_RegDef_t *)USART6_BASE_ADDRESS)

#define USART_SR_RXNE (1UL << 5U)
#define USART_SR_TC   (1UL << 6U)
#define USART_SR_TXE  (1UL << 7U)

#define USART_CR1_SBK   (1UL << 0U)
#define USART_CR1_RE    (1UL << 2U)
#define USART_CR1_TE    (1UL << 3U)
#define USART_CR1_RXNEIE (1UL << 5U)
#define USART_CR1_TCIE  (1UL << 6U)
#define USART_CR1_TXEIE (1UL << 7U)
#define USART_CR1_PEIE  (1UL << 8U)
#define USART_CR1_PS    (1UL << 9U)
#define USART_CR1_PCE   (1UL << 10U)
#define USART_CR1_M     (1UL << 12U)
#define USART_CR1_OVER8 (1UL << 15U)
#define USART_CR1_UE    (1UL << 13U)

#define USART_CR2_STOP_Pos 12U

#endif /* USART_REG_H_ */
