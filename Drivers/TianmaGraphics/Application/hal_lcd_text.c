/**********************************************************************************************************
 *  Marturion Electronics Ltd
 *
 *  Knockmore Hill Business Park
 *  9 Ferguson Drive
 *  Lisburn
 *  Co. Antrim
 *  Northern Ireland
 *  BT28 2EX
 *
 *  Copyright 2017, Marturion Electronics Ltd
 *  All Rights Reserved
 *
 * Filename    :  hal_lcd_text.c
 * Date Created:  Tue 19 Dec 2017 03:51:57 PM
 * Programmer  :  William Paul
 * Description :  This module is used for
 *
 **********************************************************************************************************/
#include <string.h>
#include <stdlib.h>
#include <stdio.h>

#include "hal_lcd_text.h"
#include "fonts.h"

#include "bfcfont.h"

//pick the LCD driver here
#include "csp_LCD_SSD1963.h"


/*********************************************************************************************************
 *		Local Functions
 ********************************************************************************************************/

U16 		    	LCD_GetStringWidth(	const BFC_FONT *pFont,	PSZ text);
U16 	    		LCD_GetTextHeight(	const BFC_FONT *pFont);
const BFC_CHARINFO*	LCD_GetCharInfo(	const BFC_FONT *pFont, char ch);

int 				LCD_DrawChar_RowRowPacked(int x0, int y0, LCD_COLOR colfg,LCD_COLOR colbg, const BFC_FONT *pFont, char ch);

/*********************************************************************************************************
 ********************************************************************************************************/



/*************************************************************************************************
* Function Name :	LCD_DispText_option
* Description   : 	This Function
* Arguments     : 	void
* Returns       : 	void
* Notes         : 	None
* Version	Date d/m/y	Programmer		Reason for Change
* 0.1.0		03/10/17	W. Paul			Created
*************************************************************************************************/
void LCD_DispText_option(U16 startX, U16 startY, U16 startW, U16 startH, TXT_JUSTIFICATION_enum Justification, LCD_COLOR colfg,LCD_COLOR colbg, const BFC_FONT *pFont, PSZ text)
{
	U16 	jusy 			=  0;
	U16 	jusx 			=  0;
	U16 	posx 			=  0;
	U16 	textwidth		=  0;
	U16 	textheight		=  0;
	//int 	scanBase;
	//int 	scanPrefer;
	//int 	dataPack;
	//int 	flag;


	textwidth	=  LCD_GetStringWidth(	pFont,text);
	textheight	=  LCD_GetTextHeight(	pFont);

	//scanBase   = GetFontScanBase(pFont->FontType);
	//scanPrefer = GetFontScanPrefer(pFont->FontType);
	//dataPack   = GetFontDataPack(pFont->FontType);
	// make a flag for switch using conveniently.
	// | 15 | 14 | 13 | 12 | 11 | 10 | 9 | 8 | 7 | 6 | 5 | 4 | 3 | 2 | 1 | 0 |
	// |                   |    scanBase     |   scanPrefer  |   dataPack    |
	//flag = scanBase<<8 | scanPrefer<<4 | dataPack;

	switch(Justification){
		case CENTER_LEFT:	jusy = (startH/2) - (textheight/2);	jusx = 0;							break;
		case CENTER:		jusy = (startH/2) - (textheight/2);	jusx = (startW/2)- (textwidth/2);	break;
		case CENTER_RIGHT:	jusy = (startH/2) - (textheight/2);	jusx = startW 	 - (textwidth);		break;
		case TOP_LEFT:		jusy = 0;							jusx = 0;							break;
		case TOP_CENTER:	jusy = 0;							jusx = (startW/2)- (textwidth/2);	break;
		case TOP_RIGHT:		jusy = 0;							jusx = startW 	 - (textwidth);		break;
		case BOTTOM_LEFT:	jusy = startH - textheight;			jusx = 0;							break;
		case BOTTOM_CENTER:	jusy = startH - textheight;			jusx = (startW/2)- (textwidth/2);	break;
		case BOTTOM_RIGHT:	jusy = startH - textheight;			jusx = startW 	 - (textwidth);		break;
		default:			jusy = 0;							jusx = 0;
	}

	while(*text != 0){
		posx	+= LCD_DrawChar_RowRowPacked(startX + jusx + posx , startY + jusy, colfg, colbg, pFont, *text);
		text++;

//		switch(flag){
//			case 0x000: // row based, 		row preferred, 		unpacked
//			case 0x110: // column based, 	column preferred, 	unpacked
//			case 0x010: // row based, 		column preferred, 	unpacked
//			case 0x100: // Column based, 	Row preferred, 		unpacked
//			case 0x001: // row based, 		row preferred, 		packed
//			case 0x111: // column based, 	column preferred, 	packed
//			case 0x011: // row based, 		column preferred, 	packed
//			case 0x101: // Column based, 	Row preferred, 		packed
//		}

	}

	return;
}




