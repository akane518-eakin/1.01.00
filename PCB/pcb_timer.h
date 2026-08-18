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
 * Filename    :  pcb_timer.h
 * Programmer  :  William Paul
 * Description :  This module is used for all the uart functions.
 *
 **********************************************************************************************************/
#ifndef _PCB_TIMER_H
#define _PCB_TIMER_H

/* enabling these bits will allow the uart to be compiled & initialised at start up */
#define TIMER1_EN		0
#define TIMER1_INT_EN	0
#define TIMER1_CH1_EN	0
#define TIMER1_CH2_EN	0
#define TIMER1_CH3_EN	0
#define TIMER1_CH4_EN	0

#define TIMER2_EN		1
#define	TIMER2_INT_EN	1
#define TIMER2_CH1_EN	0
#define TIMER2_CH2_EN	0
#define TIMER2_CH3_EN	0
#define TIMER2_CH4_EN	0



//#define TIMER3_EN		0
#define TIMER3_EN	1
//#define	TIMER3_INT_EN	0
#define	TIMER3_INT_EN	1
#define TIMER3_CH1_EN	0
#define TIMER3_CH2_EN	0
#define TIMER3_CH3_EN	0
#define TIMER3_CH4_EN	0

#define TIMER7_EN		1
#define TIMER7_INT_EN   1

#define TIMER4_EN		1
#define	TIMER4_INT_EN	1



#endif

