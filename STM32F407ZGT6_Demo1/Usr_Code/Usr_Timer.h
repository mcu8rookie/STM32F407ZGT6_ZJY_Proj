#ifndef __USR_TIMER_H__
#define __USR_TIMER_H__

extern volatile uint32_t Usr_TimCnt1;

void Usr_Timer_Init(void);

void Usr_Timer_Main(void);

void Usr_Timer_IntHandler(void);

#endif

