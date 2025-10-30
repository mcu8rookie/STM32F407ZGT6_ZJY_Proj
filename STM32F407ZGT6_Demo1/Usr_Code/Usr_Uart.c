#ifndef __USR_UART_C__
#define __USR_UART_C__

#include <stdint.h>
#include <stdio.h>

//#include "stm32l4xx_hal.h"
#include "stm32f4xx_hal.h"

#include "Usr_Config.h"
#include "Usr_Comm.h"

#include "usart.h"
#include "Usr_Uart.h"

uint8_t RxCh[1] = {0};
uint16_t RxLen = 1;

#define U1_TX_MAXLEN	128
volatile uint8_t U1_Tx_Buff[U1_TX_MAXLEN];
volatile uint8_t U1_Tx_Head;
volatile uint8_t U1_Tx_Tail;
volatile uint8_t U1_Tx_Len;

#define U1_RX_MAXLEN	128
volatile uint8_t U1_Rx_Buff[U1_RX_MAXLEN];
volatile uint8_t U1_Rx_Head;
volatile uint8_t U1_Rx_Tail;
volatile uint8_t U1_Rx_Len;



void Usr_Uart_Init(void)
{
	//U1_Tx_Buff[128];
	U1_Tx_Head = 0;
	U1_Tx_Tail = 0;
	U1_Tx_Len = 0;

	//U1_Rx_Buff[128];
	U1_Rx_Head = 0;
	U1_Rx_Tail = 0;
	U1_Rx_Len = 0;
	
	HAL_UART_Receive_IT(&huart1,RxCh,RxLen);
}

void Usr_Uart_Main(void)
{	
	#if 0
	if(Flg_EvtMs_1000 == 1)
	{
		Flg_EvtMs_1000 = 0;
		
		sprintf((char*)U1_Tx_Buff,"\nUart Counter, %d;",18);
		HAL_UART_Transmit_IT(&hlpuart1,U1_Tx_Buff,18);
	}
	#endif
	
	if(U1_Rx_Len>0)
	{
		uint8_t ch;
		
		ch = U1_Rx_Buff[U1_Rx_Tail];
		U1_Rx_Tail++;
		if(U1_Rx_Tail>=U1_RX_MAXLEN)
		{
			U1_Rx_Tail = 0;
		}
		U1_Rx_Len--;

		printf("%c",ch);
	}
}



/**
  * @brief  Rx Transfer completed callback.
  * @param  huart UART handle.
  * @retval None
  */
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
  /* Prevent unused argument(s) compilation warning */
  UNUSED(huart);

  /* NOTE : This function should not be modified, when the callback is needed,
            the HAL_UART_RxCpltCallback can be implemented in the user file.
   */

   if(huart == &huart1)
   {
		
		
		if(U1_Rx_Len<U1_RX_MAXLEN)
		{
			U1_Rx_Buff[U1_Rx_Head] = RxCh[0];
			
			U1_Rx_Head++;
			U1_Rx_Len++;
			
			if(U1_Rx_Head>=U1_RX_MAXLEN)
			{
				U1_Rx_Head = 0;
			}

			#if 0
			if(U1_Rx_Head == U1_Rx_Tail)
			{
				U1_Rx_Head--;
				U1_Rx_Len--;
			}
			#endif
		}
   }

   HAL_UART_Receive_IT(&huart1,RxCh,RxLen);
}



#if 1
#if 0
struct FILE
{
	int handle;
};

int fputc(int ch, FILE *f)
{
	HAL_UART_Transmit(&hlpuart1,(uint8_t*)&ch,1,0xFFFF);
	//HAL_UART_Transmit_IT(&hlpuart1,(uint8_t*)&ch,1);
	while(__HAL_UART_GET_FLAG(&hlpuart1,UART_FLAG_TC) == RESET){};
	return ch;
}

int fgetc(FILE *f)
{
	uint8_t ch = 0;
	HAL_UART_Receive(&hlpuart1,&ch,1,0xFF);
	while(__HAL_UART_GET_FLAG(&hlpuart1,UART_FLAG_RXNE) == RESET){};
	return ch;
}
#endif

#if 1
#include <stdio.h>

/* 告知连接器不从C库链接使用半主机的函数 */
#pragma import(__use_no_semihosting)

/* 定义 _sys_exit() 以避免使用半主机模式 */
void _sys_exit(int x)
{
    x = x;
}

/* 标准库需要的支持类型 */
struct __FILE
{
    int handle;
};

FILE __stdout;

/*  */
int fputc(int ch, FILE *stream)
#if 0
{
	/* 不同芯片的串口标志位不一定相同！ */
    while((USART1->SR & 0X40) == 0);
    /* 串口发送完成，将该字符发送 */
    USART1->DR = (uint8_t) ch;
    return ch;
}
#endif
#if 1
{
	HAL_UART_Transmit(&huart1,(uint8_t*)&ch,1,0xFFFF);
	//HAL_UART_Transmit_IT(&hlpuart1,(uint8_t*)&ch,1);
	while(__HAL_UART_GET_FLAG(&huart1,UART_FLAG_TC) == RESET){};
	return ch;
}

#endif

#endif

#endif


#endif

