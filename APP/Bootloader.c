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
* Filename    :  Bootloader.c
* Programmer  :  Pauric Lynch
* Description :  Main Application file.
* Compiler    :  GNU GCC Ride 7 Version 1.26.10.0130
* Target      :  STM32103
* ST Library  :  Version 3.3.0
**********************************************************************************************************/

/**********************************************************************************************************
*                                           INCLUDE FILES
**********************************************************************************************************/
#include "stdio.h"
#include "stdint.h"
#include "string.h"
#include "stdbool.h"

#include "Bootloader.h"

#include "csp_S25FL0xx.h"

#include "csp_STM32_uart.h"
#include "csp_STM32_delay.h"
#include "csp_STM32_uart1.h"

#include "csp_STM32_flash.h"
#include "csp_STM32_iwdg.h"

#include "csp_LCD_SSD1963.h"
#include "hal_lcd.h"
#include "hal_lcd_text.h"
#include "Colours.h"
#include "fonts.h"

/**********************************************************************************************************
*                                           LOCAL VARIABLES
**********************************************************************************************************/

uint32_t  	data_cntr;
/**********************************************************************************************************
*                                           LOCAL FUNCTION PROTOTYPES
**********************************************************************************************************/


/*
*********************************************************************************************************
* Function Name : api_bootloader_check_firmware_update
* Description   : This function checks if there is an avliable FW update and performs it.
* Arguments     : None
* Returns       : None
* Notes         : None
*
* Version		Date d/m/Y	    	Programmer          Reason for Change
* 1.0.0		 	08/01/16	    	Pauric Lynch        Original Created
*********************************************************************************************************
*/
void api_bootloader_check_firmware_update(void)
{
/* Local Variables */
	BootSetting_t	 	SystemSettings;
	BootFirmware_t		Firmware;
	uint8_t				result	=  0;

/* Code */
	csp_mem_rd((uint8_t*)&SystemSettings, BOOTLOAD_SETTINGS_FLASH_ADDR, sizeof(SystemSettings));

	/* Check for an Update in Flash and make sure the checkByte matches */
	if((SystemSettings.BootFromStatus != BOOTLOAD_NOT_AVAILABLE) && (SystemSettings.checkByte == SYS_CHECK_BYTE))
	{
		printf("\r\nBoot-Upload-%d-Valid %d %d %d"	,SystemSettings.BootFromStatus
			   										,SystemSettings.NewCode.valid
													,SystemSettings.LastCode.valid
													,SystemSettings.SafeFactoryCode.valid
													);
		/* Load the new Firmware */
		if(SystemSettings.BootFromStatus == BOOTLOAD_NEWCODE){
			if(	SystemSettings.NewCode.valid){
				Firmware.firmwareSize	=  SystemSettings.NewCode.firmwareSize;
				Firmware.BootAddress	=  SystemSettings.NewCode.BootAddress;
				Firmware.fileChecksum	=  SystemSettings.NewCode.fileChecksum;
				memcpy(	&Firmware.version,&SystemSettings.NewCode.version,sizeof(version_t) );
				result	=  1;
			}
			if(SystemSettings.LastCode.valid){
				SystemSettings.BootFromStatus		=  BOOTLOAD_OLDCODE;
			}
			else if(SystemSettings.SafeFactoryCode.valid){
				SystemSettings.BootFromStatus		=  BOOTLOAD_SAFEFACTORYCODE;
			}
			else{
				SystemSettings.BootFromStatus		=  BOOTLOAD_NOT_AVAILABLE;
			}

		}
		else if(SystemSettings.BootFromStatus == BOOTLOAD_OLDCODE){
			if(	SystemSettings.LastCode.valid){
				Firmware.firmwareSize	=  SystemSettings.LastCode.firmwareSize;
				Firmware.BootAddress	=  SystemSettings.LastCode.BootAddress;
				Firmware.fileChecksum	=  SystemSettings.LastCode.fileChecksum;
				memcpy(	&Firmware.version,&SystemSettings.LastCode.version,sizeof(version_t) );

				result	=  1;
			}
			if(SystemSettings.SafeFactoryCode.valid){
				SystemSettings.BootFromStatus		=  BOOTLOAD_SAFEFACTORYCODE;
			}
			else{
				SystemSettings.BootFromStatus		=  BOOTLOAD_NOT_AVAILABLE;
			}

		}
		else if(SystemSettings.BootFromStatus == BOOTLOAD_SAFEFACTORYCODE){
			if(	SystemSettings.SafeFactoryCode.valid){
				Firmware.firmwareSize	=  SystemSettings.SafeFactoryCode.firmwareSize;
				Firmware.BootAddress	=  SystemSettings.SafeFactoryCode.BootAddress;
				Firmware.fileChecksum	=  SystemSettings.SafeFactoryCode.fileChecksum;
				memcpy(	&Firmware.version,&SystemSettings.SafeFactoryCode.version,sizeof(version_t) );
				result	=  1;
			}
			if(SystemSettings.SafeFactoryCode.valid){
				SystemSettings.BootFromStatus		=  BOOTLOAD_SAFEFACTORYCODE;
			}
			else{
				SystemSettings.BootFromStatus		=  BOOTLOAD_NOT_AVAILABLE;
			}
		}
		else{
			SystemSettings.checkByte = SYS_CHECK_BYTE;
		}


		if(result){
			//init LCD screen
		  	LCD_Init_SSD1963();
			LCD_blank_screen(COLOUR_BLUE);	//Blue screen
		  	//
			api_bootloader_upload_new_firmware(&Firmware);

			/* Update the Flags */
			SystemSettings.LastBootSource		=  SystemSettings.BootFromStatus;
			SystemSettings.CodeFirstTimeRun		=  1;
			SystemSettings.TestNewCodeStatus	=  1;
			csp_sys_mem_wr((uint8_t*)&SystemSettings, BOOTLOAD_SETTINGS_FLASH_ADDR, sizeof(SystemSettings));
			printf("\r\nBootload Success");
			Delay(1000);
			LCD_DisplayOff();
		}
		else{
			SystemSettings.LastBootSource		=  SystemSettings.BootFromStatus;
			SystemSettings.CodeFirstTimeRun		=  0;
			SystemSettings.TestNewCodeStatus	=  0;
			csp_sys_mem_wr((uint8_t*)&SystemSettings, BOOTLOAD_SETTINGS_FLASH_ADDR, sizeof(SystemSettings));
			printf("\r\nBootload fail");
		}

		Delay(250);
	}
}


