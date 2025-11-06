#ifndef __USR_APPTASK_C__
#define __USR_APPTASK_C__

#include <stdint.h>
#include <stdio.h>


#include "Usr_Config.h"
#include "Usr_Comm.h"
#include "Usr_Led.h"
#include "Usr_Key.h"
#include "Usr_Uart.h"
#include "Usr_Timer.h"

#include "Usr_Task.h"
//#include "Usr_I2C.h"
#include "Usr_ILI9341.h"
#include "Usr_AppTask.h"
#include "gui.h"

#include "lvgl.h"

#if(defined(DEF_OS_TYPE)&&(DEF_OS_TYPE==OS_TYPE_NONE))

#endif

#if(defined(DEF_OS_TYPE)&&(DEF_OS_TYPE==OS_TYPE_FREERTOS))

#include "FreeRTOSConfig.h"
#include "FreeRTOS.h"
#include "task.h"

#include "event_groups.h"

#include "st7789.h"

//#include "pic.h"

#include "Usr_AppTask.h"
#include "Usr_LvglTask.h"

#include "Usr_Lcd.h"

uint8_t TaskNbr = 0;

#if 1
// About Task1, Begin;
#define 	TASK1_NAME	"TASK1_NAME"
#define 	TASK1_STACK_SIZE	(512)
uint8_t 	*Task1_Para_Ptr = NULL;
#define 	TASK1_PRIORITY	(10)
StackType_t	Task1_Stack[TASK1_STACK_SIZE];
TaskHandle_t	Task1_TaskHandle = NULL;
StaticTask_t	Task1_StaticTCB;

uint32_t Task1_RunCnt = 0;



EventGroupHandle_t GroupHandle_Task_Ints_To_Task_Lcd = NULL;
StaticEventGroup_t GroupStatic_Task_Ints_To_Task_Lcd;


void Usr_EventGroups_Init(void)
{
	GroupHandle_Task_Ints_To_Task_Lcd = xEventGroupCreateStatic(&GroupStatic_Task_Ints_To_Task_Lcd);
	
	if(GroupHandle_Task_Ints_To_Task_Lcd == NULL)
	{
		printf("\nError:xEventGroupCreateStatic() return NULL.");	
	}
	else
	{
		printf("\nUsr_EventGroups_Init() running.");	
	}
}

void Usr_Task1_Func(void *ptr)
{
	EventBits_t Task1_EvtBits;
	
	ptr = ptr;
	
	printf("\nTask1 Startup.");	
	
	while(1)
	{
		Task1_RunCnt++;
		
		printf("\nTask1 RunCnt,%d,",Task1_RunCnt);
		
		Task1_EvtBits = xEventGroupSetBits(GroupHandle_Task_Ints_To_Task_Lcd, DEF_EVTFLG_TASK1);
		printf("\tSet_EvtBits,0x%08X, TimeCnt,%d,",Task1_EvtBits,Usr_TickCounter0);
		
		vTaskDelay(1000);
	}
}
uint8_t Usr_Create_Task1(void)
{
	// Create Task1;
	Task1_TaskHandle = NULL;
	Task1_TaskHandle = xTaskCreateStatic(
		Usr_Task1_Func,
		TASK1_NAME,
		TASK1_STACK_SIZE,
		Task1_Para_Ptr,
		TASK1_PRIORITY,
		Task1_Stack,
		&Task1_StaticTCB
		);
	
	printf("\nUsr_Create_Task1().");
	
	if(Task1_TaskHandle != NULL)
	{
		TaskNbr++;
		printf("\tOK.  TaskNbr, %d.",TaskNbr);
	}
	else
	{
		printf("\tNG.  TaskNbr, %d.",TaskNbr);
	}
	
	return TaskNbr;
}

// About Task1, End;
#endif

#if 1
// About Task2, Begin;
#define 	TASK2_NAME	"TASK2_NAME"
#define 	TASK2_STACK_SIZE	(512)
uint8_t 	*Task2_Para_Ptr	= NULL;
#define		TASK2_PROORITY	(10)
StackType_t 	Task2_Stack[TASK2_STACK_SIZE];
TaskHandle_t	Task2_TaskHanle = NULL;
StaticTask_t	Task2_StaticTCB;

uint32_t Task2_RunCnt = 0;

void Usr_Task2_Func(void *ptr)
{
	EventBits_t Task2_EvtBits;
	
	ptr = ptr;
	 
	printf("\nTask2 Startup. ");
	
	while(1)
	{
		Task2_RunCnt++;
		printf("\nTask2 RunCnt,%d,",Task2_RunCnt);
		
		Task2_EvtBits = xEventGroupSetBits(GroupHandle_Task_Ints_To_Task_Lcd, DEF_EVTFLG_TASK2);
		printf("\tSet_EvtBits,0x%08X, TimeCnt, %d,",Task2_EvtBits,Usr_TickCounter0);
		
		vTaskDelay(2000);
	}
}

uint8_t Usr_Create_Task2(void)
{
	// Create Task2;
	Task2_TaskHanle = NULL;
	Task2_TaskHanle = xTaskCreateStatic(
		Usr_Task2_Func,
		TASK2_NAME,
		TASK2_STACK_SIZE,
		Task2_Para_Ptr,
		TASK2_PROORITY,
		Task2_Stack,
		&Task2_StaticTCB
	);
	
	printf("\nUsr_Create_Task2().");
	
	if(Task2_TaskHanle != NULL)
	{
		TaskNbr++;
		printf("\tOK.  TaskNbr, %d.",TaskNbr);
	}
	else
	{
		printf("\tNG.  TaskNbr, %d.",TaskNbr);
	}
	
	return TaskNbr;
}
// About Task2, End;
#endif

#if 1
// About Task3, Begin;
#define 	TASK3_NAME	"TASK3_NAME"
#define 	TASK3_STACK_SIZE	(512)
uint8_t 	*Task3_Para_Ptr	= NULL;
#define		TASK3_PROORITY	(10)
StackType_t 	Task3_Stack[TASK3_STACK_SIZE];
TaskHandle_t	Task3_TaskHanle = NULL;
StaticTask_t	Task3_StaticTCB;

uint32_t Task3_RunCnt = 0;

void Usr_Task3_Func(void *ptr)
{	
	EventBits_t Task3_EvtBits;
	
	ptr = ptr;
	
	printf("\nTask3 Startup. ");
	
	while(1)
	{
		Task3_RunCnt++;
		printf("\nTask3 RunCnt,%d,",Task3_RunCnt);
		
		Task3_EvtBits = xEventGroupSetBits(GroupHandle_Task_Ints_To_Task_Lcd, DEF_EVTFLG_TASK3);
		printf("\tSet_EvtBits,0x%08X, TimeCnt, %d,",Task3_EvtBits,Usr_TickCounter0);
		
		vTaskDelay(4000);
	}
}

