#ifndef __USR_LED_C__
#define __USR_LED_C__


//#include "stm32l4xx_hal.h"
#include "stm32f4xx_hal.h"

#include "Usr_Config.h"
#include "Usr_Comm.h"

#include "Usr_Led.h"


uint8_t Flg_Led_Time = 0;
uint16_t Led_TimeSlice = 0;

void Usr_Led_Init(void)
{
	uint8_t i;
	
	GPIO_InitTypeDef GPIO_InitStruct = {0};
	
	__HAL_RCC_GPIOB_CLK_ENABLE();
	__HAL_RCC_GPIOE_CLK_ENABLE();
	__HAL_RCC_GPIOD_CLK_ENABLE();
	
	HAL_GPIO_WritePin(DEF_LED1_PORT,DEF_LED1_PIN,GPIO_PIN_RESET);
	HAL_GPIO_WritePin(DEF_LED2_PORT,DEF_LED2_PIN,GPIO_PIN_RESET);
	
	#if(defined(DEF_BOARD_TYPE)&&(DEF_BOARD_TYPE==BOARD_TYPE_ALI_DEVKIT))
	HAL_GPIO_WritePin(DEF_LED3_PORT,DEF_LED3_PIN,GPIO_PIN_RESET);
	#endif
	
	GPIO_InitStruct.Pin = DEF_LED1_PIN;
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Pull = GPIO_NOPULL;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
	HAL_GPIO_Init(DEF_LED1_PORT,&GPIO_InitStruct);
	
	GPIO_InitStruct.Pin = DEF_LED2_PIN;
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Pull = GPIO_NOPULL;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
	HAL_GPIO_Init(DEF_LED2_PORT,&GPIO_InitStruct);
	
	#if(defined(DEF_BOARD_TYPE)&&(DEF_BOARD_TYPE==BOARD_TYPE_ALI_DEVKIT))
	GPIO_InitStruct.Pin = DEF_LED3_PIN;
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Pull = GPIO_NOPULL;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
	HAL_GPIO_Init(DEF_LED3_PORT,&GPIO_InitStruct);
	#endif
	
	HAL_GPIO_WritePin(DEF_LED1_PORT,DEF_LED1_PIN,GPIO_PIN_SET);
	HAL_GPIO_WritePin(DEF_LED2_PORT,DEF_LED2_PIN,GPIO_PIN_SET);
	
	#if(defined(DEF_BOARD_TYPE)&&(DEF_BOARD_TYPE==BOARD_TYPE_ALI_DEVKIT))
	HAL_GPIO_WritePin(DEF_LED3_PORT,DEF_LED3_PIN,GPIO_PIN_SET);
	#endif

	for(i=0;i<DEF_LED_NBRMAX;i++)
	{
		Usr_LedSt_Init(i);
	}
}
void Usr_Led_Main(void)
{
	uint8_t i;
	
	#if 0
	//delay1_ms(10);
	Usr_Delay_Ms(1000);
	
	HAL_GPIO_WritePin(DEF_LED1_PORT, DEF_LED1_PIN, GPIO_PIN_SET);
	HAL_GPIO_WritePin(DEF_LED2_PORT, DEF_LED2_PIN, GPIO_PIN_SET);
	HAL_GPIO_WritePin(DEF_LED3_PORT, DEF_LED3_PIN, GPIO_PIN_SET);
	
	//delay1_ms(10);
	Usr_Delay_Ms(1000);
	HAL_GPIO_WritePin(DEF_LED1_PORT, DEF_LED1_PIN, GPIO_PIN_RESET);
	HAL_GPIO_WritePin(DEF_LED2_PORT, DEF_LED2_PIN, GPIO_PIN_RESET);
	HAL_GPIO_WritePin(DEF_LED3_PORT, DEF_LED3_PIN, GPIO_PIN_RESET);
	#endif
	
	if(Flg_Led_Time == 1)
	{
		Flg_Led_Time = 0;
		
		for(i=0;i<DEF_LED_NBRMAX;i++)
		{
			LedSt[i].keeptime++;
			Usr_Led_Process(i);
		}
	}
}


#if 0
#define DEF_LED_MODE_CONST_OFF	0
#define DEF_LED_MODE_CONST_ON	1
#define DEF_LED_MODE_BLINK		2
#define DEF_LED_MODE_UPDATE		0x80

#define DEF_LED_NBRMAX			3

typedef struct STRUCT_LED_TAG
{
	uint8_t mode;
	uint8_t currstate;
	uint16_t keeptime;
	uint16_t on;
	uint16_t off;
}STRUCT_LED;
#endif

STRUCT_LED LedSt[DEF_LED_NBRMAX];

