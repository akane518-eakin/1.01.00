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
*                   Copyright 2010, Marturion Ltd, Lisburn, Co. Antrim, Northern Ireland
*                                          All Rights Reserved
*
*                                          stm32f10x_it.c
*
* Filename    :  stm32f10x_it.c
* Programmer  :  Stephen Serplus
* Description :  This module is used for all the Main Interrupt Service Routines on the chip.
* Compiler    :  GNU GCC Ride 7 Version 1.26.10.0130
* Target      :  STM32103
* ST Library  :  Version 3.3.0
*********************************************************************************************************
*/


/*
*********************************************************************************************************
*                                           INCLUDE FILES
*********************************************************************************************************
*/
#include <stdio.h>
#include <stdint.h>
#include "stm32f10x_it.h"
#include "stm32f10x_rtc.h"
#include "stm32f10x_exti.h"
#include "stm32f10x_tim.h"


#include "csp_STM32_delay.h"
#include "pcb_timer.h"
//#include "pcb_RTC.h"
#include "pcb_uart.h"
//#include	"api_audio.h"
#if(UART1_EN == 1)
#include "pcb_uart1.h"
#include "csp_STM32_uart.h"
#include "csp_STM32_uart1.h"
#endif
#if(UART2_EN == 1)
#include "pcb_uart2.h"
#include "csp_STM32_uart.h"
#include "csp_STM32_uart2.h"
#endif
#if(UART3_EN == 1)
#include "pcb_uart3.h"
#include "csp_STM32_uart.h"
#include "csp_STM32_uart3.h"
#endif
#if(UART4_EN == 1)
#include "pcb_uart4.h"
#include "csp_STM32_uart.h"
#include "csp_STM32_uart4.h"
#endif
#if(UART5_EN == 1)
#include "pcb_uart5.h"
#include "csp_STM32_uart.h"
#include "csp_STM32_uart5.h"
#endif


/*
*********************************************************************************************************
*                                           GLOBALS VARIABLES
*********************************************************************************************************
*/






/********************************************************************************************************
* Function Name : NMI_Handler
* Description   : This function is used for when a NMI (Non-Maskable Interrupt) exception.
* Arguments     : None
* Returns       : None
* Notes         : Refer to Document RM0008.pdf page 82
*				Non maskable interrupt. The RCC Clock Security System (CSS) is linked to the NMI vector.
*				Type of priority: fixed
*				Priority		: -3
*				Address			: 0x0000_0004
*
* Version		Date d/m/y	    Programmer          Reason for Change
* 1.0.0		    13/08/2010      Stephen Serplus     Original Created
********************************************************************************************************/
void NMIException(void)
{
	printf("\n\rNMI :%u", __LINE__);
    while (1){
  	}
}



/*********************************************************************************************************
* Function Name : HardFault_Handler
* Description   : This function is used for when a Hard Fault exception occurs
* Arguments     : None
* Returns       : None
* Notes         : 	HardFault:  All class of fault
*					Type of priority: fixed
*					Priority		: -1
*					Address			: 0x0000_000C
*
* Version		Date d/m/y	    Programmer          Reason for Change
* 1.0.0		    13/08/2010      Stephen Serplus     Original Created
*********************************************************************************************************/
void HardFaultException(void)
{
	printf("\n\rFault Hard :%u", __LINE__);
	while (1){
	}
}

/**********************************************************************************************************
* Function Name : MemManage_Handler
* Description   : This function is used for when a Memory Manage exception occurs
* Arguments     : None
* Returns       : None
* Notes         : 	MemManage:  AMemory management
*					Type of priority: settable
*					Priority		: 0
*					Address			: 0x0000_0010
*
* Version		Date d/m/y	    Programmer          Reason for Change
* 1.0.0		    13/08/2010      Stephen Serplus     Original Created
**********************************************************************************************************/
void MemManageException(void)
{
  /* Go to infinite loop when Memory Manage exception occurs */
	printf("\n\rFault Mem :%u", __LINE__);
	while (1){
	}
}