uint8_t Usr_Create_Task3(void)
{	
	// Create Task2;
	Task3_TaskHanle = NULL;
	Task3_TaskHanle = xTaskCreateStatic(
		Usr_Task3_Func,
		TASK3_NAME,
		TASK3_STACK_SIZE,
		Task3_Para_Ptr,
		TASK3_PROORITY,
		Task3_Stack,
		&Task3_StaticTCB
	);

	printf("\nUsr_Create_Task3().");
	
	if(Task3_TaskHanle != NULL)
	{
		TaskNbr++;
		printf("\tOK.  TaskNbr, %d.",TaskNbr);
	}
	else
	{
		printf("\tNG.  TaskNbr, %d.",TaskNbr);
	}

	return TaskNbr;
}
// About Task3, End;
#endif

#if 1
// About TaskLed, Begin;
#define 	TASK_LED_NAME	"TASK_LED_NAME"
#define 	TASK_LED_STACK_SIZE	(512)
uint8_t 	*Task_Led_Para_Ptr	= NULL;
#define		TASK_LED_PROORITY	(10)
StackType_t 	Task_Led_Stack[TASK_LED_STACK_SIZE];
TaskHandle_t	Task_Led_TaskHanle = NULL;
StaticTask_t	Task_Led_StaticTCB;

uint32_t Task_Led_RunCnt = 0;

void Usr_Task_Led_Func(void *ptr)
{	
	uint8_t i = 0;
	
	ptr = ptr;
	
	printf("\nTask_Led Startup. ");
	
	Usr_Led_Init();
	
	Usr_Key_Init();
	
	while(1)
	{
		// printf("\nTask_Led RunCnt,%d,",Task_Led_RunCnt);
		Task_Led_RunCnt++;
		
		#if(1) // Led process;
		for(i=0;i<DEF_LED_NBRMAX;i++)
		{
			LedSt[i].keeptime++;
			Usr_Led_Process(i);
		}
		#endif
		
		Usr_Key_Proc1();
		
		vTaskDelay(10);
	}
}

uint8_t Usr_Create_Task_Led(void)
{	
	// Create Task_Led;
	Task_Led_TaskHanle = NULL;
	Task_Led_TaskHanle = xTaskCreateStatic(
		Usr_Task_Led_Func,
		TASK_LED_NAME,
		TASK_LED_STACK_SIZE,
		Task_Led_Para_Ptr,
		TASK_LED_PROORITY,
		Task_Led_Stack,
		&Task_Led_StaticTCB
	);

	printf("\nUsr_Create_Task_Led().");
	
	if(Task_Led_TaskHanle != NULL)
	{
		TaskNbr++;
		printf("\tOK.  TaskNbr, %d.",TaskNbr);
	}
	else
	{
		printf("\tNG.  TaskNbr, %d.",TaskNbr);
	}

	return TaskNbr;
}
// About TaskLed, End;
#endif

#if 1
// About TaskKey, Begin;
#define 	TASK_KEY_NAME	"TASK_KEY_NAME"
#define 	TASK_KEY_STACK_SIZE	(512)
uint8_t 	*Task_Key_Para_Ptr	= NULL;
#define		TASK_KEY_PROORITY	(10)
StackType_t 	Task_Key_Stack[TASK_LED_STACK_SIZE];
TaskHandle_t	Task_Key_TaskHanle = NULL;
StaticTask_t	Task_Key_StaticTCB;

uint32_t Task_Key_RunCnt=0;

void Usr_Task_Key_Func(void *ptr)
{	
	EventBits_t Task_Key_EvtBits;
	
	ptr = ptr;
	
	printf("\nTask_Key Startup. ");
	
	LCD_ShowString(150,80,"T  Key",RED,WHITE,16,0);
	
	while(1)
	{
		Task_Key_RunCnt++;
		printf("\nTask_Key RunCnt,%d,",Task_Key_RunCnt);
		
		Task_Key_EvtBits = xEventGroupSetBits(GroupHandle_Task_Ints_To_Task_Lcd, DEF_EVTFLG_KEY);
		printf("\tSet_EvtBits,0x%08X, TimeCnt, %d,",Task_Key_EvtBits,Usr_TickCounter0);
		
		vTaskDelay(8000);
	}
}

uint8_t Usr_Create_Task_Key(void)
{	
	// Create Task_Key;
	Task_Key_TaskHanle = NULL;
	Task_Key_TaskHanle = xTaskCreateStatic(
		Usr_Task_Key_Func,
		TASK_KEY_NAME,
		TASK_KEY_STACK_SIZE,
		Task_Key_Para_Ptr,
		TASK_KEY_PROORITY,
		Task_Key_Stack,
		&Task_Key_StaticTCB
	);

	printf("\nUsr_Create_Task_Key().");
	
	if(Task_Key_TaskHanle != NULL)
	{
		TaskNbr++;
		printf("\tOK.  TaskNbr, %d.",TaskNbr);
	}
	else
	{
		printf("\tNG.  TaskNbr, %d.",TaskNbr);
	}
	
	return TaskNbr;
}
// About TaskLed, End;
#endif

#if 1
// About TaskLcd, Begin;
#define 	TASK_LCD_NAME	"TASK_KEY_NAME"
#define 	TASK_LCD_STACK_SIZE	(512)
uint8_t 	*Task_Lcd_Para_Ptr	= NULL;
#define		TASK_LCD_PROORITY	(9)
StackType_t 	Task_Lcd_Stack[TASK_LCD_STACK_SIZE];
TaskHandle_t	Task_Lcd_TaskHanle = NULL;
StaticTask_t	Task_Lcd_StaticTCB;

extern uint8_t gImage_1[];

#define DEF_TASK1_LCD_FUNC	1
#define DEF_TASK2_LCD_FUNC	1
#define DEF_TASK3_LCD_FUNC	1
#define DEF_TASK4_LCD_FUNC	1
#define DEF_TASK5_LCD_FUNC	1
#define DEF_TASK6_LCD_FUNC	1

#define DEF_TASK7_LCD_FUNC	1

uint32_t Task_Lcd_RunCnt = 0;

