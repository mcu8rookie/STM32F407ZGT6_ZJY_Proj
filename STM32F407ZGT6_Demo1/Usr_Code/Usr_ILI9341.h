#ifndef __USR_ILI9341_H__
#define __USR_ILI9341_H__

#define DEF_LCD_BL_PORT	GPIOB
#define DEF_LCD_BL_PIN	GPIO_PIN_15


#define DFT_SCAN_DIR  U2D_R2L  //Ä¬ÈÏµÄÉ¨Ãè·½Ïò

//É¨Ãè·½Ïò¶¨Òå
#define L2R_U2D  0x00 //´Ó×óµ½ÓÒ,´ÓÉÏµ½ÏÂ£¨ÕýÏò£©
#define L2R_D2U  0x80 //´Ó×óµ½ÓÒ,´ÓÏÂµ½ÉÏ
#define R2L_U2D  0x40 //´ÓÓÒµ½×ó,´ÓÉÏµ½ÏÂ
#define R2L_D2U  0xc0 //´ÓÓÒµ½×ó,´ÓÏÂµ½ÉÏ£¨Ðý×ª180¶È£©

#define U2D_L2R  0x20 //´ÓÉÏµ½ÏÂ,´Ó×óµ½ÓÒ
#define U2D_R2L  0x60 //´ÓÉÏµ½ÏÂ,´ÓÓÒµ½×ó£¨Ðý×ª90¶È£©
#define D2U_L2R  0xa0 //´ÓÏÂµ½ÉÏ,´Ó×óµ½ÓÒ£¨Ðý×ª270¶È£©
#define D2U_R2L  0xe0 //´ÓÏÂµ½ÉÏ,´ÓÓÒµ½×ó

//LCDÖØÒª²ÎÊý¼¯
typedef struct  
{										    
	uint16_t width;			//LCD ¿í¶È
	uint16_t height;			//LCD ¸ß¶È
	uint16_t id;				  //LCD ID
}_lcd_dev; 	  

//LCD²ÎÊý
extern _lcd_dev lcddev;	//¹ÜÀíLCDÖØÒª²ÎÊý

//////////////////////////////////////////////////////////////////////////////////	 
//-----------------LCD¶Ë¿Ú¶¨Òå---------------- 
#define	LCD_LED PBout(15) //LCD±³¹â  PB15   
//LCDµØÖ·½á¹¹Ìå
typedef struct
{
	volatile uint16_t LCD_REG;
	volatile uint16_t LCD_RAM;
} LCD_TypeDef;
//Ê¹ÓÃNOR/SRAMµÄ Bank1.sector4,µØÖ·Î»HADDR[27,26]=11 A10×÷ÎªÊý¾ÝÃüÁîÇø·ÖÏß 
//×¢ÒâÉèÖÃÊ±STM32ÄÚ²¿»áÓÒÒÆÒ»Î»¶ÔÆä! 			    
#define LCD_BASE        ((uint32_t)(0x6C000000 | 0x0000007E))
#define LCD             ((LCD_TypeDef *) LCD_BASE)
//////////////////////////////////////////////////////////////////////////////////

//»­±ÊÑÕÉ«
#define WHITE         	 0xFFFF
#define BLACK         	 0x0000	  
#define BLUE         	 0x001F  
#define BRED             0XF81F
#define GRED 			 0XFFE0
#define GBLUE			 0X07FF
#define RED           	 0xF800
#define MAGENTA       	 0xF81F
#define GREEN         	 0x07E0
#define CYAN          	 0x7FFF
#define YELLOW        	 0xFFE0
#define BROWN 			 0XBC40 //×ØÉ«
#define BRRED 			 0XFC07 //×ØºìÉ«
#define GRAY  			 0X8430 //»ÒÉ«
//GUIÑÕÉ«

#define DARKBLUE      	 0X01CF	//ÉîÀ¶É«
#define LIGHTBLUE      	 0X7D7C	//Ç³À¶É«  
#define GRAYBLUE       	 0X5458 //»ÒÀ¶É«
//ÒÔÉÏÈýÉ«ÎªPANELµÄÑÕÉ« 
 
#define LIGHTGREEN     	 0X841F //Ç³ÂÌÉ«
//#define LIGHTGRAY        0XEF5B //Ç³»ÒÉ«(PANNEL)
#define LGRAY 			 0XC618 //Ç³»ÒÉ«(PANNEL),´°Ìå±³¾°É«

#define LGRAYBLUE        0XA651 //Ç³»ÒÀ¶É«(ÖÐ¼ä²ãÑÕÉ«)
#define LBBLUE           0X2B12 //Ç³×ØÀ¶É«(Ñ¡ÔñÌõÄ¿µÄ·´É«)
	    				

