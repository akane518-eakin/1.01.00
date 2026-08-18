/**********************************************************************************************************
 *  Marturion Ltd
 *
 *	Knockmore Hill Business Park
 *	9 Ferguson Drive
 *  Lisburn
 *  Co. Antrim
 *  Northern Ireland
 *  BT28 2EX
 *
 *  Copyright 2018, Marturion Ltd
 *  All Rights Reserved
 *
 *
 * Filename    :  csp_STM32_uart4.h
 * Programmer  :  William Paul
 * Description :  This module is used for all the uart functions.
 *
 **********************************************************************************************************/
#ifndef _CSP_STM32_UART4_H
#define _CSP_STM32_UART4_H

/**********************************************************************************************************
 *	NOTES
 **********************************************************************************************************
#define mCSP_USART4_RTS_PIN_GO						GPIO_SetBits(			UART4_RTS_PORT, UART4_RTS_PIN)
#define mCSP_USART4_RTS_PIN_STOP					GPIO_ResetBits(			UART4_RTS_PORT, UART4_RTS_PIN)
#define mCSP_USART4_CTS_READ						GPIO_ReadInputDataBit(	UART4_CTS_PORT, UART4_CTS_PIN)


**********************************************************************************************************/



/**********************************************************************************************************
 *	INCLUDE FILES
 **********************************************************************************************************/
#include "pcb_uart4.h"
#include "pcb_pins.h"

/**********************************************************************************************************
 *  PRECOMPILE FUNCTION DEFINES
 **********************************************************************************************************/
#ifndef UART4_RX_BUF_EN
#error	UART4_RX_BUF_EN not defined in pcb_uart4.h
#endif
#ifndef UART4_TX_BUF_EN
#error	UART4_TX_BUF_EN not defined in pcb_uart4.h
#endif
#ifndef UART4_RX_FLOW_RTS_EN
#error	UART4_RX_FLOW_RTS_EN not defined in pcb_uart4.h
#endif
#ifndef UART4_TX_FLOW_CTS_EN
#error	UART4_TX_FLOW_CTS_EN not defined in pcb_uart4.h
#endif
#ifndef UART4_BAUD
#error	UART4_BAUD not defined in pcb_uart4.h
#endif

#if( UART4_RX_BUF_EN == 1)
	#ifndef UART4_RX_BUFFER_SIZE
	#error	UART4_RX_BUFFER_SIZE not defined in pcb_uart4.h
	#endif
#endif

#if( UART4_RX_BUF_EN == 1)
	#ifndef UART4_TX_BUFFER_SIZE
	#error	UART4_TX_BUFFER_SIZE not defined in pcb_uart4.h
	#endif
	#ifndef UART4_TX_TIMEOUT
	#error	UART4_TX_TIMEOUT not defined in pcb_uart4.h
	#endif
#endif

#if( UART4_RX_FLOW_RTS_EN == 1)
	#ifndef UART4_RTS_STOP_TRIG
	#error	UART4_RTS_STOP_TRIG not defined in pcb_uart4.h
	#endif
	#ifndef UART4_RTS_GO_TRIG
	#error	UART4_RTS_GO_TRIG not defined in pcb_uart4.h
	#endif
	#ifndef UART4_RTS_PORT
	#error  UART4_RTS_PORT not defined in pcb_pins.h
	#endif
	#ifndef UART4_RTS_PIN
	#error  UART4_RTS_PIN not defined in pcb_pins.h
	#endif
	#ifndef mCSP_UART4_RTS_PIN_HI
	#error  mCSP_UART4_RTS_PIN_HI not defined in pcb_pins.h
	#endif
	#ifndef mCSP_UART4_RTS_PIN_LOW
	#error  mCSP_UART4_RTS_PIN_LOW not defined in pcb_pins.h
	#endif
#endif

#if( UART4_TX_FLOW_CTS_EN == 1)
	#ifndef UART4_CTS_PORT
	#error  UART4_CTS_PORT not defined in pcb_pins.h
	#endif
	#ifndef UART4_CTS_PIN
	#error  UART4_CTS_PIN not defined in pcb_pins.h
	#endif
	#ifndef mCSP_UART4_CTS_READ
	#error  mCSP_UART4_CTS_READ not defined in pcb_pins.h
	#endif
#endif

#if(UART4_RTS_POLARITY_GO == 1)
#define mCSP_UART4_RTS_PIN_GO					mCSP_UART4_RTS_PIN_HI
#define mCSP_UART4_RTS_PIN_STOP					mCSP_UART4_RTS_PIN_LOW
#else
#define mCSP_UART4_RTS_PIN_GO					mCSP_UART4_RTS_PIN_LOW
#define mCSP_UART4_RTS_PIN_STOP					mCSP_UART4_RTS_PIN_HI
#endif

/**********************************************************************************************************
 *  DEFINES
 **********************************************************************************************************/
#define UART4_IRQ_PREM_PRI			0
#define UART4_IRQ_SUB_PRI			3

/**********************************************************************************************************
 *  VARIABLES
 **********************************************************************************************************/

/**********************************************************************************************************
 *	FUNCTION PROTOTYPES
 **********************************************************************************************************/
void	uart4_config(uint32_t baud_rate_u32);

void	uart4_init_rx_buf(void);
void 	uart4_init_tx_buf(void);

uint8_t uart4_getchar(uint16_t wait_time_u16,uint8_t *rec_status_u8);
void	uart4_putchar(uint8_t tx_char_u8);

void	uart4_IRQ(void);
void 	uart4_timer_control(void);

#endif
/*********************************************************************************************************
 *********************************************************************************************************/
//end of file