void Usr_Task_Lcd_Func(void *ptr)
{	
	EventBits_t Task_Lcd_EvtBits;
	EventBits_t Task_Lcd_EvtBits_Bak = 0xFF;
	
	ptr = ptr;
	
	printf("\nTask_Lcd Startup. ");
	
	Usr_Lcd_Init();
	
	#if(DEF_TASK1_LCD_FUNC==1)
	LCD_ShowString(0,0,__DATE__,RED,WHITE,16,0);
	LCD_ShowString(90,0,__TIME__,RED,WHITE,16,0);
	#endif
	
	#if(DEF_TASK2_LCD_FUNC == 1)
	LCD_ShowString(0,20,"Task 2",RED,WHITE,16,0);
	#endif
	
	#if(DEF_TASK3_LCD_FUNC==1)
	LCD_ShowString(0,40,"Task 3",RED,WHITE,16,0);
	#endif
	
	#if(DEF_TASK4_LCD_FUNC==1)
	LCD_ShowString(0,60,"T  Led",RED,WHITE,16,0);
	#endif
	
	
	#if(DEF_TASK5_LCD_FUNC==1)
	LCD_ShowString(0,80,"T  Key",RED,WHITE,16,0);
	#endif
	
	#if(DEF_TASK6_LCD_FUNC==1)
	LCD_ShowString(0,100,"T  Lcd",RED,WHITE,16,0);
	#endif
	
	#if(DEF_TASK7_LCD_FUNC==1)
	LCD_ShowString(0,120,"T LVGL",RED,WHITE,16,0);
	#endif
	
	while(1)
	{
		Task_Lcd_RunCnt++;
		
		printf("\nTask_Lcd_RunCnt, %d",Task_Lcd_RunCnt);
		
		//Task_Lcd_EvtBits = xEventGroupGetBits(GroupHandle_Task_Ints_To_Task_Lcd);
		Task_Lcd_EvtBits = xEventGroupWaitBits( GroupHandle_Task_Ints_To_Task_Lcd,
                                     0x97,
                                     pdTRUE,
                                     pdFALSE,
                                     portMAX_DELAY );
		

		if(Task_Lcd_EvtBits_Bak != Task_Lcd_EvtBits)
		{
			printf("\tGet_EvtBits,0x%08X, TickCnt, %d",Task_Lcd_EvtBits,Usr_TickCounter0);
			Task_Lcd_EvtBits_Bak = Task_Lcd_EvtBits;
		}
		
		//xEventGroupClearBits(GroupHandle_Task_Ints_To_Task_Lcd,Task_Lcd_EvtBits);
		
		#if(DEF_TASK1_LCD_FUNC==1)
		if((Task_Lcd_EvtBits&DEF_EVTFLG_TASK1)!=0)
		{
			LCD_ShowIntNum(160,0,Task1_RunCnt,4,RED,WHITE,16);
			
			Task_Lcd_EvtBits &= ~(DEF_EVTFLG_TASK1);
		}
		#endif
		
		#if(DEF_TASK2_LCD_FUNC == 1)
		if((Task_Lcd_EvtBits&DEF_EVTFLG_TASK2)!=0)
		{
			LCD_ShowIntNum(100,20,Task2_RunCnt,4,RED,WHITE,16);

			Task_Lcd_EvtBits &= ~(DEF_EVTFLG_TASK2);
		}
		#endif
		
		#if(DEF_TASK3_LCD_FUNC==1)
		if((Task_Lcd_EvtBits&DEF_EVTFLG_TASK3)!=0)
		{
			LCD_ShowIntNum(100,40,Task3_RunCnt,4,RED,WHITE,16);
			
			Task_Lcd_EvtBits &= ~(DEF_EVTFLG_TASK3);
		}
		#endif
		
		#if(DEF_TASK4_LCD_FUNC==1)
		//LCD_ShowIntNum(100,60,Task_Led_RunCnt,4,RED,WHITE,16);
		#endif
		
		#if(DEF_TASK5_LCD_FUNC==1)
		if((Task_Lcd_EvtBits&DEF_EVTFLG_KEY)!=0)
		{
			LCD_ShowIntNum(100,80,Task_Key_RunCnt,4,RED,WHITE,16);
			Task_Lcd_EvtBits &= ~(DEF_EVTFLG_KEY);
		}
		#endif
		
		#if(DEF_TASK6_LCD_FUNC==1)
		LCD_ShowIntNum(100,100,Task_Lcd_RunCnt,4,RED,WHITE,16);
		#endif
		
		#if(DEF_TASK7_LCD_FUNC==1)
		if((Task_Lcd_EvtBits&DEF_EVTFLG_LVGL)!=0)
		{
			LCD_ShowIntNum(100,120,Task_Lvgl_RunCnt,4,RED,WHITE,16);
			Task_Lcd_EvtBits &= ~(DEF_EVTFLG_LVGL);
		}
		#endif
		
		#if 0
		if(Task_Lcd_RunCnt%4 == 0)
		{
			LCD_Fill(40,120,80,120+40,BLACK);
		}
		if(Task_Lcd_RunCnt%4 == 1)
		{
			LCD_ShowPicture(0,120,40,40,gImage_1);
		}
		if(Task_Lcd_RunCnt%4 == 2)
		{
			LCD_Fill(0,120,40,120+40,BLACK);

		}
		if(Task_Lcd_RunCnt%4 == 3)
		{
			LCD_ShowPicture(40,120,40,40,gImage_1);
		}
		#endif
		#if 0
		if(TaskRunCnt%2 == 0)
		{
			LCD_Fill(40,120,80,120+40,BLACK);
			LCD_ShowPicture(0,120,40,40,gImage_1);
		}
		else
		{
			LCD_Fill(0,120,40,120+40,BLACK);
			LCD_ShowPicture(40,120,40,40,gImage_1);
		}
		#endif
		
		//vTaskDelay(10);
	}
}

uint8_t Usr_Create_Task_Lcd(void)
{
	// Create Task_Lcd;
	Task_Lcd_TaskHanle = NULL;
	Task_Lcd_TaskHanle = xTaskCreateStatic(
		Usr_Task_Lcd_Func,
		TASK_LCD_NAME,
		TASK_LCD_STACK_SIZE,
		Task_Lcd_Para_Ptr,
		TASK_LCD_PROORITY,
		Task_Lcd_Stack,
		&Task_Lcd_StaticTCB
	);
	
	printf("\nUsr_Create_Task_Lcd().");
	
	if(Task_Lcd_TaskHanle != NULL)
	{
		TaskNbr++;
		printf("\tOK.  TaskNbr, %d.",TaskNbr);
	}
	else
	{
		printf("\tNG.  TaskNbr, %d.",TaskNbr);
	}
	
	return TaskNbr;
}
// About TaskLed, End;
#endif
#endif





#if 0 //(defined(DEF_OS_TYPE)&&(DEF_OS_TYPE==OS_TYPE_THREADX))
#include <stdbool.h>
#include "stm32f4xx_hal.h"

#include "tx_api.h"
#include "tx_timer.h"

/* 
********************************************************************************************************* 
*                                 任务优先级，数值越小优先级越高 
********************************************************************************************************* 
*/ 
#define  APP_CFG_TASK_START_PRIO                          2u 
#define  APP_CFG_TASK_MsgPro_PRIO                         3u 
#define  APP_CFG_TASK_USER_IF_PRIO                        4u 
#define  APP_CFG_TASK_COM_PRIO                            5u 
#define  APP_CFG_TASK_STAT_PRIO                           30u 
#define  APP_CFG_TASK_IDLE_PRIO                           31u 
 
 
/* 
********************************************************************************************************* 
*                                    任务栈大小，单位字节 
********************************************************************************************************* 
*/ 
#define  APP_CFG_TASK_START_STK_SIZE                    4096u 
#define  APP_CFG_TASK_MsgPro_STK_SIZE                   4096u 
#define  APP_CFG_TASK_COM_STK_SIZE                      4096u 
#define  APP_CFG_TASK_USER_IF_STK_SIZE                  4096u 
#define  APP_CFG_TASK_IDLE_STK_SIZE                   1024u 
#define  APP_CFG_TASK_STAT_STK_SIZE                   1024u 
 
/* 
********************************************************************************************************* 
*                                       静态全局变量 
********************************************************************************************************* 
*/                                                         
static  TX_THREAD   AppTaskStartTCB; 
static  uint64_t    AppTaskStartStk[APP_CFG_TASK_START_STK_SIZE/8]; 
 