/*************************************************************************************************
* Function Name : 	LCD_GetStringWidth
* Description   : 	This Function
* Arguments     : 	void
* Returns       : 	void
* Notes         : 	None
* Version	Date d/m/y	Programmer		Reason for Change
* 0.1.0		19/12/17	W. Paul			Created
*************************************************************************************************/
U16 LCD_GetStringWidth(const BFC_FONT *pFont,	PSZ text)
{
	U16 	    		width	=  0;
	const BFC_CHARINFO*	char_info;


	if (pFont != NULL){
			// sum all chars widths
		while (*text != 0){
			char_info	=  LCD_GetCharInfo(pFont, *text);
			width 		+= char_info->Width;
			text++;
		}
	}
	return width;
}


/*************************************************************************************************
* Function Name :
* Description   : 	This Function
* Arguments     : 	void
* Returns       : 	void
* Notes         : 	None
* Version	Date d/m/y	Programmer		Reason for Change
* 0.1.0		19/12/17	W. Paul			Created
*************************************************************************************************/
U16 LCD_GetTextHeight(const BFC_FONT *pFont)
{
	U16 height = 0;

	if (pFont != NULL){
		height = pFont->FontHeight;
	}
	return height;
}



/*************************************************************************************************
* Function Name : 	LCD_GetCharInfo
* Description   : 	This Function
* Arguments     : 	void
* Returns       : 	void
* Notes         : 	None
* Version	Date d/m/y	Programmer		Reason for Change
* 0.1.0		19/12/17	W. Paul			Created
*************************************************************************************************/
const BFC_CHARINFO* LCD_GetCharInfo(const BFC_FONT *pFont, char ch)
{
	const BFC_CHARINFO	    *pCharInfo 	=  0;
	const BFC_FONT_PROP 	*pProp 		=  pFont->p.pProp;
	unsigned short 		    first_char;
	unsigned short 		    last_char;
    unsigned short 		    lookup_char;

    lookup_char     =  ch;
    lookup_char     &= 0x00FF;  //clear top bits

	if(pFont == 0 || pFont->p.pProp == 0)
		return 0;

	while(pProp != 0)
	{
		first_char	= pProp->FirstChar;
		last_char	= pProp->LastChar;
		pCharInfo	= pProp->pFirstCharInfo;

		if( lookup_char >= first_char && lookup_char <= last_char ){
			// the character "ch" is inside this range,
			// return this char info, and not search anymore.
			pCharInfo = pCharInfo + (lookup_char - first_char);

			return pCharInfo;
		}
		else{
			// the character "ch" is not in this range
			// so search it in the next range
			pProp = pProp->pNextProp;
		}
	}

	// if the character "ch" is not rendered in this font,
	// we use the first character in this font as the default one.
	if( pCharInfo == 0 ){
		pProp = pFont->p.pProp;
		pCharInfo = pProp->pFirstCharInfo;
    }

    if( pProp == 0 ){
		printf("\r\nChar not avail in this font  %c(0x%04x)",lookup_char,lookup_char);
	}



	return pCharInfo;
}

/*************************************************************************************************
* Function Name : 	LCD_DrawChar_RowRowPacked
* Description   : 	This Function unpacks the data for each charater and sends it to the screen
* Arguments     : 	void
* Returns       : 	void
* Notes         : 	None
* Version	Date d/m/y	Programmer		Reason for Change
* 0.1.0		20/12/17	W. Paul			Created
*************************************************************************************************/
int LCD_DrawChar_RowRowPacked(int x0, int y0, LCD_COLOR colfg,LCD_COLOR colbg, const BFC_FONT *pFont, char ch)
{
	// 1. find the character information first
	const BFC_CHARINFO *pCharInfo = LCD_GetCharInfo(pFont, ch);

	if( pCharInfo != 0 )
	{
		int height 					= pFont->FontHeight;
		int width 					= pCharInfo->Width;
		const unsigned char *pData	= pCharInfo->p.pData8;						// pointer to data array

		int 			x, y;
		LCD_COLOR       colour;
		uint8_t			mask = 0x80;

		// 2. draw all the pixels in this character
		for(y=0; y<height; y++){
			for(x=0; x<width; x++){
				if(*pData & mask){	colour =  colfg;	}
				else{				colour =  colbg;	}

				mask = mask >> 1;
				if (mask == 0){
					mask = 0x80;
					pData++;
				}

				if(colour != TRANSPARENT){
					LCD_SetCursor(x0+x, y0+y);
					LCD_GRAM_wr_cmd();
					LCD_RAM_VALUE	=  colour;
				}
			}
		}

		return width;
	}

	return 0;
}


