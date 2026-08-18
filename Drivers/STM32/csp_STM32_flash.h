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
 * Filename    :  csp_STM32_flash.h
 * Programmer  :  William Paul
 * Description :  This module is used for all the uart functions.
 *
 **********************************************************************************************************/
#ifndef _CSP_STM32_FLASH_H
#define _CSP_STM32_FLASH_H

/* Includes ------------------------------------------------------------------*/
#include "stm32f10x.h"
#define USER_FLASH_FIRST_PAGE_ADDRESS 	0x08005000	
	
#define USER_FLASH_SIZE   				(USER_FLASH_END_ADDRESS - USER_FLASH_FIRST_PAGE_ADDRESS)
#define FLASH_PAGE_SIZE  				0x800

//#define USER_FLASH_END_ADDRESS        0x0803FFFF		//	STM32F103xCxx - 256kbyte device
//#define USER_FLASH_END_ADDRESS        0x0805FFFF		//	STM32F103xDxx - 384kbyte device
#define USER_FLASH_END_ADDRESS        	0x0807FFFF		//	STM32F103xExx - 512kbyte device
//#define USER_FLASH_END_ADDRESS        0x080BFFFF		//	STM32F103xFxx - 768kbyte device
//#define USER_FLASH_END_ADDRESS        0x080FFFFF		//	STM32F103xGxx - 1Mbyte device

#define USER_FLASH_LAST_PAGE_ADDRESS  	USER_FLASH_END_ADDRESS


void 	csp_STM32_flash_write(__IO uint32_t* Address, uint32_t* Data, uint16_t DataLength);
int8_t 	csp_STM32_flash_erase(uint32_t StartSector);
void 	csp_STM32_flash_init(void);

#endif 
// **********************************************************************************************************
// **********************************************************************************************************
// end of file