/**********************************************************************************************************
* Function Name : BusFault_Handler
* Description   : This function is used for when a Bus Fault exception occurs
* Arguments     : None
* Returns       : None
* Notes         : 	Pre-fetch fault, memory access fault
*					Type of priority: settable
*					Priority		: 1
*					Address			: 0x0000_0014
*
* Version		Date d/m/y	    Programmer          Reason for Change
* 1.0.0		    13/08/2010      Stephen Serplus     Original Created
**********************************************************************************************************/
void BusFaultException(void)
{
  /* Go to infinite loop when Bus Fault exception occurs */
	printf("\n\rFault Bus :%u", __LINE__);
	while (1){
	}
}


/**********************************************************************************************************
* Function Name : UsageFault_Handler
* Description   : This function is used for when a Usage Fault exception occurs
* Arguments     : None
* Returns       : None
* Notes         : 	Undefined instruction or illegal state
*					Type of priority: settable
*					Priority		: 2
*					Address			: 0x0000_0018
*
* Version		Date d/m/y	    Programmer          Reason for Change
* 1.0.0		    13/08/2010      Stephen Serplus     Original Created
**********************************************************************************************************/
void UsageFaultException(void)
{
  /* Go to infinite loop when Usage Fault exception occurs */
	printf("\n\rFault Usage :%u", __LINE__);
	while (1){
	}
}

/**********************************************************************************************************
* Function Name : SVC_Handler
* Description   : This function is used for setting a service call
* Arguments     : None
* Returns       : None
* Notes         : 	System service call via SWI instruction
*					Type of priority: settable
*					Priority		: 3
*					Address			: 0x0000_002C
*
* Version		Date d/m/y	    Programmer          Reason for Change
* 1.0.0		    13/08/2010      Stephen Serplus     Original Created
**********************************************************************************************************/
void SVCHandler(void)
{
}

/**********************************************************************************************************
* Function Name : DebugMonitor
* Description   : This function is used for handling Debug Monitor exception.
* Arguments     : None
* Returns       : None
* Notes         : 	Debug Monitor
*					Type of priority: settable
*					Priority		: 4
*					Address			: 0x0000_0030
*
* Version		Date d/m/y	    Programmer          Reason for Change
* 1.0.0		    13/08/2010      Stephen Serplus     Original Created
**********************************************************************************************************/
void DebugMonitor(void)
{
}

/**********************************************************************************************************
* Function Name : PendSV_Handler
* Description   : This function is used for handling PendSVC exception.
* Arguments     : None
* Returns       : None
* Notes         : 	Pendable request for system service
*					Type of priority: settable
*					Priority		: 5
*					Address			: 0x0000_0038
*
* Version		Date d/m/y	    Programmer          Reason for Change
* 1.0.0		    13/08/2010      Stephen Serplus     Original Created
**********************************************************************************************************/
void PendSVC(void)
{
}

/**********************************************************************************************************
* Function Name : SysTick_Handler
* Description   : This function is used for handling SysTick Handler.
* Arguments     : None
* Returns       : None
* Notes         : 	Pendable request for system service
*					Type of priority: settable
*					Priority		: 6
*					Address			: 0x0000_003C
*
* Version		Date d/m/y	    Programmer          Reason for Change
* 1.0.0		    13/08/2010      Stephen Serplus     Original Created
**********************************************************************************************************/
void SysTick_Handler(void)
{
	Decrement_TimingDelay();
	uart_timer_control();

}

/*******************************************************************************
* Function Name  : WWDG_IRQHandler
* Description    : This function handles WWDG interrupt request.
* Input          : None
* Output         : None
* Return         : None
*******************************************************************************/
void WWDG_IRQHandler(void)
{
}

/*******************************************************************************
* Function Name  : PVD_IRQHandler
* Description    : This function handles PVD interrupt request.
* Input          : None
* Output         : None
* Return         : None
*******************************************************************************/
void PVD_IRQHandler(void)
{
}

/*******************************************************************************
* Function Name  : TAMPER_IRQHandler
* Description    : This function handles Tamper interrupt request.
* Input          : None
* Output         : None
* Return         : None
*******************************************************************************/
void TAMPER_IRQHandler(void)
{
}

/**********************************************************************************************************
* Function Name : RTC_IRQHandler
* Description   : This function is used for handling RTC interrupts
* Arguments     : None
* Returns       : None
* Notes         :
*
* Version		Date d/m/y	    Programmer          Reason for Change
* 1.0.0		    18/11/2010      Philip Gillespie     Original Created
**********************************************************************************************************/
#ifdef _RTC_IRQ_EN
#warning _RTC_IRQ_EN is enabled