static  TX_THREAD   AppTaskMsgProTCB; 
static  uint64_t    AppTaskMsgProStk[APP_CFG_TASK_MsgPro_STK_SIZE/8]; 
 
static  TX_THREAD   AppTaskCOMTCB; 
static  uint64_t    AppTaskCOMStk[APP_CFG_TASK_COM_STK_SIZE/8]; 
 
static  TX_THREAD   AppTaskUserIFTCB; 
static  uint64_t    AppTaskUserIFStk[APP_CFG_TASK_USER_IF_STK_SIZE/8]; 
 
static  TX_THREAD   AppTaskIdleTCB; 
static  uint64_t    AppTaskIdleStk[APP_CFG_TASK_IDLE_STK_SIZE/8]; 
 
static  TX_THREAD   AppTaskStatTCB; 
static  uint64_t    AppTaskStatStk[APP_CFG_TASK_STAT_STK_SIZE/8]; 


/*
*********************************************************************************************************
*                                      º¯ÊýÉùÃ÷
*********************************************************************************************************
*/
static  void  AppTaskStart          (ULONG thread_input);
static  void  AppTaskMsgPro         (ULONG thread_input);
static  void  AppTaskUserIF         (ULONG thread_input);
static  void  AppTaskCOM			(ULONG thread_input);
static  void  AppTaskIDLE			(ULONG thread_input);
//static  void  AppTaskStat			(ULONG thread_input);
static  void  App_Printf (const char *fmt, ...);
static  void  AppTaskCreate         (void);
static  void  DispTaskInfo          (void);
static  void  AppObjCreate          (void);
static  void  OSStatInit (void);

/*
*******************************************************************************************************
*                               ±äÁ¿
*******************************************************************************************************
*/
static  TX_MUTEX   AppPrintfSemp;	/* ÓÃÓÚprintf»¥³â */


/* Í³¼ÆÈÎÎñÊ¹ÓÃ */
__IO uint8_t   OSStatRdy;        /* Í³¼ÆÈÎÎñ¾ÍÐ÷±êÖ¾ */
__IO uint32_t  OSIdleCtr;        /* ¿ÕÏÐÈÎÎñ¼ÆÊý */
__IO float     OSCPUUsage;       /* CPU°Ù·Ö±È */
uint32_t       OSIdleCtrMax;     /* 1ÃëÄÚ×î´óµÄ¿ÕÏÐ¼ÆÊý */
uint32_t       OSIdleCtrRun;     /* 1ÃëÄÚ¿ÕÏÐÈÎÎñµ±Ç°¼ÆÊý */

#if 1
/* 
********************************************************************************************************* 
* 
函 数 名: AppTaskStatistic 
* 
功能说明: 统计任务，用于实现CPU利用率的统计。为了测试更加准确，可以开启注释调用的全局中断开关 
* 
形    参: thread_input 创建该任务时传递的形参  
* 
返 回 值: 无 
*   
优 先 级: 30 
********************************************************************************************************* 
*/ 
void  OSStatInit (void) 
{ 
	OSStatRdy = false; 
	tx_thread_sleep(2u);        
	/* 时钟同步 */ 
	//__disable_irq(); 
	OSIdleCtr = 0uL;
	/* 清空闲计数 */ 
	//__enable_irq(); 
	tx_thread_sleep(100);       
	/* 统计100ms内，最大空闲计数 */ 
	//__disable_irq(); 
	OSIdleCtrMax = OSIdleCtr;   /* 保存最大空闲计数 */ 
	
    OSStatRdy    = true; 
 	//__enable_irq(); 
} 

/* 
********************************************************************************************************* 
* 函 数 名: AppTaskStart 
* 功能说明: 启动任务。 
* 形    参: thread_input 是在创建该任务时传递的形参 
* 返 回 值: 无 
 优 先 级: 2 
********************************************************************************************************* 
*/ 
static  void  AppTaskStart (ULONG thread_input) 
{ 
	(void)thread_input; 
 	
 	/* 先挂起定时器组 */ 
	#ifndef TX_NO_TIMER 
 	tx_thread_suspend(&_tx_timer_thread); 
	#endif 
  	
 	/* 优先执行任务统计 */ 
 	OSStatInit(); 
 	
 	/* 恢复定时器组 */ 
	#ifndef TX_NO_TIMER 
 	tx_thread_resume(&_tx_timer_thread); 
	#endif  
	
 	/* 内核开启后，恢复HAL里的时间基准 */ 
    HAL_ResumeTick(); 
  	
    /* 外设初始化 */ 
    //bsp_Init(); 
  	
 	/* 创建任务 */ 
    AppTaskCreate();  
 	
 	/* 创建任务间通信机制 */ 
 	AppObjCreate();  
 	
    while (1) 
 	{   
  		/* 需要周期性处理的程序，对应裸机工程调用的SysTick_ISR */ 
        //bsp_ProPer1ms(); 
        tx_thread_sleep(1); 
    } 
} 


/*
*********************************************************************************************************
*	º¯ Êý Ãû: AppTaskMsgPro
*	¹¦ÄÜËµÃ÷: ÏûÏ¢´¦Àí£¬ÔÝÎ´Ê¹ÓÃ
*	ÐÎ    ²Î: thread_input ÊÇÔÚ´´½¨¸ÃÈÎÎñÊ±´«µÝµÄÐÎ²Î
*	·µ »Ø Öµ: ÎÞ
	ÓÅ ÏÈ ¼¶: 3
*********************************************************************************************************
*/
static void AppTaskMsgPro(ULONG thread_input)
{
	static uint32_t RunCnt = 0;
	
	(void)thread_input;
	App_Printf("\nAppTaskMsgPro Startup.");
	while(1)
	{
		RunCnt++;
		App_Printf("\nAppTaskMsgPro RunCnt,%d",RunCnt);
		tx_thread_sleep(500);
	}   
}

/*
*********************************************************************************************************
*	º¯ Êý Ãû: AppTaskUserIF
*	¹¦ÄÜËµÃ÷: °´¼üÏûÏ¢´¦Àí
*	ÐÎ    ²Î: thread_input ´´½¨¸ÃÈÎÎñÊ±´«µÝµÄÐÎ²Î
*	·µ »Ø Öµ: ÎÞ
	ÓÅ ÏÈ ¼¶: 4
*********************************************************************************************************
*/
static void AppTaskUserIF(ULONG thread_input)
{

	static uint32_t RunCnt = 0;
	
	uint8_t ucKeyCode;	/* °´¼ü´úÂë */
	
	(void)thread_input;
	
	App_Printf("\nAppTaskUserIF Startup.");
	
	while(1)
	{ 

		RunCnt++;
		App_Printf("\nAppTaskUserIF RunCnt,%d",RunCnt);
		
		#if 0
		ucKeyCode = bsp_GetKey();
		
		if (ucKeyCode != KEY_NONE)
		{
			switch (ucKeyCode)
			{
				case KEY_DOWN_K1:			  /* K1¼ü°´´òÓ¡ÈÎÎñÖ´ÐÐÇé¿ö */
					 DispTaskInfo();
					break;
				
				default:                     /* ÆäËûµÄ¼üÖµ²»´¦Àí */
					break;
			}
		}
		#endif
		
        tx_thread_sleep(20);
	}
}

