#ifndef __USR_COMM_H__
#define __USR_COMM_H__



void delay1_ms(unsigned int arg1);



extern volatile uint32_t Usr_TickCounter0;
extern volatile uint8_t Usr_TickCounter1;
extern volatile uint8_t Usr_TickCounter2;
extern volatile uint8_t Usr_TickCounter3;
extern volatile uint8_t Usr_TickCounter4;



extern volatile uint8_t Flg_EvtMs_1;
extern volatile uint8_t Flg_EvtMs_10;
extern volatile uint8_t Flg_EvtMs_100;
extern volatile uint8_t Flg_EvtMs_1000;

extern volatile uint32_t DebugVar;
extern volatile uint32_t *DebugPtr;

void Usr_TickHandler(void);

void Usr_Delay_Ms(uint32_t ms);


#endif