void RTC_IRQHandler(void)
{
	if (RTC_GetITStatus(RTC_IT_SEC) != RESET){
		RTC_ClearITPendingBit(RTC_IT_SEC);			/* Clear the RTC Second interrupt */
	}

	if (RTC_GetITStatus(RTC_IT_ALR) != RESET){
		RTC_ClearITPendingBit(RTC_IT_ALR);			/* Clear the RTC Alarm interrupt */
	}

	return;
}
#endif

/*******************************************************************************
* Function Name  : FLASH_IRQHandler
* Description    : This function handles Flash interrupt request.
* Input          : None
* Output         : None
* Return         : None
*******************************************************************************/
void FLASH_IRQHandler(void)
{
}

/*******************************************************************************
* Function Name  : RCC_IRQHandler
* Description    : This function handles RCC interrupt request.
* Input          : None
* Output         : None
* Return         : None
*******************************************************************************/
void RCC_IRQHandler(void)
{
}

/*******************************************************************************
* Function Name  : EXTI0_IRQHandler
* Description    : This function handles External interrupt Line 0 request.
* Input          : None
* Output         : None
* Return         : None
*******************************************************************************/
void EXTI0_IRQHandler(void)
{
	/* This Interrupt is for the Nordic Radio */
  	EXTI_ClearITPendingBit(EXTI_Line0);
}

/*******************************************************************************
* Function Name  : EXTI1_IRQHandler
* Description    : This function handles External interrupt Line 1 request.
* Input          : None
* Output         : None
* Return         : None
*******************************************************************************/
void EXTI1_IRQHandler(void)
{
	printf("interrupt happened");

	EXTI_ClearITPendingBit(EXTI_Line1);
}

/*******************************************************************************
* Function Name  : EXTI2_IRQHandler
* Description    : This function handles External interrupt Line 2 request.
* Input          : None
* Output         : None
* Return         : None
*******************************************************************************/
void EXTI2_IRQHandler(void)
{
	EXTI_ClearITPendingBit(EXTI_Line2);
}

/*******************************************************************************
* Function Name  : EXTI3_IRQHandler
* Description    : This function handles External interrupt Line 3 request.
* Input          : None
* Output         : None
* Return         : None
*******************************************************************************/
void EXTI3_IRQHandler(void)
{
	EXTI_ClearITPendingBit(EXTI_Line3);
}

/*******************************************************************************
* Function Name  : EXTI4_IRQHandler
* Description    : This function handles External interrupt Line 4 request.
* Input          : None
* Output         : None
* Return         : None
*******************************************************************************/
void EXTI4_IRQHandler(void)
{
	EXTI_ClearITPendingBit(EXTI_Line4);
}

/*******************************************************************************
* Function Name  : DMA1_Channel1_IRQHandler
* Description    : This function handles DMA1 Channel 1 interrupt request.
* Input          : None
* Output         : None
* Return         : None
*******************************************************************************/
void DMA1_Channel1_IRQHandler(void)
{
}

/*******************************************************************************
* Function Name  : DMA1_Channel2_IRQHandler
* Description    : This function handles DMA1 Channel 2 interrupt request.
* Input          : None
* Output         : None
* Return         : None
*******************************************************************************/
void DMA1_Channel2_IRQHandler(void)
{
}

/*******************************************************************************
* Function Name  : DMA1_Channel3_IRQHandler
* Description    : This function handles DMA1 Channel 3 interrupt request.
* Input          : None
* Output         : None
* Return         : None
*******************************************************************************/
void DMA1_Channel3_IRQHandler(void)
{
}

/*******************************************************************************
* Function Name  : DMA1_Channel4_IRQHandler
* Description    : This function handles DMA1 Channel 4 interrupt request.
* Input          : None
* Output         : None
* Return         : None
*******************************************************************************/
void DMA1_Channel4_IRQHandler(void)
{
}

/*******************************************************************************
* Function Name  : DMA1_Channel5_IRQHandler
* Description    : This function handles DMA1 Channel 5 interrupt request.
* Input          : None
* Output         : None
* Return         : None
*******************************************************************************/
void DMA1_Channel5_IRQHandler(void)
{
}