/*
*********************************************************************************************************
*	º¯ Êý Ãû: AppTaskCom
*	¹¦ÄÜËµÃ÷: ÕâÀïÓÃ×÷LEDÉÁË¸
*	ÐÎ    ²Î: thread_input ´´½¨¸ÃÈÎÎñÊ±´«µÝµÄÐÎ²Î
*	·µ »Ø Öµ: ÎÞ
	ÓÅ ÏÈ ¼¶: 5
*********************************************************************************************************
*/
static void AppTaskCOM(ULONG thread_input)
{	
	static uint32_t RunCnt = 0;

	(void)thread_input;
	
	App_Printf("\nAppTaskCOM Startup.");
	
	while(1)
	{
		RunCnt++;
		App_Printf("\nAppTaskCOM RunCnt,%d",RunCnt);
		//bsp_LedToggle(2);
		tx_thread_sleep(100);
	} 			  	 	       											   
}


#if 0
static void AppTaskStat(ULONG thread_input) 
{ 
 (void)thread_input; 
 
    while (OSStatRdy == false)  
 { 
        tx_thread_sleep(200);     /* 等待统计任务就绪 */ 
    } 
 
    OSIdleCtrMax /= 100uL; 
    if (OSIdleCtrMax == 0uL)  
 { 
        OSCPUUsage = 0u; 
    } 
  
    //__disable_irq(); 
    OSIdleCtr = OSIdleCtrMax * 100uL;  /* 设置初始CPU利用率 0% */ 
 //__enable_irq(); 
  
    for (;;)  
 { 
       // __disable_irq(); 
        OSIdleCtrRun = OSIdleCtr;    /* 获得100ms内空闲计数 */ 
        OSIdleCtr    = 0uL;          /* 复位空闲计数 */ 
       // __enable_irq();            /* 计算100ms内的CPU利用率 */ 
        OSCPUUsage   = (100uL - (float)OSIdleCtrRun / OSIdleCtrMax); 
        tx_thread_sleep(100);        /* 每100ms统计一次 */ 
    } 
} 
#endif

/* 
********************************************************************************************************* 
* 函 数 名: AppTaskIDLE 
* 功能说明: 空闲任务 
* 形    参: thread_input 创建该任务时传递的形参 
* 返 回 值: 无 
 优 先 级: 31 
********************************************************************************************************* 
*/ 
static void AppTaskIDLE(ULONG thread_input) 
{  
  TX_INTERRUPT_SAVE_AREA 
 
  (void)thread_input; 
  
  while(1) 
  { 
    TX_DISABLE 
       OSIdleCtr++; 
    TX_RESTORE 
  }                              
} 

/*
*********************************************************************************************************
*	º¯ Êý Ãû: AppTaskCreate
*	¹¦ÄÜËµÃ÷: ´´½¨Ó¦ÓÃÈÎÎñ
*	ÐÎ    ²Î: ÎÞ
*	·µ »Ø Öµ: ÎÞ
*********************************************************************************************************
*/
static  void  AppTaskCreate (void)
{
	/**************´´½¨MsgProÈÎÎñ*********************/
    tx_thread_create(&AppTaskMsgProTCB,               /* ÈÎÎñ¿ØÖÆ¿éµØÖ· */    
                       "App Msp Pro",                 /* ÈÎÎñÃû */
                       AppTaskMsgPro,                  /* Æô¶¯ÈÎÎñº¯ÊýµØÖ· */
                       0,                             /* ´«µÝ¸øÈÎÎñµÄ²ÎÊý */
                       &AppTaskMsgProStk[0],            /* ¶ÑÕ»»ùµØÖ· */
                       APP_CFG_TASK_MsgPro_STK_SIZE,    /* ¶ÑÕ»¿Õ¼ä´óÐ¡ */  
                       APP_CFG_TASK_MsgPro_PRIO,        /* ÈÎÎñÓÅÏÈ¼¶*/
                       APP_CFG_TASK_MsgPro_PRIO,        /* ÈÎÎñÇÀÕ¼·§Öµ */
                       TX_NO_TIME_SLICE,               /* ²»¿ªÆôÊ±¼äÆ¬ */
                       TX_AUTO_START);                /* ´´½¨ºóÁ¢¼´Æô¶¯ */
   

	/**************´´½¨USER IFÈÎÎñ*********************/
    tx_thread_create(&AppTaskUserIFTCB,               /* ÈÎÎñ¿ØÖÆ¿éµØÖ· */      
                       "App Task UserIF",              /* ÈÎÎñÃû */
                       AppTaskUserIF,                  /* Æô¶¯ÈÎÎñº¯ÊýµØÖ· */
                       0,                              /* ´«µÝ¸øÈÎÎñµÄ²ÎÊý */
                       &AppTaskUserIFStk[0],            /* ¶ÑÕ»»ùµØÖ· */
                       APP_CFG_TASK_USER_IF_STK_SIZE,  /* ¶ÑÕ»¿Õ¼ä´óÐ¡ */  
                       APP_CFG_TASK_USER_IF_PRIO,      /* ÈÎÎñÓÅÏÈ¼¶*/
                       APP_CFG_TASK_USER_IF_PRIO,      /* ÈÎÎñÇÀÕ¼·§Öµ */
                       TX_NO_TIME_SLICE,               /* ²»¿ªÆôÊ±¼äÆ¬ */
                       TX_AUTO_START);                 /* ´´½¨ºóÁ¢¼´Æô¶¯ */

	/**************´´½¨COMÈÎÎñ*********************/
    tx_thread_create(&AppTaskCOMTCB,               /* ÈÎÎñ¿ØÖÆ¿éµØÖ· */    
                       "App Task COM",              /* ÈÎÎñÃû */
                       AppTaskCOM,                  /* Æô¶¯ÈÎÎñº¯ÊýµØÖ· */
                       0,                           /* ´«µÝ¸øÈÎÎñµÄ²ÎÊý */
                       &AppTaskCOMStk[0],            /* ¶ÑÕ»»ùµØÖ· */
                       APP_CFG_TASK_COM_STK_SIZE,    /* ¶ÑÕ»¿Õ¼ä´óÐ¡ */  
                       APP_CFG_TASK_COM_PRIO,        /* ÈÎÎñÓÅÏÈ¼¶*/
                       APP_CFG_TASK_COM_PRIO,        /* ÈÎÎñÇÀÕ¼·§Öµ */
                       TX_NO_TIME_SLICE,             /* ²»¿ªÆôÊ±¼äÆ¬ */
                       TX_AUTO_START);               /* ´´½¨ºóÁ¢¼´Æô¶¯ */
}


