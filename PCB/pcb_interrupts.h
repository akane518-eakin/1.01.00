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
 * Filename    :  pcb_interrupts.h
 * Programmer  :  William Paul
 * Description :  This module is used for all the uart functions.
 *
 **********************************************************************************************************/
#ifndef _PCB_INTERRUPTS_H
#define _PCB_INTERRUPTS_H

#define EXT_INT0_EN			0
#define EXT_INT1_EN			0
#define EXT_INT2_EN			0
#define EXT_INT3_EN			0
#define EXT_INT4_EN			0
#define EXT_INT9_5_EN		1			// #PG
#define EXT_INT15_10_EN		1			// Touch Sensor


#define		EXTI0_IRQ_PREM_PRI			1;
#define		EXTI0_IRQ_SUB_PRI			1;

#define		EXTI1_IRQ_PREM_PRI			1;
#define		EXTI1_IRQ_SUB_PRI			1;

#define		EXTI2_IRQ_PREM_PRI			1;
#define		EXTI2_IRQ_SUB_PRI			1;

#define		EXTI3_IRQ_PREM_PRI			1;
#define		EXTI3_IRQ_SUB_PRI			1;

#define		EXTI4_IRQ_PREM_PRI			1;
#define		EXTI4_IRQ_SUB_PRI			1;

#define		EXTI9_5_IRQ_PREM_PRI		1;
#define		EXTI9_5_IRQ_SUB_PRI			1;

#define		EXTI15_10_IRQ_PREM_PRI		1;
#define		EXTI15_10_IRQ_SUB_PRI		1;

#endif
// end of file