/*******************************************************************************
* Function Name  : DMA1_Channel6_IRQHandler
* Description    : This function handles DMA1 Channel 6 interrupt request.
* Input          : None
* Output         : None
* Return         : None
*******************************************************************************/
void DMA1_Channel6_IRQHandler(void)
{
}

/*******************************************************************************
* Function Name  : DMA1_Channel7_IRQHandler
* Description    : This function handles DMA1 Channel 7 interrupt request.
* Input          : None
* Output         : None
* Return         : None
*******************************************************************************/
void DMA1_Channel7_IRQHandler(void)
{
}

/*******************************************************************************
* Function Name  : ADC1_2_IRQHandler
* Description    : This function handles ADC1 and ADC2 global interrupts requests.
* Input          : None
* Output         : None
* Return         : None
*******************************************************************************/
void ADC1_2_IRQHandler(void)
{
}

/*******************************************************************************
* Function Name  : USB_HP_CAN_TX_IRQHandler
* Description    : This function handles USB High Priority or CAN TX interrupts
*                  requests.
* Input          : None
* Output         : None
* Return         : None
*******************************************************************************/
void USB_HP_CAN_TX_IRQHandler(void)
{
}

/*******************************************************************************
* Function Name  : USB_LP_CAN_RX0_IRQHandler
* Description    : This function handles USB Low Priority or CAN RX0 interrupts
*                  requests.
* Input          : None
* Output         : None
* Return         : None
*******************************************************************************/
void USB_LP_CAN_RX0_IRQHandler(void)
{
}

/*******************************************************************************
* Function Name  : CAN_RX1_IRQHandler
* Description    : This function handles CAN RX1 interrupt request.
* Input          : None
* Output         : None
* Return         : None
*******************************************************************************/
void CAN_RX1_IRQHandler(void)
{
}

/*******************************************************************************
* Function Name  : CAN_SCE_IRQHandler
* Description    : This function handles CAN SCE interrupt request.
* Input          : None
* Output         : None
* Return         : None
*******************************************************************************/
void CAN_SCE_IRQHandler(void)
{
}

/*******************************************************************************
* Function Name  : EXTI9_5_IRQHandler
* Description    : This function handles External lines 9 to 5 interrupt request.
* Input          : None
* Output         : None
* Return         : None
*******************************************************************************/
void EXTI9_5_IRQHandler(void)
{
	EXTI_ClearITPendingBit(EXTI_Line5);
}

/*******************************************************************************
* Function Name  : TIM1_BRK_IRQHandler
* Description    : This function handles TIM1 Break interrupt request.
* Input          : None
* Output         : None
* Return         : None
*******************************************************************************/
void TIM1_BRK_IRQHandler(void)
{
}

/**********************************************************************************************************
* Function Name : TIM1_UP_IRQHandler
* Description   : This function is used for handling TIM1 overflow and update interrupt
* Arguments     : None
* Returns       : None
* Notes         : 	TIM1 Update interrupt
*					Type of priority: settable
*					Priority		: 32
*					Address			: 0x0000_00A4
*
* Version		Date d/m/y	    Programmer          Reason for Change
* 1.0.0		    13/08/2010      Stephen Serplus     Original Created
* 1.0.1			18/11/2010		Philip Gillespie	Added pre-compile
**********************************************************************************************************/
#ifdef	_TIMER_1_IRQ_EN
#warning TIM1_UP_IRQHandler is enabled
void TIM1_UP_IRQHandler(void)
{

}
#endif

/*******************************************************************************
* Function Name  : TIM1_TRG_COM_IRQHandler
* Description    : This function handles TIM1 Trigger and commutation interrupts
*                  requests.
* Input          : None
* Output         : None
* Return         : None
*******************************************************************************/
void TIM1_TRG_COM_IRQHandler(void)
{
}

/*******************************************************************************
* Function Name  : TIM1_CC_IRQHandler
* Description    : This function handles TIM1 capture compare interrupt request.
* Input          : None
* Output         : None
* Return         : None
*******************************************************************************/
void TIM1_CC_IRQHandler(void)
{
}