/*
*********************************************************************************************************
*	º¯ Êý Ãû: AppObjCreate
*	¹¦ÄÜËµÃ÷: ´´½¨ÈÎÎñÍ¨Ñ¶
*	ÐÎ    ²Î: ÎÞ
*	·µ »Ø Öµ: ÎÞ
*********************************************************************************************************
*/
static  void  AppObjCreate (void)
{
	 /* ´´½¨»¥³âÐÅºÅÁ¿ */
    tx_mutex_create(&AppPrintfSemp,"AppPrintfSemp",TX_NO_INHERIT);
}

/*
*********************************************************************************************************
*	º¯ Êý Ãû: App_Printf
*	¹¦ÄÜËµÃ÷: Ïß³Ì°²È«µÄprintf·½Ê½		  			  
*	ÐÎ    ²Î: Í¬printfµÄ²ÎÊý¡£
*             ÔÚCÖÐ£¬µ±ÎÞ·¨ÁÐ³ö´«µÝº¯ÊýµÄËùÓÐÊµ²ÎµÄÀàÐÍºÍÊýÄ¿Ê±,¿ÉÒÔÓÃÊ¡ÂÔºÅÖ¸¶¨²ÎÊý±í
*	·µ »Ø Öµ: ÎÞ
*********************************************************************************************************
*/
#include <stdarg.h>
static  void  App_Printf(const char *fmt, ...)
{
    char  buf_str[200 + 1]; /* ÌØ±ð×¢Òâ£¬Èç¹ûprintfµÄ±äÁ¿½Ï¶à£¬×¢Òâ´Ë¾Ö²¿±äÁ¿µÄ´óÐ¡ÊÇ·ñ¹»ÓÃ */
    va_list   v_args;


    va_start(v_args, fmt);
   (void)vsnprintf((char       *)&buf_str[0],
                   (size_t      ) sizeof(buf_str),
                   (char const *) fmt,
                                  v_args);
    va_end(v_args);

	/* »¥³â²Ù×÷ */
    tx_mutex_get(&AppPrintfSemp, TX_WAIT_FOREVER);

    printf("%s", buf_str);

    tx_mutex_put(&AppPrintfSemp);					 
}

#endif

#if 0
void  tx_application_define(void *first_unused_memory)
{
	
}
#endif

#if 1
/* 
********************************************************************************************************* 
* 函 数 名: tx_application_define 
* 功能说明: ThreadX专用的任务创建，通信组件创建函数 
* 形    参: first_unused_memory  未使用的地址空间 
* 返 回 值: 无 
********************************************************************************************************* 
*/ 
void  tx_application_define(void *first_unused_memory) 
{ 
 /* 
    如果实现任务CPU利用率统计的话，此函数仅用于实现启动任务，统计任务和空闲任务，其它任务在函数 
    AppTaskCreate里面创建。 
 */ 
 /**************创建启动任务*********************/ 
    tx_thread_create(&AppTaskStartTCB,              /* 任务控制块地址 */    
                       "App Task Start",              /* 任务名 */ 
                       AppTaskStart,                  /* 启动任务函数地址 */ 
                       0,                             /* 传递给任务的参数 */ 
                       &AppTaskStartStk[0],            /* 堆栈基地址 */ 
                       APP_CFG_TASK_START_STK_SIZE,    /* 堆栈空间大小 */   
                       APP_CFG_TASK_START_PRIO,        /* 任务优先级*/ 
                       APP_CFG_TASK_START_PRIO,        /* 任务抢占阀值 */ 
                       TX_NO_TIME_SLICE,               /* 不开启时间片 */ 
                       TX_AUTO_START);                 /* 创建后立即启动 */ 

 #if 0
 /**************创建统计任务*********************/ 
    tx_thread_create(&AppTaskStatTCB,               /* 任务控制块地址 */     
                       "App Task STAT",              /* 任务名 */ 
                       AppTaskStat,                  /* 启动任务函数地址 */ 
                       0,                           /* 传递给任务的参数 */ 
                       &AppTaskStatStk[0],           /* 堆栈基地址 */ 
                       APP_CFG_TASK_STAT_STK_SIZE,    /* 堆栈空间大小 */   
                       APP_CFG_TASK_STAT_PRIO,        /* 任务优先级*/ 
                       APP_CFG_TASK_STAT_PRIO,        /* 任务抢占阀值 */ 
                       TX_NO_TIME_SLICE,             /* 不开启时间片 */ 
                       TX_AUTO_START);               /* 创建后立即启动 */ 
         
#endif
 /**************创建空闲任务*********************/ 
    tx_thread_create(&AppTaskIdleTCB,               /* 任务控制块地址 */     
                       "App Task IDLE",              /* 任务名 */ 
                       AppTaskIDLE,                  /* 启动任务函数地址 */ 
                       0,                           /* 传递给任务的参数 */ 
                       &AppTaskIdleStk[0],           /* 堆栈基地址 */ 
                       APP_CFG_TASK_IDLE_STK_SIZE,    /* 堆栈空间大小 */   
                       APP_CFG_TASK_IDLE_PRIO,        /* 任务优先级*/ 
                       APP_CFG_TASK_IDLE_PRIO,        /* 任务抢占阀值 */ 
                       TX_NO_TIME_SLICE,             /* 不开启时间片 */ 
                       TX_AUTO_START);               /* 创建后立即启动 */ 
       
} 




#endif

#endif


#if(defined(DEF_OS_TYPE)&&(DEF_OS_TYPE==OS_TYPE_THREADX))
#include <stdbool.h>
#include "stm32f4xx_hal.h"

#include "tx_api.h"
#include "tx_timer.h"

#include "Usr_LvglTask.h"


TX_EVENT_FLAGS_GROUP GroupStatic_Task_Ints_To_Task_Lcd;


uint32_t Task1_RunCnt = 0;
uint32_t Task2_RunCnt = 0;
uint32_t Task3_RunCnt = 0;

uint32_t Task_Key_RunCnt = 0;

uint32_t Task_Lcd_RunCnt = 0;

uint8_t TaskNbr = 0;
uint8_t EventFlagsNbr = 0;


void Usr_EventGroups_Init(void)
{	
	UINT Rtn;
	#if 1
	Rtn = tx_event_flags_create(&GroupStatic_Task_Ints_To_Task_Lcd,"GroupStatic_Task_Ints_To_Task_Lcd");
	if(Rtn == TX_SUCCESS)
	{
		EventFlagsNbr++;
		printf("\nCreate EventFlags %s Success. Total EventFlags Number is %d, ",GroupStatic_Task_Ints_To_Task_Lcd.tx_event_flags_group_name,EventFlagsNbr);
	}
	else
	{
		printf("\nCreate EventFlags %s False. Total EventFlags Number is %d, ",GroupStatic_Task_Ints_To_Task_Lcd.tx_event_flags_group_name,EventFlagsNbr);
	}
	#endif
}


#if 1

TX_THREAD	TASK1_TCB;
#define		TASK1_NAME		"TASK1_NAME"
extern 		void Task1_Main(ULONG arg);
ULONG 		Task1_Arg;
#define 	TASK1_STACK_SIZE	(512)
uint64_t	Task1_Stack[TASK1_STACK_SIZE/8];
#define 	TASK1_PRIORITY	(10)
#define		TASK1_PREE_TH	(10)

