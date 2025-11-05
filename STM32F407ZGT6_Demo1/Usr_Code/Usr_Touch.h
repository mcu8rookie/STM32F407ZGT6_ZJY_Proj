#ifndef __USR_TOUCH_H__
#define __USR_TOUCH_H__

/*
define GPIO for SPI;

*/

#define SPI_MODE_0			0
#define SPI_MODE_1			1
#define SPI_MODE_2			2
#define SPI_MODE_3			3

#define DEF_SPI1_MODE		SPI_MODE_0

#define DEF_SPI1_CLK_PORT	GPIOB
#define DEF_SPI1_CLK_PIN	GPIO_PIN_0

#define DEF_SPI1_MOSI_PORT	GPIOF
#define DEF_SPI1_MOSI_PIN	GPIO_PIN_11

#define DEF_SPI1_MISO_PORT	GPIOB
#define DEF_SPI1_MISO_PIN	GPIO_PIN_2

#define DEF_SPI1_CS_PORT	GPIOC
#define DEF_SPI1_CS_PIN		GPIO_PIN_13

#define DEF_TP_PEN_PORT		GPIOB
#define DEF_TP_PEN_PIN		GPIO_PIN_1


//#include "sys.h"

#define TP_PRES_DOWN 0x80  		//´¥ÆÁ±»°´ÏÂ	  
#define TP_CATH_PRES 0x40  		//ÓÐ°´¼ü°´ÏÂÁË 
#define CT_MAX_TOUCH  5    		//µçÈÝÆÁÖ§³ÖµÄµãÊý,¹Ì¶¨Îª5µã

//µç×èÆÁÐ¾Æ¬Á¬½ÓÒý½Å
#define PEN  		PBin(1)  	  //PF10 INT
#define DOUT 		PBin(2)   	//PB2  MISO
#define TDIN 		PFout(11)  	//PF9  MOSI
#define TCLK 		PBout(0)  	//PB1  SCLK
#define TCS  		PCout(13)  	//PF11 CS 

//´¥ÃþÆÁ¿ØÖÆÆ÷
typedef struct 
{
	uint8_t (*init)(void);			//³õÊ¼»¯´¥ÃþÆÁ¿ØÖÆÆ÷
	uint8_t (*scan)(uint8_t);				//É¨Ãè´¥ÃþÆÁ.0,ÆÁÄ»É¨Ãè;1,ÎïÀí×ø±ê;	 
	void (*adjust)(void);	//´¥ÃþÆÁÐ£×¼ 
	uint16_t x[CT_MAX_TOUCH]; 	//µ±Ç°×ø±ê
	uint16_t y[CT_MAX_TOUCH];	//µçÈÝÆÁÓÐ×î¶à5×é×ø±ê,µç×èÆÁÔòÓÃx[0],y[0]´ú±í:´Ë´ÎÉ¨ÃèÊ±,´¥ÆÁµÄ×ø±ê,ÓÃ
								//x[4],y[4]´æ´¢µÚÒ»´Î°´ÏÂÊ±µÄ×ø±ê. 
	uint8_t  sta;		  //±ÊµÄ×´Ì¬ 
								//b7:°´ÏÂ1/ËÉ¿ª0; 
	              //b6:0,Ã»ÓÐ°´¼ü°´ÏÂ;1,ÓÐ°´¼ü°´ÏÂ. 
								//b5:±£Áô
/////////////////////´¥ÃþÆÁÐ£×¼²ÎÊý//////////////////////								
	float xfac;					
	float yfac;
	short xoff;
	short yoff;	   
	
	uint8_t touchtype;
}_m_tp_dev;

extern _m_tp_dev tp_dev;	 	//´¥ÆÁ¿ØÖÆÆ÷ÔÚtouch.cÀïÃæ¶¨Òå

   
//µç×èÆÁº¯Êý
void TP_Write_Byte(uint8_t num);					//Ïò¿ØÖÆÐ¾Æ¬Ð´ÈëÒ»¸öÊý¾Ý
uint16_t TP_Read_AD(uint8_t CMD);							//¶ÁÈ¡AD×ª»»Öµ
uint16_t TP_Read_XOY(uint8_t xy);							//´øÂË²¨µÄ×ø±ê¶ÁÈ¡(X/Y)
uint8_t TP_Read_XY(uint16_t *x,uint16_t *y);				//Ë«·½Ïò¶ÁÈ¡(X+Y)
uint8_t TP_Read_XY2(uint16_t *x,uint16_t *y);			//´ø¼ÓÇ¿ÂË²¨µÄË«·½Ïò×ø±ê¶ÁÈ¡
void TP_Drow_Touch_Point(uint16_t x,uint16_t y,uint16_t color);//»­Ò»¸ö×ø±êÐ£×¼µã
void TP_Draw_Big_Point(uint16_t x,uint16_t y,uint16_t color);	//»­Ò»¸ö´óµã
void LCD_DrawRoughLine(uint16_t x1,uint16_t y1,uint16_t x2,uint16_t y2,uint16_t color);//»­´ÖÒ»µãµÄÏß

void TP_Adjust(void);							//´¥ÃþÆÁÐ£×¼
uint8_t TP_Scan(uint8_t tp);								//É¨Ãè
uint8_t TP_Init(void);								  //³õÊ¼»¯










#if 1
// Maybe XPT2046 is not SPI communation;
// So bellow will maybe not standard SPI action.

extern uint8_t Usr_TP_Flag;

extern uint16_t lastpos[2];


uint8_t Usr_TP_Init(void);

void Usr_TP_Main(void);

#endif




#endif