/**********************************************************************************************************
* Function Name : TIM2_IRQHandler
* Description   : This function is
* Arguments     : None
* Returns       : None
* Notes         : Type of priority : settable
				  Priority		   : 35
			      Address		   : 0x0000_00B0
*
*
* Version		Date d/m/y	    Programmer          Reason for Change
* 1.0.0		    18/11/2010      Philip Gillespie     Original Created
* 1.0.1			18/11/2010		Philip Gillespie	Added pre-compile
**********************************************************************************************************/
#ifdef _TIMER_2_IRQ_EN
#warning _TIMER_2_IRQ_EN is enabled
void TIM2_IRQHandler(void)
{
	TIM_ClearITPendingBit(TIM2, TIM_IT_Update);		/* Clear the TIM2 Update pending bit */
}
#endif

/**********************************************************************************************************
* Function Name : TIM3_IRQHandler
* Description   : This function is
* Arguments     : None
* Returns       : None
* Notes         : Type of priority : settable
*				  Priority		   : 36
*				  Address		   : 0x0000_00B4
*
*
* Version		Date d/m/y	    Programmer          Reason for Change
* 1.0.0		    18/11/2010      Philip Gillespie     Original Created
* 1.0.1			18/11/2010		Philip Gillespie	Added pre-compile
**********************************************************************************************************/
#ifdef _TIMER_3_IRQ_EN
#warning _TIMER_3_IRQ_EN is enabled
void TIM3_IRQHandler(void)
{
	TIM_ClearITPendingBit(TIM3, TIM_IT_Update);	/* Clear the TIM3 Update pending bit */
}
#endif


/**********************************************************************************************************
* Function Name : TIM4_IRQHandler
* Description   : This function is
* Arguments     : None
* Returns       : None
* Notes         : Type of priority : settable
*				  Priority		   : 37
*				  Address		   : 0x0000_00B8
*
*
* Version		Date d/m/y	    Programmer          Reason for Change
* 1.0.0		    18/11/2010      Philip Gillespie     Original Created
* 1.0.1			18/11/2010		Philip Gillespie	Added pre-compile
**********************************************************************************************************/
#ifdef _TIMER_4_IRQ_EN
#warning _TIMER_4_IRQ_EN is enabled
void TIM4_IRQHandler(void)
{
	TIM_ClearITPendingBit(TIM4, TIM_IT_Update);	/* Clear the TIM4 Update pending bit */
}
#endif

/*******************************************************************************
* Function Name  : I2C1_EV_IRQHandler
* Description    : This function handles I2C1 Event interrupt request.
* Input          : None
* Output         : None
* Return         : None
*******************************************************************************/
void I2C1_EV_IRQHandler(void)
{
}

/*******************************************************************************
* Function Name  : I2C1_ER_IRQHandler
* Description    : This function handles I2C1 Error interrupt request.
* Input          : None
* Output         : None
* Return         : None
*******************************************************************************/
void I2C1_ER_IRQHandler(void)
{
}

/*******************************************************************************
* Function Name  : I2C2_EV_IRQHandler
* Description    : This function handles I2C2 Event interrupt request.
* Input          : None
* Output         : None
* Return         : None
*******************************************************************************/
void I2C2_EV_IRQHandler(void)
{
}

/*******************************************************************************
* Function Name  : I2C2_ER_IRQHandler
* Description    : This function handles I2C2 Error interrupt request.
* Input          : None
* Output         : None
* Return         : None
*******************************************************************************/
void I2C2_ER_IRQHandler(void)
{
}

/*******************************************************************************
* Function Name  : SPI1_IRQHandler
* Description    : This function handles SPI1 global interrupt request.
* Input          : None
* Output         : None
* Return         : None
*******************************************************************************/
void SPI1_IRQHandler(void)
{
}

/*******************************************************************************
* Function Name  : SPI2_IRQHandler
* Description    : This function handles SPI2 global interrupt request.
* Input          : None
* Output         : None
* Return         : None
*******************************************************************************/
void SPI2_IRQHandler(void)
{
}

