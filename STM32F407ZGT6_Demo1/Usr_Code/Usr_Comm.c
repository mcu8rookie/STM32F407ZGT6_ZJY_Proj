#ifndef __USR_COMM_C__
#define __USR_COMM_C__


#include <stdint.h>

#include "Usr_Config.h"
#include "Usr_Comm.h"



volatile unsigned int delay_var1;

void delay1_ms(unsigned int arg1)
{
	while(arg1>0)
	{
		arg1--;
		
		delay_var1 = 1000000;
		
		while(delay_var1 > 0)
		{
			delay_var1--;
		}
	}
}

void delay1_us(unsigned int arg1)
{
	while(arg1>0)
	{
		arg1--;
		
		delay_var1 = 1000;
		
		while(delay_var1 > 0)
		{
			delay_var1--;
		}
	}
}


volatile uint32_t Usr_TickCounter0 = 0;
volatile uint8_t Usr_TickCounter1 = 0;
volatile uint8_t Usr_TickCounter2 = 0;
volatile uint8_t Usr_TickCounter3 = 0;
volatile uint8_t Usr_TickCounter4 = 0;

volatile uint8_t Usr_TickCounter5 = 0;



volatile uint8_t Flg_EvtMs_1 = 0;
volatile uint8_t Flg_EvtMs_10 = 0;
volatile uint8_t Flg_EvtMs_100 = 0;
volatile uint8_t Flg_EvtMs_1000 = 0;

volatile uint32_t DebugVar __attribute__((at(0x2000C2C4)));
volatile uint32_t *DebugPtr;


void Usr_TickHandler(void)
{
	Usr_TickCounter0++;
	Usr_TickCounter1++;
	
	Flg_EvtMs_1 = 1;
	
	
	#if(1)
	#include "lv_hal_tick.h"
	lv_tick_inc(1);
	#endif
	
	if(Usr_TickCounter1>=10)
	{
		Flg_EvtMs_10 = 1;
		Usr_TickCounter1 = 0;
		Usr_TickCounter2++;
		
		if(Usr_TickCounter2>=10)
		{
			Flg_EvtMs_100 = 1;
			Usr_TickCounter2 = 0;
			Usr_TickCounter3++;
			
			if(Usr_TickCounter3>=10)
			{
				Flg_EvtMs_1000 = 1;
				Usr_TickCounter3 = 0;
				Usr_TickCounter4++;
			}
		}
	}
}

void Usr_Delay_Ms(uint32_t ms)
{
	Flg_EvtMs_1 = 0;
	while(ms>0)
	{
		if(Flg_EvtMs_1==1)
		{
			ms--;
			//Flg_EvtMs_1 = 0;
		}
	}
	
}


#endif