/*************************************************************************************************
* Function Name :	LCD_DrawChar_RowRowUnpacked
* Description   : 	This Function
* Arguments     : 	void
* Returns       : 	void
* Notes         : 	None
* Version	Date d/m/y	Programmer		Reason for Change
* 0.1.0		20/12/17	W. Paul			Created
*************************************************************************************************/
/*
int LCD_DrawChar_RowRowUnpacked(int x0, int y0,LCD_COLOR colfg,LCD_COLOR colbg, const BFC_FONT *pFont, unsigned short ch)
{
	// 1. find the character information first
	const BFC_CHARINFO *pCharInfo = GetCharInfo(pFont, ch);

	if( pCharInfo != 0 )
	{
		int height = pFont->FontHeight;
		int width = pCharInfo->Width;
		int data_size = pCharInfo->DataSize;                // # bytes of the data array
		const unsigned char *pData = pCharInfo->p.pData8;   // pointer to data array

		int bpp = GetFontBpp(pFont->FontType);              // how many bits per pixel
		int bytesPerLine = (width * bpp + 7) / 8;           // # bytes in a row
		int bLittleEndian = (GetFontEndian(pFont->FontType)==1);

		int 			x, y, col;
		unsigned char 	data, pixel, bit;
		LCD_COLOR 		colour;

		// 2. draw all the pixels in this character
		for(y=0; y<height; y++)
		{
			for(x=0; x<width; x++)
			{
				col = (x * bpp) / 8;       // byte index in the line
				data = pData[y * bytesPerLine + col];

				// every BYTE (8 bits) data includes 8/bpp pixels,
				// we need to get each pixel color index (0,1,2,3... based on bpp) from the BYTE data
				pixel = data;

				// bit index in the BYTE
				// For 1-bpp: bit =  x % 8 (Big Endian),   7 -  x % 8 (Little Endian)
				// For 2-bpp: bit = 2x % 8 (Big Endian),   6 - 2x % 8 (Little Endian)
				// For 4-bpp: bit = 4x % 8 (Big Endian),   4 - 4x % 8 (Little Endian)
				bit = bLittleEndian ? (8-bpp)-(x*bpp)%8 : (x*bpp)%8;

				pixel = pixel<<bit;               // clear left pixels
				pixel = pixel>>(8/bpp-1)*bpp;     // clear right pixels

				if(pixel){	colour =  colfg;	}
				else{		colour =  colbg;	}

				// draw this pixel
				if(colour != TRANSPARENT){
					LCD_SetCursor(x0+x, y0+y);
					LCD_GRAM_wr_cmd();
					LCD_RAM_VALUE	=  colour;
				}
			}
		}

		return width;
	}

	return 0;
}
*/


/*************************************************************************************************
* Function Name :
* Description   : 	This Function
* Arguments     : 	void
* Returns       : 	void
* Notes         : 	None
* Version	Date d/m/y	Programmer		Reason for Change
* 0.1.0		20/12/17	W. Paul			Created
*************************************************************************************************/
/*
int LCD_DrawChar_ColColUnpacked(HDC hdc, int x0, int y0,LCD_COLOR colfg,LCD_COLOR colbg, const BFC_FONT *pFont, unsigned short ch)
{
	// 1. find the character information first
	const BFC_CHARINFO *pCharInfo = GetCharInfo(pFont, ch);

	if( pCharInfo != 0 )
	{
		int height = pFont->FontHeight;
		int width = pCharInfo->Width;
		int data_size = pCharInfo->DataSize;                // # bytes of the data array
		const unsigned char *pData = pCharInfo->p.pData8;   // pointer to data array

		int bpp = GetFontBpp(pFont->FontType);              // how many bits per pixel
		int bytesPerLine = (height * bpp + 7) / 8;          // # bytes in a row
		int bLittleEndian = (GetFontEndian(pFont->FontType)==1);

		int 			x, y, col;
		unsigned char 	data, pixel, bit;
		LCD_COLOR 		color;

		// 2. draw all the pixels in this character
		for(x=0; x<width; x++)
		{
			for(y=0; y<height; y++)
			{
				col = (y * bpp) / 8;       // byte index in the line
				data = pData[x * bytesPerLine + col];

				// every BYTE (8 bits) data includes 8/bpp pixels,
				// we need to get each pixel color index (0,1,2,3... based on bpp) from the BYTE data
				pixel = data;

				// bit index in the BYTE
				// For 1-bpp: bit =  y % 8 (Big Endian),   7 -  y % 8 (Little Endian)
				// For 2-bpp: bit = 2y % 8 (Big Endian),   6 - 2y % 8 (Little Endian)
				// For 4-bpp: bit = 4y % 8 (Big Endian),   4 - 4y % 8 (Little Endian)
				bit = bLittleEndian ? (8-bpp)-(y*bpp)%8 : (y*bpp)%8;

				pixel = pixel<<bit;               // clear left pixels
				pixel = pixel>>(8/bpp-1)*bpp;     // clear right pixels

				if(pixel){	colour =  colfg;	}
				else{		colour =  colbg;	}

				// draw this pixel
				if(colour != TRANSPARENT){
					LCD_SetCursor(x0+x, y0+y);
					LCD_GRAM_wr_cmd();
					LCD_RAM_VALUE	=  colour;
				}
			}
		}

		return width;
	}

	return 0;
}
*/

/**********************************************************************************************************
 **********************************************************************************************************/
//end of file
