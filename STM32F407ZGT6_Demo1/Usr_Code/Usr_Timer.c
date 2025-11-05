#ifndef __USR_TIMER_C__
#define __USR_TIMER_C__


#include <stdint.h>

//#include "stm32l4xx_hal.h"
#include "stm32f4xx_hal.h"


#include "Usr_Config.h"
#include "Usr_Comm.h"
#include "Usr_Led.h"
#include "tim.h"


volatile uint32_t Usr_TimCnt1;

void Usr_Timer_Init(void)
{
	Usr_TimCnt1 = 0;
	
	HAL_TIM_Base_Start_IT(&htim6);
}

void Usr_Timer_Main(void)
{
	if(Usr_TimCnt1>=10000)
	{
		Usr_TimCnt1 = 0;

		#if 0
		HAL_GPIO_TogglePin(DEF_LED1_PORT, DEF_LED1_PIN);
		HAL_GPIO_TogglePin(DEF_LED2_PORT, DEF_LED2_PIN);
		HAL_GPIO_TogglePin(DEF_LED3_PORT, DEF_LED3_PIN);
		#endif
	}
}

void Usr_Timer_IntHandler(void)
{
	Usr_TimCnt1++;
	
	Flg_Led_Time = 1;
	Led_TimeSlice++;
	
	
	#if(0) // defined(DEF_OS_TYPE)&&(DEF_OS_TYPE==OS_TYPE_NONE))
	#include "Usr_Config.h"
	#include "Usr_Comm.h"
	Usr_TickHandler();
	#endif
	
	#if(defined(DEF_OS_TYPE)&&(DEF_OS_TYPE==OS_TYPE_THREADX))
	Usr_TickHandler();
	#endif

}



#endif