void Task1_Main(ULONG arg)
{
	UINT Rtn = 0;
	arg = arg;
	
	printf("\nTask1 Startup."); 
	
	while(1)
	{
		Task1_RunCnt++;
		
		printf("\nTask1 RunCnt,%d,",Task1_RunCnt);
		
		Rtn = tx_event_flags_set(&GroupStatic_Task_Ints_To_Task_Lcd,DEF_EVTFLG_TASK1,TX_OR);
		
		if(Rtn == TX_SUCCESS)
		{
			printf("\nTask1 call tx_event_flags_set() Success. ");
		}
		else
		{
			printf("\nTask1 call tx_event_flags_set() False. Rtn, %d, ",Rtn);
		}
		
		//vTaskDelay(1000);
		tx_thread_sleep(1000);
	}
}

uint8_t Usr_Create_Task1(void)
{	
	UINT Rtn = 0;
	
	Rtn = tx_thread_create(
		&TASK1_TCB,
		TASK1_NAME,
		Task1_Main,
		Task1_Arg,
		Task1_Stack,
		TASK1_STACK_SIZE,
		TASK1_PRIORITY,
		TASK1_PREE_TH,
		TX_NO_TIME_SLICE,
		TX_AUTO_START
	);
	if(Rtn == TX_SUCCESS)
	{
		TaskNbr++;
		printf("\nCreate Task %s Success. Total Task Number is %d, ",TASK1_NAME,TaskNbr);
	}
	else
	{
		printf("\nCreate Task %s False. Total Task Number is %d, ",TASK1_NAME,TaskNbr);
	}
}


TX_THREAD	TASK2_TCB;
#define		TASK2_NAME		"TASK2_NAME"
extern 		void Task2_Main(ULONG arg);
ULONG 		Task2_Arg;
#define 	TASK2_STACK_SIZE	(512)
uint64_t	Task2_Stack[TASK2_STACK_SIZE/8];
#define 	TASK2_PRIORITY	(10)
#define		TASK2_PREE_TH	(10)

void Task2_Main(ULONG arg)
{
	UINT Rtn = 0;
	arg = arg;
	
	printf("\nTask2 Startup."); 
	
	while(1)
	{
		Task2_RunCnt++;
		
		printf("\nTask2 RunCnt,%d,",Task2_RunCnt);
		
		Rtn = tx_event_flags_set(&GroupStatic_Task_Ints_To_Task_Lcd,DEF_EVTFLG_TASK2,TX_OR);
		if(Rtn == TX_SUCCESS)
		{
			printf("\nTask2 call tx_event_flags_set() Success. ");
		}
		else
		{
			printf("\nTask2 call tx_event_flags_set() False. Rtn, %d, ",Rtn);
		}
		
		//vTaskDelay(1000);
		tx_thread_sleep(2000);
	}
}

uint8_t Usr_Create_Task2(void)
{
	UINT Rtn = 0;
	
	Rtn = tx_thread_create(
		&TASK2_TCB,
		TASK2_NAME,
		Task2_Main,
		Task2_Arg,
		Task2_Stack,
		TASK2_STACK_SIZE,
		TASK2_PRIORITY,
		TASK2_PREE_TH,
		TX_NO_TIME_SLICE,
		TX_AUTO_START
	);
	if(Rtn == TX_SUCCESS)
	{
		TaskNbr++;
		printf("\nCreate Task %s Success. Total Task Number is %d, ",TASK2_NAME,TaskNbr);
	}
	else
	{
		printf("\nCreate Task %s False. Total Task Number is %d, ",TASK2_NAME,TaskNbr);
	}
}


#if 1
// About TasK3, Begin;
TX_THREAD	TASK3_TCB;
#define		TASK3_NAME		"TASK3_NAME"
extern 		void Task3_Main(ULONG arg);
ULONG 		Task3_Arg;
#define 	TASK3_STACK_SIZE	(1024)
uint64_t	Task3_Stack[TASK3_STACK_SIZE/8];
#define 	TASK3_PRIORITY	(10)
#define		TASK3_PREE_TH	(10)

void Task3_Main(ULONG arg)
{
	UINT Rtn = 0;
	arg = arg;
	
	printf("\nTask3 Startup."); 
	
	
	while(1)
	{
		Task3_RunCnt++;
		
		printf("\nTask3 RunCnt,%d,",Task3_RunCnt);
		
		Rtn = tx_event_flags_set(&GroupStatic_Task_Ints_To_Task_Lcd,DEF_EVTFLG_TASK3,TX_OR);
		if(Rtn == TX_SUCCESS)
		{
			printf("\nTask3 call tx_event_flags_set() Success. ");
		}
		else
		{
			printf("\nTask3 call tx_event_flags_set() False. Rtn, %d, ",Rtn);
		}
		
		tx_thread_sleep(4000);
	}
}

uint8_t Usr_Create_Task3(void)
{
	UINT Rtn = 0;
	Rtn = tx_thread_create(
		&TASK3_TCB,
		TASK3_NAME,
		Task3_Main,
		Task3_Arg,
		Task3_Stack,
		TASK3_STACK_SIZE,
		TASK3_PRIORITY,
		TASK3_PREE_TH,
		TX_NO_TIME_SLICE,
		TX_AUTO_START
	);
	if(Rtn == TX_SUCCESS)
	{
		TaskNbr++;
		printf("\nCreate Task %s Success. Total Task Number is %d, ",TASK3_NAME,TaskNbr);
	}
	else
	{
		printf("\nCreate Task %s False. Total Task Number is %d, ",TASK3_NAME,TaskNbr);
	}
}
// About Task3, End;
#endif	

#if 1
// About TaskKey, Begin;

TX_THREAD	Task_Key_TCB;
#define		TASK_KEY_NAME		"TASK_KEY_NAME"
extern 		void Task_Key_Main(ULONG arg);
ULONG 		Task_Key_Arg;
#define 	TASK_KEY_STACK_SIZE	(1024)
uint64_t	Task_Key_Stack[TASK_KEY_STACK_SIZE/8];
#define 	TASK_KEY_PRIORITY	(10)
#define		TASK_KEY_PREE_TH	(10)


extern ULONG  _tx_time_get(VOID);

void Task_Key_Main(ULONG arg)
{	
	uint8_t i;
	
	UINT Rtn;
	
	arg = arg;
	
	printf("\nTask_Key Startup. ");
	
	LCD_ShowString(150,80,"T  Key",RED,WHITE,16,0);
	
	while(1)
	{
		
		#if 0
		
		Task_Key_RunCnt++;
		printf("\nTask_Key RunCnt,%d,",Task_Key_RunCnt);
		
		Rtn = tx_event_flags_set(&GroupStatic_Task_Ints_To_Task_Lcd,DEF_EVTFLG_KEY,TX_OR);
		if(Rtn == TX_SUCCESS)
		{
			printf("\nTask_Key call tx_event_flags_set() Success. ");
		}
		else
		{
			printf("\nTask_Key call tx_event_flags_set() False. Rtn, %d, ",Rtn);
		}
		
		tx_thread_sleep(8000);
		#endif
		
		#if 1
		// printf("\nTask_Led RunCnt,%d,",Task_Key_RunCnt);
		Task_Key_RunCnt++;
		
		#if(1) // Led process;
		for(i=0;i<DEF_LED_NBRMAX;i++)
		{
			LedSt[i].keeptime++;
			Usr_Led_Process(i);
		}
		#endif
		
		Usr_Key_Proc1();
		
		Usr_TP_Main();
		
		tx_thread_sleep(10);
		
		//printf("\nUsr_TickCounter4,%d, %d, ",Usr_TickCounter4,_tx_time_get());
		
		#endif
	}
}