/*
*********************************************************************************************************
* Function Name : api_bootloader_upload_new_firmware
* Description   : This function uploads the new Firmware.
* Arguments     : None
* Returns       : None
* Notes         : None
*
* Version		Date d/m/Y	    	Programmer          Reason for Change
* 1.0.0		 	08/01/16	    	Pauric Lynch        Original Created
*********************************************************************************************************
*/
void api_bootloader_upload_new_firmware(BootFirmware_t *NewFirmware)
{
	/* Local Variables */
	uint8_t			flash_mem_boot1_glb[528];
	uint8_t				array_u8[16];
	uint8_t				x;
	uint16_t				page_index_u16;
	uint32_t				data_for_flash[4];
	uint32_t				byte_cntr			=  0;
	uint32_t				addr;
	uint32_t    			i;
	uint32_t				z;
	uint32_t				ii;
	static __IO uint32_t 	FlashWriteAddress	=  USER_FLASH_FIRST_PAGE_ADDRESS;
	union{
		uint8_t		bytes_u8[4];
		uint32_t	result_u32;
	}data_u;
	uint16_t				percentage_complete;
	uint16_t				last_per	= 0;
	char	str[35];

	sprintf(str,"Loading Firmware..");
	LCD_DispText_option(10,40, 400, 10, CENTER_LEFT, COLOUR_WHITE,COLOUR_BLUE, &fontArial13h, str);

	sprintf(str,"Version");
	LCD_DispText_option(10,65, 400, 10, CENTER_LEFT, COLOUR_WHITE,COLOUR_BLUE, &fontArial13h, str);
	sprintf(str,"%d.%d.%d.%d"			,NewFirmware->version.a
										,NewFirmware->version.b
										,NewFirmware->version.c
										,NewFirmware->version.d	);
	LCD_DispText_option(30,80, 400, 10, CENTER_LEFT, COLOUR_WHITE,COLOUR_BLUE, &fontArial13h, str);
	sprintf(str,"%02d/%02d/%02d"	,NewFirmware->version.day
										,NewFirmware->version.month
										,NewFirmware->version.year	);
	LCD_DispText_option(30,95, 400, 10, CENTER_LEFT, COLOUR_WHITE,COLOUR_BLUE, &fontArial13h, str);

	LCD_DrawRect_1( 10-2, 150-2, 404, 24, COLOUR_WHITE);

	/* Code */
	/* Initialise all the arrays to 0 */
	memset(&array_u8,		0x00,sizeof array_u8);
	memset(&data_for_flash,	0x00,sizeof data_for_flash);
	memset(&data_u,		    0x00,sizeof data_u);

	/* This function is used to unlock flash so it can be written to */
	csp_STM32_flash_init();
	csp_STM32_flash_erase(USER_FLASH_FIRST_PAGE_ADDRESS);

	/* Find out how many pages need to be loaded from Flash */
	page_index_u16 = NewFirmware->firmwareSize/528;
	printf("\r\nLoading File into Flash\r\n");

	/*  This loop reads in 16 bytes from external memory, converts them in to
	4 32bit variables and writes these variables in to STM32 Flash memory */
	for(i=0; i<=page_index_u16; i++){
		addr = NewFirmware->BootAddress + (i*528);
		/* Load in boot file from memory */
		csp_mem_rd(flash_mem_boot1_glb,addr,264);
		csp_mem_rd(&flash_mem_boot1_glb[264],addr+264,264);

		for(ii=0; ii<528; ii+=16){
			/* If all All the bytes have been loaded exit */
			if(byte_cntr>=NewFirmware->firmwareSize)break;

			/* Extract and join into 4, 32-bit variable */
			for(x=0; x<4; x++){
				data_u.bytes_u8[3]	=  flash_mem_boot1_glb[ii+3+(x*4)];
				data_u.bytes_u8[2]	=  flash_mem_boot1_glb[ii+2+(x*4)];
				data_u.bytes_u8[1]	=  flash_mem_boot1_glb[ii+1+(x*4)];
				data_u.bytes_u8[0]	=  flash_mem_boot1_glb[ii+0+(x*4)];
				data_for_flash[x]	=  data_u.result_u32;
			}
			/* Move to start address for these current 4 32bit variables */
			FlashWriteAddress = USER_FLASH_FIRST_PAGE_ADDRESS + (i*528) + ii;

			/* Write this 4 32bit variables in to user flash memory */
			csp_STM32_flash_write(&FlashWriteAddress, (uint32_t*)data_for_flash, 4);

			/* Delay to stable Flash memory */
			for(z=0; z<100; z++){	__NOP();	}
			byte_cntr += 16;

		}
		percentage_complete	= ((i*100)/page_index_u16);
		printf("Flash Loaded %d %%\r",percentage_complete);

		//LCD progress BAR
		if(last_per != percentage_complete){
			LCD_FillRect( 10 + (last_per*4), 150, (percentage_complete - last_per)*4, 20, COLOUR_WHITE);
			last_per	=  percentage_complete;
		}
		//end
		if(byte_cntr>=NewFirmware->firmwareSize)break;
	}

	/* Firmware Update Complete */
	watchdog_reload();
	Delay(100);
	printf("Flash Loaded 100 %%  \r");
	printf("Bytes moved %x ",byte_cntr);
	printf("Last Flash address written %x ",FlashWriteAddress);

	return;
}



/**********************************************************************************************************
 **********************************************************************************************************/
//end of file