uint8_t Usr_Led_Set(uint8_t nbr,uint8_t arg)
{
	if(nbr<DEF_LED_NBRMAX)
	{
		if(nbr == 0)
		{
			if(arg == 1)
			{
				HAL_GPIO_WritePin(DEF_LED1_PORT, DEF_LED1_PIN, GPIO_PIN_RESET);
			}
			else
			{
				HAL_GPIO_WritePin(DEF_LED1_PORT, DEF_LED1_PIN, GPIO_PIN_SET);
			}
		}
		else if(nbr == 1)
		{
			if(arg == 1)
			{
				HAL_GPIO_WritePin(DEF_LED2_PORT, DEF_LED2_PIN, GPIO_PIN_RESET);
			}
			else
			{
				HAL_GPIO_WritePin(DEF_LED2_PORT, DEF_LED2_PIN, GPIO_PIN_SET);
			}
		}
		#if(defined(DEF_BOARD_TYPE)&&(DEF_BOARD_TYPE==BOARD_TYPE_ALI_DEVKIT))
		else if(nbr == 2)
		{
			if(arg == 1)
			{
				HAL_GPIO_WritePin(DEF_LED3_PORT, DEF_LED3_PIN, GPIO_PIN_RESET);
			}
			else
			{
				HAL_GPIO_WritePin(DEF_LED3_PORT, DEF_LED3_PIN, GPIO_PIN_SET);
			}
		}
		#endif
		else
		{
			
		}

		return arg;
	}
	else
	{
		return 0xFF;
	}
}

void Usr_LedSt_Init(uint8_t nbr)
{
	if(nbr<DEF_LED_NBRMAX)
	{
		LedSt[nbr].mode = DEF_LED_MODE_CONST_OFF|DEF_LED_MODE_UPDATE;
	}
}

void Usr_LedSt_Set(uint8_t nbr, uint8_t mode, uint16_t on, uint16_t off)
{
	if((nbr<DEF_LED_NBRMAX)&&(mode<=DEF_LED_MODE_BLINK))
	{
		LedSt[nbr].mode = mode|DEF_LED_MODE_UPDATE;
		LedSt[nbr].on = on;
		LedSt[nbr].off = off;
	}
}

void Usr_Led_Process(uint8_t nbr)
{
	uint8_t temp1;
	
	if(nbr<DEF_LED_NBRMAX)
	{
		temp1 = LedSt[nbr].mode;
		
		if(temp1>=0x80)
		{
			temp1 &= 0x7F;
			if(temp1 == DEF_LED_MODE_CONST_OFF)
			{
				LedSt[nbr].currstate = Usr_Led_Set(nbr, 0);
				LedSt[nbr].keeptime = 0;
			}
			else if(temp1 == DEF_LED_MODE_CONST_ON)
			{
				LedSt[nbr].currstate = Usr_Led_Set(nbr, 1);
				LedSt[nbr].keeptime = 0;
			}
			else if(temp1 == DEF_LED_MODE_REVERSAL)
			{
				if(LedSt[nbr].currstate == 1)
				{
					LedSt[nbr].currstate = Usr_Led_Set(nbr, 0);
					LedSt[nbr].keeptime = 0;
				}
				else
				{
					LedSt[nbr].currstate = Usr_Led_Set(nbr, 1);
					LedSt[nbr].keeptime = 0;
					
				}
			}
			else if(temp1 == DEF_LED_MODE_BLINK)
			{
				if(LedSt[nbr].currstate == 1)
				{
					LedSt[nbr].currstate = Usr_Led_Set(nbr, 0);
					LedSt[nbr].keeptime = 0;
				}
				else
				{
					LedSt[nbr].currstate = Usr_Led_Set(nbr, 1);
					LedSt[nbr].keeptime = 0;
				}
			}
			else
			{
				while(1);
			}
			
			LedSt[nbr].mode = temp1;
		}
		else
		{
			if(LedSt[nbr].mode == DEF_LED_MODE_BLINK)
			{
				if(LedSt[nbr].currstate == 0)
				{
					if(LedSt[nbr].keeptime>=LedSt[nbr].off)
					{
						LedSt[nbr].currstate = Usr_Led_Set(nbr, 1);
						LedSt[nbr].keeptime = 0;
					}
				}
				else if(LedSt[nbr].currstate == 1)
				{
					if(LedSt[nbr].keeptime>=LedSt[nbr].on)
					{
						LedSt[nbr].currstate = Usr_Led_Set(nbr, 0);
						LedSt[nbr].keeptime = 0;
					}
				}
				else
				{
					while(1);
				}
			}
		}
	}
}

#endif






