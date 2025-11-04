#ifndef __USR_MAIN_C__
#define __USR_MAIN_C__

#include <stdint.h>
#include <stdio.h>

#include "Usr_Config.h"
#include "Usr_Comm.h"
#include "Usr_Led.h"
#include "Usr_Key.h"
#include "Usr_Uart.h"
#include "Usr_Timer.h"

#if(defined(DEF_OS_TYPE)&&(DEF_OS_TYPE==OS_TYPE_FREERTOS))
	
#include "Usr_Task.h"
	
#endif

#if(defined(DEF_OS_TYPE)&&(DEF_OS_TYPE==OS_TYPE_THREADX))

#include "Usr_Task.h"

#endif

void Usr_InitSetup(void)
{
	
	#if(defined(DEF_OS_TYPE)&&(DEF_OS_TYPE==OS_TYPE_NONE))
	
	Usr_Led_Init();
	Usr_Key_Init();
	Usr_Uart_Init();
	Usr_Timer_Init();
	//Usr_Lcd_Init();
	//Usr_Lvgl_Init();
	
	printf("\nBoard Name: STM32F407ZGT6_ZJY.\n");
	
	#endif
	
	
	#if(defined(DEF_OS_TYPE)&&(DEF_OS_TYPE==OS_TYPE_FREERTOS))
	
	Usr_Task_Init();
	
	#endif
	
	#if(defined(DEF_OS_TYPE)&&(DEF_OS_TYPE==OS_TYPE_THREADX))
	
	Usr_Task_Init();
	
	#endif
}


void Usr_MainLoop(void)
{
	
	#if(defined(DEF_OS_TYPE)&&(DEF_OS_TYPE==OS_TYPE_NONE))
	
	static uint8_t RunCnt = 0;
	
	if(Flg_EvtMs_1 == 1)
	{
		RunCnt++;
		Usr_Led_Main();
		Usr_Key_Main();
		Usr_Uart_Main();
		Usr_Timer_Main();
		//Usr_Lcd_Main();
		
		Flg_EvtMs_1 = 0;
		
		if(RunCnt>=5)
		{
			//Usr_Lvgl_Main();
			RunCnt = 0;
		}
	}

	#endif

	
	#if(defined(DEF_OS_TYPE)&&(DEF_OS_TYPE==OS_TYPE_FREERTOS))
	
	#endif

	#if(defined(DEF_OS_TYPE)&&(DEF_OS_TYPE==OS_TYPE_THREADX))
	
	#endif
}



#endif




