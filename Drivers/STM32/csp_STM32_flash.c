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
 * Filename    :  csp_STM32_flash.c
 * Programmer  :  William Paul
 * Description :  This module is used for all the uart functions.
 *
 **********************************************************************************************************/
#include "csp_STM32_flash.h"
#include "csp_STM32_iwdg.h"


/**********************************************************************************************************
 * Function Name : csp_STM32_flash_init
 * Description   : This function is used to
 * Arguments     : void
 * Returns       : void
 * Notes         : None
 *
 * Date Created  : Tue 30/Oct/2018 01:59:58
 * Programmer    : WTP
 *********************************************************************************************************/
void csp_STM32_flash_init(void)
{
	FLASH_Unlock();
}


/**********************************************************************************************************
 * Function Name : csp_STM32_flash_erase
 * Description   : This function is used to
 * Arguments     : void
 * Returns       : void
 * Notes         : None
 *
 * Date Created  : Tue 30/Oct/2018 02:00:04
 * Programmer    : WTP
 *********************************************************************************************************/
int8_t csp_STM32_flash_erase(uint32_t StartSector)
{
	uint32_t FlashAddress;

	FlashAddress = StartSector;

	while (FlashAddress <= (uint32_t) USER_FLASH_LAST_PAGE_ADDRESS){
		if (FLASH_ErasePage(FlashAddress) == FLASH_COMPLETE){
			FlashAddress += FLASH_PAGE_SIZE;
		}
		else{
			return -1;
		}
		watchdog_reload();
	}
	return 0;
}


/**********************************************************************************************************
 * Function Name : csp_STM32_flash_write
 * Description   : This function is used to
 * Arguments     : void
 * Returns       : void
 * Notes         : None
 *
 * Date Created  : Tue 30/Oct/2018 02:00:08
 * Programmer    : WTP
 *********************************************************************************************************/
void csp_STM32_flash_write(__IO uint32_t* FlashAddress, uint32_t* Data ,uint16_t DataLength)
{
	uint32_t i = 0;

	for (i = 0; i < DataLength; i++){
		if (*FlashAddress <= (USER_FLASH_END_ADDRESS-4)){
			if (FLASH_ProgramWord(*FlashAddress, *(uint32_t*)(Data + i)) == FLASH_COMPLETE)	{
				*FlashAddress += 4;
			}
			else{		return;			}
		}
		else{			return;			}
	}

	watchdog_reload();
	return;

}

// **********************************************************************************************************
// **********************************************************************************************************
// end of file