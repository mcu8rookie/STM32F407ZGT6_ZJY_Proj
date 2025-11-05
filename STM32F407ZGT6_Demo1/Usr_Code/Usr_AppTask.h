#ifndef __USR_APPTASK_H__
#define __USR_APPTASK_H__


#if(defined(DEF_OS_TYPE)&&(DEF_OS_TYPE==OS_TYPE_NONE))

#endif

#if(defined(DEF_OS_TYPE)&&(DEF_OS_TYPE==OS_TYPE_FREERTOS))
#define DEF_EVTFLG_TASK1		0x1
#define DEF_EVTFLG_TASK2		0x2
#define DEF_EVTFLG_TASK3		0x4
#define DEF_EVTFLG_KEY			0x10

extern EventGroupHandle_t GroupHandle_Task_Ints_To_Task_Lcd;
extern StaticEventGroup_t GroupStatic_Task_Ints_To_Task_Lcd;
extern uint8_t TaskNbr;


uint8_t Usr_Create_Task1(void);

uint8_t Usr_Create_Task2(void);

uint8_t Usr_Create_Task3(void);

uint8_t Usr_Create_Task_Led(void);

uint8_t Usr_Create_Task_Key(void);

uint8_t Usr_Create_Task_Lcd(void);

void Usr_EventGroups_Init(void);

#endif

#if(defined(DEF_OS_TYPE)&&(DEF_OS_TYPE==OS_TYPE_THREADX))

#define DEF_EVTFLG_TASK1		0x1
#define DEF_EVTFLG_TASK2		0x2
#define DEF_EVTFLG_TASK3		0x4
#define DEF_EVTFLG_KEY			0x10

void Usr_EventGroups_Init(void);

uint8_t Usr_Create_Task1(void);
uint8_t Usr_Create_Task2(void);
uint8_t Usr_Create_Task3(void);

uint8_t Usr_Create_Task_Key(void);
	
uint8_t Usr_Create_Task_Lcd(void);
	
uint8_t Usr_Create_Task_Lvgl(void);


VOID        tx_application_define(VOID *first_unused_memory);

#endif



#endif




