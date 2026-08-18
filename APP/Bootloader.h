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
*                  Copyright 2012, Marturion Ltd, Lisburn, Co. Antrim, Northern Ireland
*                                          All Rights Reserved
*
*
*
* Filename    :  Bootloader.h
* Programmer  :  Aaron Duignan
* Description :  Global File used for Project Variables and Defines.
* Compiler    :  GNU GCC Ride 7 Version 1.26.10.0130
* Target      :  STM32103
* ST Library  :  Version 3.3.0
*********************************************************************************************************
*/
#ifndef __BOOTLOADER_H
#define __BOOTLOADER_H


/*
*********************************************************************************************************
*                                           INCLUDE FILES
*********************************************************************************************************
*/

/*
*********************************************************************************************************
*                                           DEFINES
*********************************************************************************************************
*/
/* System Defines */
#define SYS_CHECK_BYTE		0x22			// This must be changed in Main program too


#define	BOOTLOAD_NOT_AVAILABLE		0
#define	BOOTLOAD_NEWCODE			1
#define	BOOTLOAD_OLDCODE			2
#define	BOOTLOAD_SAFEFACTORYCODE		3

/*
*********************************************************************************************************
*                                           VARIABLES
*********************************************************************************************************
*/

/* This Struct must be also updated in the Bootloader code for consistency
	otherwise it may not work properly */
__packed typedef struct{
    uint8_t     a;
    uint8_t     b;
    uint8_t     c;
    uint16_t    d;
    uint8_t     day;
    uint8_t     month;
    uint8_t     year;
}version_t;

typedef struct{
	uint8_t	valid;					//initialised structure
	uint8_t	b[3];					//unused
	uint32_t	firmwareSize;		//size of file
	uint32_t	BootAddress;		//where in flash the code is located
	uint16_t	fileChecksum;		//the file cs
	uint8_t	    c[2];	            //unused
    version_t   version;            //version			
}BootFirmware_t;

typedef struct{
	uint8_t			checkByte;			//check if this structure has been initialised
	uint8_t			CodeFirstTimeRun;		//set to 1 in bootloader code after bootloader has been activated
	uint8_t			BootFromStatus;		//0= don't bootload  1-3 selects which code to bootload
	uint8_t			TestNewCodeStatus;		//0= testing complete  1= needs tested (set 1 after bootloader evoked
	uint8_t			LastBootSource;
	uint8_t			a[11];		//unused

	BootFirmware_t		NewCode;
	BootFirmware_t		LastCode;
	BootFirmware_t		SafeFactoryCode;
}BootSetting_t;



/*
*********************************************************************************************************
*                                           FUNCTION PROTOTYPES
*********************************************************************************************************
*/
void api_bootloader_check_firmware_update(void);
void api_bootloader_upload_new_firmware(BootFirmware_t *SystemSettings);

uint8_t hardResetTest(void);

#endif /* __BOOTLOADER_H */

/*
*********************************************************************************************************
*                                           End of globals.h
*********************************************************************************************************
*/