/**********************************************************************************************************
* Function Name : USART1_IRQHandler
* Description   : This function is used for handling UART1 interrupts
* Arguments     : None
* Returns       : None
* Notes         : 	RM0008 - Page 697
*					USART1 global interrupt
*					Type of priority: settable
*					Priority		: 44
*					Address			: 0x0000_00D4
*
* Version		Date d/m/y	    Programmer          Reason for Change
* 1.0.0		    13/08/2010      Stephen Serplus     Original Created
* 1.0.1			18/11/2010		Philip Gillespie	Added pre-compile
**********************************************************************************************************/
#if	(UART1_EN ==1)
#warning _USART_1_IRQ_EN is enabled
void USART1_IRQHandler(void)
{
	uart1_IRQ();
    return;
}
#endif

/**********************************************************************************************************
* Function Name : USART2_IRQHandler
* Description   : This function is used for handling UART2 interrupts
* Arguments     : None
* Returns       : None
* Notes         : 	RM0008 - Page 697
*					USART2 global interrupt
*					Type of priority: settable
*					Priority		: 45
*					Address			: 0x0000_00D8
*
* Version		Date d/m/y	    Programmer          Reason for Change
* 1.0.0		    13/08/2010      Stephen Serplus     Original Created
* 1.0.1			03/11/2010		Philip Gillespie	Added Flow Control
* 1.0.2			18/11/2010		Philip Gillespie	Added pre-compile
**********************************************************************************************************/
#if( UART2_EN == 1)
#warning _USART_2_IRQ_EN is enabled
void USART2_IRQHandler(void)
{
	uart2_IRQ();
    return;
}
#endif

/**********************************************************************************************************
* Function Name : USART3_IRQHandler
* Description   : This function is used for handling UART3 interrupts
* Arguments     : None
* Returns       : None
* Notes         : 	RM0008 - Page 697
*					USART2 global interrupt
*					Type of priority: settable
*					Priority		: 46
*					Address			: 0x0000_00DC
*
* Version		Date d/m/y	    Programmer          Reason for Change
* 1.0.0		    13/08/2010      Stephen Serplus     Original Created
* 1.0.1			18/11/2010		Philip Gillespie	Added pre-compile
**********************************************************************************************************/
#ifdef _USART_3_IRQ_EN
#warning _USART_3_IRQ_EN is enabled
void USART3_IRQHandler(void)
{
	uart3_IRQ();
    return;
}
#endif

/*******************************************************************************
* Function Name  : EXTI15_10_IRQHandler
* Description    : This function handles External lines 15 to 10 interrupt request.
* Input          : None
* Output         : None
* Return         : None
*******************************************************************************/
void EXTI15_10_IRQHandler(void)
{

}

/*******************************************************************************
* Function Name  : RTCAlarm_IRQHandler
* Description    : This function handles RTC Alarm interrupt request.
* Input          : None
* Output         : None
* Return         : None
*******************************************************************************/
void RTCAlarm_IRQHandler(void)
{
}

/*******************************************************************************
* Function Name  : USBWakeUp_IRQHandler
* Description    : This function handles USB WakeUp interrupt request.
* Input          : None
* Output         : None
* Return         : None
*******************************************************************************/
void USBWakeUp_IRQHandler(void)
{
}

/*******************************************************************************
* Function Name  : TIM8_BRK_IRQHandler
* Description    : This function handles TIM8 Break interrupt request.
* Input          : None
* Output         : None
* Return         : None
*******************************************************************************/
void TIM8_BRK_IRQHandler(void)
{
}

/*******************************************************************************
* Function Name  : TIM8_UP_IRQHandler
* Description    : This function handles TIM8 overflow and update interrupt
*                  request.
* Input          : None
* Output         : None
* Return         : None
*******************************************************************************/
void TIM8_UP_IRQHandler(void)
{
}

/*******************************************************************************
* Function Name  : TIM8_TRG_COM_IRQHandler
* Description    : This function handles TIM8 Trigger and commutation interrupts
*                  requests.
* Input          : None
* Output         : None
* Return         : None
*******************************************************************************/
void TIM8_TRG_COM_IRQHandler(void)
{
}

/*******************************************************************************
* Function Name  : TIM8_CC_IRQHandler
* Description    : This function handles TIM8 capture compare interrupt request.
* Input          : None
* Output         : None
* Return         : None
*******************************************************************************/
void TIM8_CC_IRQHandler(void)
{
}

/*******************************************************************************
* Function Name  : ADC3_IRQHandler
* Description    : This function handles ADC3 global interrupt request.
* Input          : None
* Output         : None
* Return         : None
*******************************************************************************/
void ADC3_IRQHandler(void)
{
}

