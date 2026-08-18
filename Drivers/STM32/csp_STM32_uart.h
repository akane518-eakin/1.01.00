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
 * Filename    :  csp_STM32_uart.h
 * Programmer  :  William Paul
 * Description :  This module is used for all the uart functions.
 *
 **********************************************************************************************************/
#ifndef _CSP_STM32_UART_H
#define _CSP_STM32_UART_H


/**********************************************************************************************************
 *		Include Files
 *********************************************************************************************************/
#include "pcb_uart.h"


/**********************************************************************************************************
 *  PRECOMPILE FUNCTION DEFINES
 **********************************************************************************************************/
#ifndef UART_PRINTF_PORT
#error	UART_PRINTF_PORT not defined in pcb_uart.h
#endif


/**********************************************************************************************************
 *	DEFINES
 **********************************************************************************************************/
typedef struct	SERIAL_st
{
	uint16_t				wr_index_u8;
	uint16_t				rd_index_u8;
	uint16_t				cnt_u8;
	union{
		uint8_t			byte;
		struct{
			uint8_t		overflow	:1;
			uint8_t		empty		:1;
			uint8_t		flow_stop	:1;
			uint8_t		nused		:5;
		}bits;
	}flags;
	volatile uint16_t	timeout_timer_u16;

} t_serial_st;


/**********************************************************************************************************
 *	EXTERNAL VARS
 **********************************************************************************************************/

/**********************************************************************************************************
 *	FUNCTION PROTOTYPES
 **********************************************************************************************************/
extern uint8_t 	(*debug_getchar)(	uint16_t wait_time_u16,	uint8_t *rec_status_u8);
extern void		(*debug_putchar)(	uint8_t tx_char_u8);

void uart_debug_fun_sel (unsigned char	port);

void STM32_uart_config(void);
void uart_timer_control(void);

#endif
/*********************************************************************************************************
 *********************************************************************************************************/
//end of file


