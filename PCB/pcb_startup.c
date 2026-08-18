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
 *  Copyright 2010, Marturion Ltd
 *  All Rights Reserved
 *
 *
 * Filename    :  pcb_startup.c
 * Programmer  :  William Paul
 * Description :  This module is used for all the uart functions.
 *
 **********************************************************************************************************/



/**********************************************************************************************************
 *	INCLUDE FILES
 *********************************************************************************************************/
#include <stdio.h>
#include <stdint.h>

#include "pcb_startup.h"

#include "S25FL0xx.h"

#include "csp_STM32_clks.h"
#include "csp_STM32_spi.h"
#include "csp_STM32_spi1.h"
#include "csp_STM32_spi2.h"
#include "csp_STM32_uart.h"
#include "csp_STM32_uart1.h"
#include "csp_STM32_uart2.h"
#include "csp_STM32_iwdg.h"

#include "pcb_pins.h"
#include "pcb_spi1.h"
#include "pcb_spi2.h"

/**********************************************************************************************************
 *	Local Functions
 *********************************************************************************************************/


/**********************************************************************************************************
 *********************************************************************************************************/


/**********************************************************************************************************
 * Function Name : pcb_map_functions
 * Description   :
 * Arguments     : uint8_t 	level
 * Returns       : None
 * Notes         : None
 *
 * Version		Date d/m/y	    Programmer          Reason for Change
 * 1.0.0
 *********************************************************************************************************/
void pcb_startup(void)
{
	pcb_map_functions();

	STM32_startup();

	io_pins_config();
		PinSet(PWR_LATCH,1);	//power on
		PinSet(EN_LCD,0);
		api_watchdog_init(0);	//Disable	//0 = watchdog disabled

	io_Pins_FSMC_Config();
	// UART
	STM32_uart_config();


	// FLASH
	PinSet(SPI_MEM_PWR,0);							//0= power enable SPI mem chips
	spi1_cs_manager(0xff);							//disbale all SPI cs
	spi1_config(SPI_MODE_0,10000000);
	S25FL0xx_Config();								// Configure the Flash Chip

//	api_watchdog_init(1);	//Disable	//0 = watchdog disabled
	return;
}

/**********************************************************************************************************
 * Function Name : pcb_map_functions
 * Description   :
 * Arguments     : None
 * Returns       : None
 * Notes         : None
 *
 * Version		Date d/m/y	    Programmer          Reason for Change
 * 1.0.0
 *********************************************************************************************************/
void pcb_map_functions(void)
{
	/* Local Variables */
	S25FL0xx_spi_fun_sel(spi1_rdwr, spi1_cs_manager);
	return;
}



//end of file