void LCD_WR_REG(uint16_t reg);//Ð´¼Ä´æÆ÷
void LCD_WR_DATA(uint16_t data);//Ð´Êý¾Ý
uint16_t LCD_RD_DATA(void);//¶Áµã
uint16_t LCD_ReadReg(uint16_t LCD_Reg);//¶Á¼Ä´æÆ÷
void LCD_SetCursor(uint16_t x,uint16_t y);//ÉèÖÃ¹â±êÎ»ÖÃ
void LCD_Address_Set(uint16_t x1,uint16_t y1,uint16_t x2,uint16_t y2);//ÉèÖÃ×ø±êº¯Êý
void LCD_DisplayOn(void);//¿ªÏÔÊ¾
void LCD_DisplayOff(void);//¹ØÏÔÊ¾
uint16_t LCD_ReadPoint(uint16_t x,uint16_t y);//¶Áµãº¯Êý
void LCD_Clear(uint16_t color);//ÇåÆÁº¯Êý
	
void LCD_Fill(uint16_t xsta,uint16_t ysta,uint16_t xend,uint16_t yend,uint16_t color);//Ö¸¶¨ÇøÓòÌî³äÑÕÉ«
void LCD_DrawPoint(uint16_t x,uint16_t y,uint16_t color);//ÔÚÖ¸¶¨Î»ÖÃ»­Ò»¸öµã
void LCD_DrawLine(uint16_t x1,uint16_t y1,uint16_t x2,uint16_t y2,uint16_t color);//ÔÚÖ¸¶¨Î»ÖÃ»­Ò»ÌõÏß
void LCD_DrawRectangle(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2,uint16_t color);//ÔÚÖ¸¶¨Î»ÖÃ»­Ò»¸ö¾ØÐÎ
void Draw_Circle(uint16_t x0,uint16_t y0,uint8_t r,uint16_t color);//ÔÚÖ¸¶¨Î»ÖÃ»­Ò»¸öÔ²

void LCD_ShowChinese(uint16_t x,uint16_t y,uint8_t *s,uint16_t fc,uint16_t bc,uint8_t sizey,uint8_t mode);//ÏÔÊ¾ºº×Ö´®
void LCD_ShowChinese12x12(uint16_t x,uint16_t y,uint8_t *s,uint16_t fc,uint16_t bc,uint8_t sizey,uint8_t mode);//ÏÔÊ¾µ¥¸ö12x12ºº×Ö
void LCD_ShowChinese16x16(uint16_t x,uint16_t y,uint8_t *s,uint16_t fc,uint16_t bc,uint8_t sizey,uint8_t mode);//ÏÔÊ¾µ¥¸ö16x16ºº×Ö
void LCD_ShowChinese24x24(uint16_t x,uint16_t y,uint8_t *s,uint16_t fc,uint16_t bc,uint8_t sizey,uint8_t mode);//ÏÔÊ¾µ¥¸ö24x24ºº×Ö
void LCD_ShowChinese32x32(uint16_t x,uint16_t y,uint8_t *s,uint16_t fc,uint16_t bc,uint8_t sizey,uint8_t mode);//ÏÔÊ¾µ¥¸ö32x32ºº×Ö

void LCD_ShowChar(uint16_t x,uint16_t y,uint8_t num,uint16_t fc,uint16_t bc,uint8_t sizey,uint8_t mode);//ÏÔÊ¾Ò»¸ö×Ö·û
void LCD_ShowString(uint16_t x,uint16_t y,const uint8_t *p,uint16_t fc,uint16_t bc,uint8_t sizey,uint8_t mode);//ÏÔÊ¾×Ö·û´®
uint32_t mypow(uint8_t m,uint8_t n);//ÇóÃÝ
void LCD_ShowIntNum(uint16_t x,uint16_t y,uint16_t num,uint8_t len,uint16_t fc,uint16_t bc,uint8_t sizey);//ÏÔÊ¾ÕûÊý±äÁ¿
void LCD_ShowFloatNum1(uint16_t x,uint16_t y,float num,uint8_t len,uint16_t fc,uint16_t bc,uint8_t sizey);//ÏÔÊ¾Á½Î»Ð¡Êý±äÁ¿

void LCD_ShowPicture(uint16_t x,uint16_t y,uint16_t length,uint16_t width,const uint8_t pic[]);//ÏÔÊ¾Í¼Æ¬

void Set_Dir(uint8_t dir);
void LCD_Init(void);													   	//³õÊ¼»¯
				   						   																			 



void Usr_ILI9341_Init(void);


void Usr_ILI9341_Main(void);


#endif




