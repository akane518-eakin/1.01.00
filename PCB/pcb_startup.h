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
 * Filename    :  pcb_startup.h
 * Programmer  :  William Paul
 * Description :  This module is used for all the uart functions.
 *
 **********************************************************************************************************/
#ifndef _PCB_STARTUP_H
#define _PCB_STARTUP_H



#define	STARTUP_BASIC_REQ	0x01
#define	STARTUP_ALL			0x10
#define	SHUTDOWN_DUMMY		0x80

/**********************************************************************************************************
 *	FUNCTION PROTOTYPES
 **********************************************************************************************************/
void pcb_startup(void);
void pcb_map_functions(void);




#endif

