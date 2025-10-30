#ifndef __USR_KEY_H__
#define __USR_KEY_H__

#define DEF_USE_LWBTN_LIB	1

#if(defined(DEF_USE_LWBTN_LIB)&&(DEF_USE_LWBTN_LIB==1))

#endif


#if(defined(DEF_BOARD_TYPE)&&(DEF_BOARD_TYPE==BOARD_TYPE_ALI_DEVKIT))
#define DEF_KEY1_PORT	GPIOE
#define DEF_KEY1_PIN	GPIO_PIN_14

#define DEF_KEY2_PORT	GPIOE
#define DEF_KEY2_PIN	GPIO_PIN_11

#define DEF_KEY3_PORT	GPIOE
#define DEF_KEY3_PIN	GPIO_PIN_10

#endif

#if(defined(DEF_BOARD_TYPE)&&(DEF_BOARD_TYPE==BOARD_TYPE_F407_ZJY))
#define DEF_KEY1_PORT	GPIOE
#define DEF_KEY1_PIN	GPIO_PIN_4

#define DEF_KEY2_PORT	GPIOE
#define DEF_KEY2_PIN	GPIO_PIN_3

//#define DEF_KEY3_PORT	GPIOE
//#define DEF_KEY3_PIN	GPIO_PIN_2

#define DEF_KEY3_PORT	GPIOA
#define DEF_KEY3_PIN	GPIO_PIN_0

#define DEF_KEYWU_PORT	GPIOA
#define DEF_KEYWP_PIN	GPIO_PIN_0

#endif


extern uint8_t Usr_KeyCode1;
extern uint8_t Usr_KeyCode2;
extern uint8_t Usr_KeyCode3;

extern uint8_t Flg_Evt_Key1;
extern uint8_t Flg_Evt_Key2;
extern uint8_t Flg_Evt_Key3;

extern uint8_t Usr_Flg_Key1;
extern uint8_t Usr_Flg_Key2;
extern uint8_t Usr_Flg_Key3;


void Usr_Key_Init(void);


void Usr_Key_Main(void);


void Usr_Key_Proc1(void);


#endif






