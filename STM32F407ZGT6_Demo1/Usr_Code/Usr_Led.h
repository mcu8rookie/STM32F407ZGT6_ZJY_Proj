#ifndef __USR_LED_H__
#define __USR_LED_H__

#if(defined(DEF_BOARD_TYPE)&&(DEF_BOARD_TYPE==BOARD_TYPE_ALI_DEVKIT))
#define DEF_LED1_PORT	GPIOB
#define DEF_LED1_PIN	GPIO_PIN_6

#define DEF_LED2_PORT	GPIOE
#define DEF_LED2_PIN	GPIO_PIN_3

#define DEF_LED3_PORT	GPIOD
#define DEF_LED3_PIN	GPIO_PIN_15
#endif

#if(defined(DEF_BOARD_TYPE)&&(DEF_BOARD_TYPE==BOARD_TYPE_F407_ZJY))
#define DEF_LED1_PORT	GPIOF
#define DEF_LED1_PIN	GPIO_PIN_9

#define DEF_LED2_PORT	GPIOF
#define DEF_LED2_PIN	GPIO_PIN_10

//#define DEF_LED3_PORT	GPIOD
//#define DEF_LED3_PIN	GPIO_PIN_15
#endif


extern uint8_t Flg_Led_Time;
extern uint16_t Led_TimeSlice;

void Usr_Led_Init(void);


void Usr_Led_Main(void);



#define DEF_LED_MODE_CONST_OFF	0
#define DEF_LED_MODE_CONST_ON	1
#define DEF_LED_MODE_REVERSAL	2
#define DEF_LED_MODE_BLINK		3
#define DEF_LED_MODE_UPDATE		0x80
#if(defined(DEF_BOARD_TYPE)&&(DEF_BOARD_TYPE==BOARD_TYPE_ALI_DEVKIT))
#define DEF_LED_NBRMAX			3
#endif
#if(defined(DEF_BOARD_TYPE)&&(DEF_BOARD_TYPE==BOARD_TYPE_F407_ZJY))
#define DEF_LED_NBRMAX			2
#endif
typedef struct STRUCT_LED_TAG
{
	uint8_t mode;
	uint8_t currstate;
	uint16_t keeptime;
	uint16_t on;
	uint16_t off;
}STRUCT_LED;


extern STRUCT_LED LedSt[DEF_LED_NBRMAX];

uint8_t Usr_Led_Set(uint8_t nbr,uint8_t arg);

void Usr_LedSt_Init(uint8_t nbr);

void Usr_LedSt_Set(uint8_t nbr, uint8_t mode, uint16_t on, uint16_t off);

void Usr_Led_Process(uint8_t nbr);


#endif






