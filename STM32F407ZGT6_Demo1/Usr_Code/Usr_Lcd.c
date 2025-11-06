#ifndef __USR_LCD_C__
#define __USR_LCD_C__

#include <stdint.h>
#include <stdio.h>

#include "Usr_Config.h"
#include "Usr_Comm.h"


#if(defined(DEF_BOARD_TYPE)&&(DEF_BOARD_TYPE==BOARD_TYPE_ALI_DEVKIT))
#include "stm32l4xx_hal.h"
#include "pic.h"

#include "st7789.h"


#define DEF_SWSPI1_CLK_PORT		GPIOA
#define DEF_SWSPI1_CLK_PIN		GPIO_PIN_5

#define DEF_SWSPI1_MOSI_PORT	GPIOA
#define DEF_SWSPI1_MOSI_PIN		GPIO_PIN_7

#define DEF_SWSPI1_MISO_PORT			
#define DEF_SWSPI1_MISO_PIN		

#define DEF_SWSPI1_NS_PORT		GPIOA
#define DEF_SWSPI1_NS_PIN		GPIO_PIN_4

#define DEF_LCD_PWR_PORT	GPIOE
#define DEF_LCD_PWR_PIN		GPIO_PIN_7

#define DEF_LCD_RST_PORT	GPIOB
#define DEF_LCD_RST_PIN		GPIO_PIN_2

#define DEF_LCD_DC_PORT		GPIOA
#define DEF_LCD_DC_PIN		GPIO_PIN_6


void Usr_SwSpi_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStruct = {0};
	__HAL_RCC_GPIOA_CLK_ENABLE();
	__HAL_RCC_GPIOB_CLK_ENABLE();
	__HAL_RCC_GPIOE_CLK_ENABLE();

	HAL_GPIO_WritePin(DEF_LCD_PWR_PORT,DEF_LCD_PWR_PIN,GPIO_PIN_RESET);
	
	GPIO_InitStruct.Pin = DEF_LCD_PWR_PIN;
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Pull = GPIO_NOPULL;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
	HAL_GPIO_Init(DEF_LCD_PWR_PORT,&GPIO_InitStruct);

	HAL_GPIO_WritePin(DEF_LCD_RST_PORT,DEF_LCD_RST_PIN,GPIO_PIN_RESET);
	
	GPIO_InitStruct.Pin = DEF_LCD_RST_PIN;
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Pull = GPIO_NOPULL;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
	HAL_GPIO_Init(DEF_LCD_RST_PORT,&GPIO_InitStruct);

	HAL_GPIO_WritePin(DEF_LCD_DC_PORT,DEF_LCD_DC_PIN,GPIO_PIN_RESET);
	
	GPIO_InitStruct.Pin = DEF_LCD_DC_PIN;
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Pull = GPIO_NOPULL;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
	HAL_GPIO_Init(DEF_LCD_DC_PORT,&GPIO_InitStruct);

	HAL_GPIO_WritePin(DEF_SWSPI1_NS_PORT,DEF_SWSPI1_NS_PIN,GPIO_PIN_RESET);
	
	GPIO_InitStruct.Pin = DEF_SWSPI1_NS_PIN;
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Pull = GPIO_NOPULL;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
	HAL_GPIO_Init(DEF_SWSPI1_NS_PORT,&GPIO_InitStruct);

	HAL_GPIO_WritePin(DEF_SWSPI1_CLK_PORT,DEF_SWSPI1_CLK_PIN,GPIO_PIN_RESET);
	
	GPIO_InitStruct.Pin = DEF_SWSPI1_CLK_PIN;
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Pull = GPIO_NOPULL;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
	HAL_GPIO_Init(DEF_SWSPI1_CLK_PORT,&GPIO_InitStruct);

	HAL_GPIO_WritePin(DEF_SWSPI1_MOSI_PORT,DEF_SWSPI1_MOSI_PIN,GPIO_PIN_RESET);
	
	GPIO_InitStruct.Pin = DEF_SWSPI1_MOSI_PIN;
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Pull = GPIO_NOPULL;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
	HAL_GPIO_Init(DEF_SWSPI1_MOSI_PORT,&GPIO_InitStruct);

//	HAL_GPIO_WritePin(DEF_SWSPI1_MISO_PORT,DEF_SWSPI1_MISO_PIN,GPIO_PIN_RESET);
//	
//	GPIO_InitStruct.Pin = DEF_SWSPI1_MISO_PIN;
//	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
//	GPIO_InitStruct.Pull = GPIO_NOPULL;
//	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
//	HAL_GPIO_Init(DEF_SWSPI1_MISO_PORT,&GPIO_InitStruct);

	
}

uint8_t Usr_SwSpi_WriteData(uint8_t dat)
{
	
	return 0;
}

uint8_t Usr_SwSpi_ReadData(uint8_t *ptr)
{

	return 0;
}


#endif

#if(defined(DEF_BOARD_TYPE)&&(DEF_BOARD_TYPE==BOARD_TYPE_F407_ZJY))
#include "stm32f4xx_hal.h"
#include "Usr_ILI9341.h"

#endif





void Usr_Lcd_Init(void)
{
	LCD_Init();
	//LCD_Fill(0,0,LCD_W,LCD_H,WHITE);
	//LCD_Fill(0,0,LCD_W,LCD_H,RED);
	//LCD_Fill(0,0,LCD_W,LCD_H,BLUE);
	//LCD_Fill(0,0,LCD_W,LCD_H,BLACK);
	
	printf("\ninit finished!\n");

	
}

void Usr_Lcd_Main(void)
{
	#if 1
	static float t = 0.0f;
	
	//if(Flg_EvtMs_1000 == 1)
	{
		LCD_ShowFloatNum1(128,70,t,4,RED,WHITE,16);
		
		t += 0.11f;
		
		Flg_EvtMs_1000 = 0;
  	}
	#endif
}


#endif



