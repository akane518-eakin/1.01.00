/**********************************************************************************************************
*                                           Marturion Ltd
*
*                                           Knockmore Hill Business Park
*                                           9 Ferguson Drive
*                                           Lisburn
*                                           Co. Antrim
*                                           Northern Ireland
*                                           BT28 2EX
*
*
*                   Copyright 2012, Marturion Ltd, Lisburn, Co. Antrim, Northern Ireland
*                                          All Rights Reserved
*
*                                          main.c
*
* Filename    :  main.c
* Programmer  :  Aaron Duignan
* Description :  Main Application file.
* Compiler    :  GNU GCC Ride 7 Version 1.26.10.0130
* Target      :  STM32103
* ST Library  :  Version 3.3.0
**********************************************************************************************************/

/**********************************************************************************************************
*                                           INCLUDE FILES
**********************************************************************************************************/
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include "glb_typedefs.h"

#include "Bootloader.h"

#include "pcb_startup.h"
#include "csp_STM32_uart.h"
#include "pcb_spi2.h"

#include "csp_STM32_uart1.h"
#include "csp_STM32_flash.h"
#include "csp_S25FL0xx.h"


typedef  void (*pFunction)(void);
void firmware_output(void);

#define CODE_VER_STR	"MARTURIONLtd"
#define CODE_END_STR	"CEND"

__root const uint16_t 		checksum_flash 			    @ "ielftool_checksum";
__root const uint8_t 		checksum_end[4]			    @ "checksum_end_mark"		=  CODE_END_STR;
__root const uint32_t 		flash_size	 		        @ "file_size"			    =  (uint32_t)(&checksum_end[3])-0x08005000+5;
__root const uint8_t 		CodeVerify[12] 			    @ "CodeVerification"		=  CODE_VER_STR;
__root const sw_version_t	bootloader_version_st_glb 	@ "FirmwareVer"			    =  {	1,			// 01	 Firmware Revision 01.02.03
                                                                                            0,			// 02
																							3,			// 03
																							10,			// Date	 Firmware Date
																							12,			// Month
																							18,			// Year
																							__TIME__,	// time of compiler output
																							__DATE__	// date of compiler output
																						};

/**********************************************************************************************************
*		NOTES
* - Ensure correct size of device is set in csp_STM32_flash.h
* - check correct spi is initialised
**********************************************************************************************************/




/**********************************************************************************************************
*                                           LOCAL VARIABLES
**********************************************************************************************************/
#define true	1
#define false	0
/**********************************************************************************************************
*                                           LOCAL FUNCTION PROTOTYPES
**********************************************************************************************************/
/**********************************************************************************************************
**********************************************************************************************************/

/*
*********************************************************************************************************
* Function Name : main
* Description   : This function enters bootloader mode if the Buttons are held in the correct sequence.
* Arguments     : None
* Returns       : None
* Notes         : None
*
* Version		Date d/m/Y	    	Programmer          Reason for Change
* 1.0.0		 	08/01/2016 	    	Pauric Lynch	    Original Created
*********************************************************************************************************
*/
void main(void)
{
/* Local Variables */
	pFunction 		Jump_To_Application;
	uint32_t		JumpAddress;


/* Code */
	pcb_startup();																// System Boot-up

	firmware_output();

	api_bootloader_check_firmware_update();


//disable all interrupts before jumping to new code area

    SysTick->CTRL	&= ~SysTick_CTRL_ENABLE;	//sys tic disabled

/* 	Check if valid stack address (RAM address) then jump to user application
 	The first four bytes of the user application should point to start location of the RAM */
	if (((*(__IO uint32_t*)USER_FLASH_FIRST_PAGE_ADDRESS) & 0x2FFE0000 ) == 0x20000000)
	{
		/* Move address of start of code in to JumpAddress variable*/
  		JumpAddress = *(__IO uint32_t*) (USER_FLASH_FIRST_PAGE_ADDRESS + 4);

  		/* Take JumpAddress and type define it as a function pointer and */
  		/* move value in to Jump_To_Application function pointer to new void */
  		Jump_To_Application = (pFunction) JumpAddress;

 		/* Initialize user application's Stack Pointer */
  		__set_MSP(*(__IO uint32_t*) USER_FLASH_FIRST_PAGE_ADDRESS);

  		Jump_To_Application();
	}

	/* If the program exits then something is wrong with the stack address */
	return;
}



/**********************************************************************************************************
 * Function Name : firmware_output
 * Description   : This function is used to output the firmware Revison and Date.
 * Arguments     : None
 * Returns       : None
 * Notes         : None
 *
 * Version		Date d/m/y	    Programmer          Reason for Change
 * 1.0.0		    23/07/2010      Stephen Serplus     Original Created
 * 1.0.1			 9/ 2/2011		William Paul		create structure
 *********************************************************************************************************/
void firmware_output(void)
{
	printf("\r\n\n ");
	printf(" Armstrong FD140i - Bootloader ");

	printf("\r\n%02d.%02d.%02d"		,bootloader_version_st_glb.a
									,bootloader_version_st_glb.b
									,bootloader_version_st_glb.c);
	printf("    %02d/%02d/%02d"		,bootloader_version_st_glb.day
		   							,bootloader_version_st_glb.month
									,bootloader_version_st_glb.year);
	printf("\r\nBuild date: %s"		,bootloader_version_st_glb.date_p);
	printf("\r\nBuild time: %s"		,bootloader_version_st_glb.time_p);

	RCC_ClocksTypeDef	See_RCC_Clocks;
	RCC_GetClocksFreq(&See_RCC_Clocks);
	printf("\r\nSysCLK %d",	See_RCC_Clocks.SYSCLK_Frequency);

	printf("\r\n");
	return;

}


/**********************************************************************************************************
*                                           End of main.c
**********************************************************************************************************/
