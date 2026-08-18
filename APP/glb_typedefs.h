/*
*********************************************************************************************************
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
*                  Copyright 2010, Marturion Ltd, Lisburn, Co. Antrim, Northern Ireland
*                                          All Rights Reserved
*
*
*
* Filename    :  glb_typedefs.h
* Programmer  :  William Paul
* Description :  Global File used for Project Variables and Defines.
* Compiler    :  GNU GCC Ride 7 Version 1.26.10.0130
* Target      :  STM32103
* ST Library  :  Version 3.3.0
*********************************************************************************************************
*/
#ifndef __GLB_TYPEDEFS_H
#define __GLB_TYPEDEFS_H


/**********************************************************************************************************
*                                           INCLUDE FILES
**********************************************************************************************************/

/**********************************************************************************************************
*                                           DEFINES
**********************************************************************************************************/
/* ASCII characters */
#define	STX_CHAR			0x02
#define	ETX_CHAR			0x03
#define	ACK_CHAR			0x06
#define	BCK_CHAR			0x08
#define	LF_CHAR				0x0A
//#define	CR_CHAR				0x0D
#define	NAK_CHAR			0x15
#define	ESC_CHAR			0x1B
#define	SPACE_CHAR			0x20
#define	ESK_MARK_CHAR		0x21
#define	COMMA_CHAR			0x2C
#define	DASH_SIGN_CHAR		0x2D
#define	DOT_SIGN_CHAR		0x2E
#define	FORWARD_SL_CHAR		0x2F
#define	EQUALS_SIGN_CHAR	0x3D
#define	QUESTION_MARK_CHAR	0x3F
#define	UNDERSCORE_CHAR		0x5F

#define	AMPERSAND_CHAR		0x26
#define	PLUS_CHAR			0x2B
#define	HASH_CHAR			0x23
#define	CTRL_Z				0x1A

#define	END_CHAR_1			0xC5
#define	END_CHAR_2			0xD6
#define	SYNC_CHAR			0xA4

#define	BASE10	10
#define	BASE16	16
#define	DUMMY				0x55

/*********************************************************************************************************
*                                           TYPEDEFS
**********************************************************************************************************/
typedef struct {
	uint8_t 		a;
	uint8_t 		b;
	uint8_t 		c;
	uint8_t 		day;
	uint8_t 		month;
	uint8_t 		year;
	uint8_t const	*time_p;  /* pointer to date-time string */
	uint8_t const	*date_p;  /* pointer to date-time string */
}sw_version_t;





#endif

/*
*********************************************************************************************************
*                                           End of glb_typedef.h
*********************************************************************************************************
*/
