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
 * Filename    :  pcb_spi2.c
 * Programmer  :  William Paul
 * Description :  This module is used for all the uart functions.
 *
 **********************************************************************************************************/



/**********************************************************************************************************
 *	INCLUDE FILES
 *********************************************************************************************************/
#include <stdio.h>
#include <stdint.h>

#include "pcb_spi2.h"


#ifdef	SPI2_EN
#include "csp_STM32_spi.h"
#include "csp_STM32_spi2.h"
#include "pcb_pins.h"




/*************************************************************************************************
 * Function Name :		spi2_cs_manager
 * Description   :
 * Arguments     : 		None Listed
 * Returns       : 		None Listed
 * Notes         : 		None Listed
 *
 * Version	Date d/m/y	Programmer	Reason for Change
 * 0.1.0	03/01/12	W. Paul		Created
 *
 *************************************************************************************************/
void spi2_cs_manager(uint8_t device_cs_u8)
{
	/* Local Variables */

    /* Code */
    switch(device_cs_u8){
        case AT42QT2100_DIS:
        /* list all disables here */

            /* disable all cs pins here */
			AT42QT2100_CS_DIS();

            break;


        case AT42QT2100_EN:
//			if(last_active_spi_dev != EG_CHIP2_EN){
//				/*list all other chips on bus here as DIS*/
//
//				/*Configure the SPI bus here for this device*/
//				spi2_config(SPI_MODE_0,1000000);
//	            last_active_spi_dev =  EG_CHIP2_EN;
//			}
			/* enable the spi device here */
			AT42QT2100_CS_EN();

			break;
	
		default:
			printf("\r\n!Err! SPI2 CS man");
    }

  return;

}



#endif	//#ifdef	SPI2_EN

//end of file