/*******************************************************************************
* Function Name  : FSMC_IRQHandler
* Description    : This function handles FSMC global interrupt request.
* Input          : None
* Output         : None
* Return         : None
*******************************************************************************/
void FSMC_IRQHandler(void)
{
}

/*******************************************************************************
* Function Name  : SDIO_IRQHandler
* Description    : This function handles SDIO global interrupt request.
* Input          : None
* Output         : None
* Return         : None
*******************************************************************************/
void SDIO_IRQHandler(void)
{
}

/*******************************************************************************
* Function Name  : TIM5_IRQHandler
* Description    : This function handles TIM5 global interrupt request.
* Input          : None
* Output         : None
* Return         : None
*******************************************************************************/
void TIM5_IRQHandler(void)
{
}

/*******************************************************************************
* Function Name  : SPI3_IRQHandler
* Description    : This function handles SPI3 global interrupt request.
* Input          : None
* Output         : None
* Return         : None
*******************************************************************************/
void SPI3_IRQHandler(void)
{
}

/**********************************************************************************************************
* Function Name : UART4_IRQHandler
* Description   : This function is used for handling UART4 interrupts
* Arguments     : None
* Returns       : None
* Notes         :
*					USART4 global interrupt
*					Type of priority: settable
*					Priority		: 59
*					Address			: 0x0000_0110
*
* Version		Date d/m/y	    Programmer          Reason for Change
* 1.0.0		    18/11/2010      Philip Gillespie     Original Created
**********************************************************************************************************/
#ifdef _UART_4_IRQ_EN
#warning _UART_4_IRQ_EN is enabled
void UART4_IRQHandler(void)
{
	uart4_IRQ();
    return;
}
#endif

/**********************************************************************************************************
* Function Name : UART5_IRQHandler
* Description   : This function is used for handling UART5 interrupts
* Arguments     : None
* Returns       : None
* Notes         :
*					USART4 global interrupt
*					Type of priority: settable
*					Priority		: 60
*					Address			: 0x0000_0114
*
* Version		Date d/m/y	    Programmer          Reason for Change
* 1.0.0		    18/11/2010      Philip Gillespie     Original Created
**********************************************************************************************************/
#ifdef _UART_5_IRQ_EN
#warning _UART_5_IRQ_EN is enabled
void UART5_IRQHandler(void)
{
	uart5_IRQ();
    return;
}
#endif

/*******************************************************************************
* Function Name  : TIM6_IRQHandler
* Description    : This function handles TIM6 global interrupt request.
* Input          : None
* Output         : None
* Return         : None
*******************************************************************************/
void TIM6_IRQHandler(void)
{
}

/*******************************************************************************
* Function Name  : TIM7_IRQHandler
* Description    : This function handles TIM7 global interrupt request.
* Input          : None
* Output         : None
* Return         : None
*******************************************************************************/
void TIM7_IRQHandler(void)
{
}

/*******************************************************************************
* Function Name  : DMA2_Channel1_IRQHandler
* Description    : This function handles DMA2 Channel 1 interrupt request.
* Input          : None
* Output         : None
* Return         : None
*******************************************************************************/
void DMA2_Channel1_IRQHandler(void)
{
}

/*******************************************************************************
* Function Name  : DMA2_Channel2_IRQHandler
* Description    : This function handles DMA2 Channel 2 interrupt request.
* Input          : None
* Output         : None
* Return         : None
*******************************************************************************/
void DMA2_Channel2_IRQHandler(void)
{
}

/*******************************************************************************
* Function Name  : DMA2_Channel3_IRQHandler
* Description    : This function handles DMA2 Channel 3 interrupt request.
* Input          : None
* Output         : None
* Return         : None
*******************************************************************************/
void DMA2_Channel3_IRQHandler(void)
{
}

/*******************************************************************************
* Function Name  : DMA2_Channel4_5_IRQHandler
* Description    : This function handles DMA2 Channel 4 and DMA2 Channel 5
*                  interrupt request.
* Input          : None
* Output         : None
* Return         : None
*******************************************************************************/
void DMA2_Channel4_5_IRQHandler(void)
{
}


// **********************************************************************************************************
// **********************************************************************************************************
// end of file