uint8_t Usr_Create_Task_Key(void)
{
	UINT Rtn = 0;
	Rtn = tx_thread_create(
		&Task_Key_TCB,
		TASK_KEY_NAME,
		Task_Key_Main,
		Task_Key_Arg,
		Task_Key_Stack,
		TASK_KEY_STACK_SIZE,
		TASK_KEY_PRIORITY,
		TASK_KEY_PREE_TH,
		TX_NO_TIME_SLICE,
		TX_AUTO_START
	);
	if(Rtn == TX_SUCCESS)
	{
		TaskNbr++;
		printf("\nCreate Task %s Success. Total Task Number is %d, ",TASK_KEY_NAME,TaskNbr);
	}
	else
	{
		printf("\nCreate Task %s False. Total Task Number is %d, ",TASK_KEY_NAME,TaskNbr);
	}
}

// About TaskKey, End;
#endif


TX_THREAD	Task_Lcd_TCB;
#define		TASK_LCD_NAME		"TASK_LCD_NAME"
extern 		void Task_Lcd_Main(ULONG arg);
ULONG 		Task_Lcd_Arg;
#define 	TASK_LCD_STACK_SIZE	(1024)
uint64_t	Task_Lcd_Stack[TASK_LCD_STACK_SIZE/8];
#define 	TASK_LCD_PRIORITY	(10)
#define		TASK_LCD_PREE_TH	(10)


void Task_Lcd_Main(ULONG arg)
{
	
	UINT Rtn = 0;
	ULONG evtflgs = 0;
	
	arg = arg;
	
	printf("\nTask_Lcd Startup."); 
	
	Usr_ILI9341_Init();
	
	
	#if 0
	while(1)
	{
		Task_Lcd_RunCnt++;
		
		printf("\nTask_Lcd RunCnt,%d,",Task_Lcd_RunCnt);
		Usr_ILI9341_Main();
		tx_thread_sleep(1000);
	}
	#endif

	#if 1
	while(1)
	{
		Rtn = tx_event_flags_get(&GroupStatic_Task_Ints_To_Task_Lcd,
							DEF_EVTFLG_TASK1|DEF_EVTFLG_TASK2|DEF_EVTFLG_TASK3,
							TX_OR_CLEAR,
							&evtflgs,
							TX_WAIT_FOREVER
							);
							
		if(Rtn == TX_SUCCESS)
		{
			Task_Lcd_RunCnt++;
			
			if((evtflgs&DEF_EVTFLG_TASK1) != 0)
			{
				
				//Gui_StrCenter(0,2,"Task1 Cnt = .",BLACK,BLUE,16,1);
				Show_Str(0,20,"Task1: ",RED,BLUE,16,1);
				LCD_ShowIntNum(80,20,Task1_RunCnt,5,RED,WHITE,16);
				
				evtflgs &= ~(DEF_EVTFLG_TASK1);
			}
			else
			{
				
			}
			
			if((evtflgs&DEF_EVTFLG_TASK2) != 0)
			{
				//Gui_StrCenter(0,2,"Task2 Cnt = .",BLACK,BLUE,16,1);
				
				Show_Str(0,40,"Task2: ",RED,BLUE,16,1);
				LCD_ShowIntNum(80,40,Task2_RunCnt,5,RED,WHITE,16);
				
				evtflgs &= ~(DEF_EVTFLG_TASK2);
			}
			else
			{

			}
			
			if((evtflgs&DEF_EVTFLG_TASK3) != 0)
			{
				//Gui_StrCenter(0,2,"Task3 Cnt = .",BLACK,BLUE,16,1);
				Show_Str(0,60,"Task3: ",RED,BLUE,16,1);
				LCD_ShowIntNum(80,60,Task3_RunCnt,5,RED,WHITE,16);
				
				evtflgs &= ~(DEF_EVTFLG_TASK3);
			}
			else
			{

			}
			
			if((evtflgs&DEF_EVTFLG_KEY) != 0)
			{
				//Gui_StrCenter(0,2,"Task3 Cnt = .",BLACK,BLUE,16,1);
				Show_Str(0,80,"Task Key: ",RED,BLUE,16,1);
				LCD_ShowIntNum(80,80,Task_Key_RunCnt,5,RED,WHITE,16);
				
				evtflgs &= ~(DEF_EVTFLG_KEY);
			}
			else
			{

			}
			
			if((evtflgs&DEF_EVTFLG_LVGL) != 0)
			{
				//Gui_StrCenter(0,2,"Task3 Cnt = .",BLACK,BLUE,16,1);
				Show_Str(0,120,"Task LVGL: ",RED,BLUE,16,1);
				LCD_ShowIntNum(80,120,Task_Lvgl_RunCnt,5,RED,WHITE,16);
				
				evtflgs &= ~(DEF_EVTFLG_LVGL);
			}
			else
			{
				
			}
			
			LCD_ShowIntNum(80,100,Task_Lcd_RunCnt,5,RED,WHITE,16);
			
			evtflgs = 0;
		}
		else
		{
			printf("\nTask_Lcd_Main call tx_event_flags_get() false, Rtn, %d, ",Rtn);
		}
	}
	#endif

}


uint8_t Usr_Create_Task_Lcd(void)
{
	UINT Rtn = 0;
	
	Rtn = tx_thread_create(
		&Task_Lcd_TCB,
		TASK_LCD_NAME,
		Task_Lcd_Main,
		Task_Lcd_Arg,
		Task_Lcd_Stack,
		TASK_LCD_STACK_SIZE,
		TASK_LCD_PRIORITY,
		TASK_LCD_PREE_TH,
		TX_NO_TIME_SLICE,
		TX_AUTO_START
	);
	if(Rtn == TX_SUCCESS)
	{
		TaskNbr++;
		printf("\nCreate Task %s Success. Total Task Number is %d, ",TASK_LCD_NAME,TaskNbr);
	}
	else
	{
		printf("\nCreate Task %s False. Total Task Number is %d, ",TASK_LCD_NAME,TaskNbr);
	}
}



void tx_application_define(void *first_unused_memory)
{
	//UINT Rtn = 0;

	#if 1
	//Usr_EventGroups_Init();
	
	
	//Usr_Create_Task1();
	//Usr_Create_Task2();
	//Usr_Create_Task3();
	
	Usr_Create_Task_Key();
	
	//Usr_Create_Task_Lcd();
	#endif
	
	#if 1
	Usr_Create_Task_Lvgl();
	#endif
	
}







#endif

#endif


#endif



