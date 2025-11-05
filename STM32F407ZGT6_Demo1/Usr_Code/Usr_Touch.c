#ifndef __USR_TOUCH_C__
#define __USR_TOUCH_C__

#include <stdint.h>
#include "stm32f4xx_hal.h"

#include "Usr_Config.h"
#include "Usr_Comm.h"

#include "Usr_Touch.h"

//#include "touch.h"
#include "Usr_Touch.h"
//#include "lcd.h"
#include "Usr_ILI9341.h"
//#include "24cxx.h" 
//#include "delay.h"
#include "stdlib.h"
#include "math.h"
#include "stdio.h"

#include "i2c.h"

_m_tp_dev tp_dev=
{
	//TP_Init,
	Usr_TP_Init,
	TP_Scan,
	TP_Adjust,
	0,
	0, 
	0,
	0,
	0,
	0,	  	 		
	0,
};					

#if (DFT_SCAN_DIR>>4)%4
uint8_t CMD_RDX=0X90;
uint8_t CMD_RDY=0XD0;
#else
uint8_t CMD_RDX=0XD0;
uint8_t CMD_RDY=0X90;
#endif
 	 			    					   
//SPIÐ´Êý¾Ý
//Ïò´¥ÃþÆÁICÐ´Èë1byteÊý¾Ý    
//num:ÒªÐ´ÈëµÄÊý¾Ý
void TP_Write_Byte(uint8_t num)    
{  
	uint8_t count=0;   
	for(count=0;count<8;count++)  
	{ 	  
		if(num&0x80)TDIN=1;
		else TDIN=0;   
		num<<=1;    
		TCLK=0;
		delay_us(1);
		TCLK=1;		//ÉÏÉýÑØÓÐÐ§	        
	}		 			    
} 		 
//SPI¶ÁÊý¾Ý 
//´Ó´¥ÃþÆÁIC¶ÁÈ¡adcÖµ
//CMD:Ö¸Áî
//·µ»ØÖµ:¶Áµ½µÄÊý¾Ý	   
uint16_t TP_Read_AD(uint8_t CMD)	  
{ 	 
	uint8_t count=0; 	  
	uint16_t Num=0; 
	TCLK=0;		//ÏÈÀ­µÍÊ±ÖÓ 	 
	TDIN=0; 	//À­µÍÊý¾ÝÏß
	TCS=0; 		//Ñ¡ÖÐ´¥ÃþÆÁIC
	TP_Write_Byte(CMD);//·¢ËÍÃüÁî×Ö
	delay_us(6);
	TCLK=0; 	     	    
	delay_us(1);    	   
	TCLK=1;		//¸ø1¸öÊ±ÖÓ£¬Çå³ýBUSY
	delay_us(1);    
	TCLK=0; 	     	    
	for(count=0;count<16;count++)//¶Á³ö16Î»Êý¾Ý,Ö»ÓÐ¸ß12Î»ÓÐÐ§ 
	{ 				  
		Num<<=1; 	 
		TCLK=0;	//ÏÂ½µÑØÓÐÐ§  	    	   
		delay_us(1);    
 		TCLK=1;
 		if(DOUT)Num++; 		 
	}  	
	Num>>=4;   	//Ö»ÓÐ¸ß12Î»ÓÐÐ§.
	TCS=1;		//ÊÍ·ÅÆ¬Ñ¡	 
	return(Num);   
}
//¶ÁÈ¡Ò»¸ö×ø±êÖµ(x»òÕßy)
//Á¬Ðø¶ÁÈ¡READ_TIMES´ÎÊý¾Ý,¶ÔÕâÐ©Êý¾ÝÉýÐòÅÅÁÐ,
//È»ºóÈ¥µô×îµÍºÍ×î¸ßLOST_VAL¸öÊý,È¡Æ½¾ùÖµ 
//xy:Ö¸Áî£¨CMD_RDX/CMD_RDY£©
//·µ»ØÖµ:¶Áµ½µÄÊý¾Ý
#define READ_TIMES 5 	//¶ÁÈ¡´ÎÊý
#define LOST_VAL 1	  	//¶ªÆúÖµ
uint16_t TP_Read_XOY(uint8_t xy)
{
	uint16_t i, j;
	uint16_t buf[READ_TIMES];
	uint16_t sum=0;
	uint16_t temp;
	for(i=0;i<READ_TIMES;i++)
	{
		buf[i]=TP_Read_AD(xy);
	}
	for(i=0;i<READ_TIMES-1; i++)//ÅÅÐò
	{
		for(j=i+1;j<READ_TIMES;j++)
		{
			if(buf[i]>buf[j])//ÉýÐòÅÅÁÐ
			{
				temp=buf[i];
				buf[i]=buf[j];
				buf[j]=temp;
			}
		}
	}	  
	sum=0;
	for(i=LOST_VAL;i<READ_TIMES-LOST_VAL;i++)
	{

		sum+=buf[i];
	}
	temp=sum/(READ_TIMES-2*LOST_VAL);
	return temp;   
} 
//¶ÁÈ¡x,y×ø±ê
//×îÐ¡Öµ²»ÄÜÉÙÓÚ100.
//x,y:¶ÁÈ¡µ½µÄ×ø±êÖµ
//·µ»ØÖµ:0,Ê§°Ü;1,³É¹¦¡£
uint8_t TP_Read_XY(uint16_t *x,uint16_t *y)
{
	uint16_t xtemp,ytemp;
	xtemp=TP_Read_XOY(CMD_RDX);
	ytemp=TP_Read_XOY(CMD_RDY);
	*x=xtemp;
	*y=ytemp;
	return 1;//¶ÁÊý³É¹¦
}
//Á¬Ðø2´Î¶ÁÈ¡´¥ÃþÆÁIC,ÇÒÕâÁ½´ÎµÄÆ«²î²»ÄÜ³¬¹ý
//ERR_RANGE,Âú×ãÌõ¼þ,ÔòÈÏÎª¶ÁÊýÕýÈ·,·ñÔò¶ÁÊý´íÎó.	   
//¸Ãº¯ÊýÄÜ´ó´óÌá¸ß×¼È·¶È
//x,y:¶ÁÈ¡µ½µÄ×ø±êÖµ
//·µ»ØÖµ:0,Ê§°Ü;1,³É¹¦¡£
#define ERR_RANGE 50 //Îó²î·¶Î§ 
uint8_t TP_Read_XY2(uint16_t *x,uint16_t *y) 
{
	uint16_t x1,y1;
 	uint16_t x2,y2;
 	uint8_t flag;    
	flag=TP_Read_XY(&x1,&y1);   
	if(flag==0)return(0);
	flag=TP_Read_XY(&x2,&y2);	   
	if(flag==0)return(0);
	if(((x2<=x1&&x1<x2+ERR_RANGE)||(x1<=x2&&x2<x1+ERR_RANGE))//Ç°ºóÁ½´Î²ÉÑùÔÚ+-50ÄÚ
	&&((y2<=y1&&y1<y2+ERR_RANGE)||(y1<=y2&&y2<y1+ERR_RANGE)))
	{
		*x=(x1+x2)/2;
		*y=(y1+y2)/2;
		return 1;
	}else return 0;	  
}  
//////////////////////////////////////////////////////////////////////////////////		  
//ÓëLCD²¿·ÖÓÐ¹ØµÄº¯Êý  
//»­Ò»¸ö´¥Ãþµã
//ÓÃÀ´Ð£×¼ÓÃµÄ
//x,y:×ø±ê
//color:ÑÕÉ«
void TP_Drow_Touch_Point(uint16_t x,uint16_t y,uint16_t color)
{
	LCD_DrawLine(x-12,y,x+13,y,color);//ºáÏß
	LCD_DrawLine(x,y-12,x,y+13,color);//ÊúÏß
	LCD_DrawPoint(x+1,y+1,color);
	LCD_DrawPoint(x-1,y+1,color);
	LCD_DrawPoint(x+1,y-1,color);
	LCD_DrawPoint(x-1,y-1,color);
	Draw_Circle(x,y,6,color);//»­ÖÐÐÄÈ¦
}	  
//»­Ò»¸ö´óµã(2*2µÄµã)		   
//x,y:×ø±ê
//color:ÑÕÉ«
void TP_Draw_Big_Point(uint16_t x,uint16_t y,uint16_t color)
{	    
	LCD_DrawPoint(x,y,color);//ÖÐÐÄµã 
	LCD_DrawPoint(x+1,y,color);
	LCD_DrawPoint(x,y+1,color);
	LCD_DrawPoint(x+1,y+1,color);	 	  	
}

/******************************************************************************
      º¯ÊýËµÃ÷£º»­Ïß
      Èë¿ÚÊý¾Ý£ºx1,y1   ÆðÊ¼×ø±ê
                x2,y2   ÖÕÖ¹×ø±ê
                color   ÏßµÄÑÕÉ«
      ·µ»ØÖµ£º  ÎÞ
******************************************************************************/
void LCD_DrawRoughLine(uint16_t x1,uint16_t y1,uint16_t x2,uint16_t y2,uint16_t color)
{
	uint16_t t; 
	int xerr=0,yerr=0,delta_x,delta_y,distance;
	int incx,incy,uRow,uCol;
	delta_x=x2-x1; //¼ÆËã×ø±êÔöÁ¿ 
	delta_y=y2-y1;
	uRow=x1;//»­ÏßÆðµã×ø±ê
	uCol=y1;
	if(delta_x>0)incx=1; //ÉèÖÃµ¥²½·½Ïò 
	else if (delta_x==0)incx=0;//´¹Ö±Ïß 
	else {incx=-1;delta_x=-delta_x;}
	if(delta_y>0)incy=1;
	else if (delta_y==0)incy=0;//Ë®Æ½Ïß 
	else {incy=-1;delta_y=-delta_y;}
	if(delta_x>delta_y)distance=delta_x; //Ñ¡È¡»ù±¾ÔöÁ¿×ø±êÖá 
	else distance=delta_y;
	for(t=0;t<distance+1;t++)
	{
		TP_Draw_Big_Point(uRow,uCol,color);//»­µã
		xerr+=delta_x;
		yerr+=delta_y;
		if(xerr>distance)
		{
			xerr-=distance;
			uRow+=incx;
		}
		if(yerr>distance)
		{
			yerr-=distance;
			uCol+=incy;
		}
	}
}
//////////////////////////////////////////////////////////////////////////////////		  
//´¥Ãþ°´¼üÉ¨Ãè
//tp:0,ÆÁÄ»×ø±ê;1,ÎïÀí×ø±ê(Ð£×¼µÈÌØÊâ³¡ºÏÓÃ)
//·µ»ØÖµ:µ±Ç°´¥ÆÁ×´Ì¬.
//0,´¥ÆÁÎÞ´¥Ãþ;1,´¥ÆÁÓÐ´¥Ãþ
uint8_t TP_Scan(uint8_t tp)
{			   
	if(PEN==0)//ÓÐ°´¼ü°´ÏÂ
	{
		if(tp)
		{
			TP_Read_XY2(&tp_dev.x[0],&tp_dev.y[0]);//¶ÁÈ¡ÎïÀí×ø±ê
		}
		else if(TP_Read_XY2(&tp_dev.x[0],&tp_dev.y[0]))//¶ÁÈ¡ÆÁÄ»×ø±ê
		{
	 		tp_dev.x[0]=tp_dev.xfac*tp_dev.x[0]+tp_dev.xoff;//½«½á¹û×ª»»ÎªÆÁÄ»×ø±ê
			tp_dev.y[0]=tp_dev.yfac*tp_dev.y[0]+tp_dev.yoff;  
	 	}
	 	
		if((tp_dev.sta&TP_PRES_DOWN)==0)//Ö®Ç°Ã»ÓÐ±»°´ÏÂ
		{	
			tp_dev.sta=TP_PRES_DOWN|TP_CATH_PRES;//°´¼ü°´ÏÂ  
			tp_dev.x[4]=tp_dev.x[0];//¼ÇÂ¼µÚÒ»´Î°´ÏÂÊ±µÄ×ø±ê
			tp_dev.y[4]=tp_dev.y[0];  	   			 
		}
	}
	else
	{
		if(tp_dev.sta&TP_PRES_DOWN)//Ö®Ç°ÊÇ±»°´ÏÂµÄ
		{
			tp_dev.sta&=~(1<<7);//±ê¼Ç°´¼üËÉ¿ª
		}
		else//Ö®Ç°¾ÍÃ»ÓÐ±»°´ÏÂ
		{
			tp_dev.x[4]=0;
			tp_dev.y[4]=0;
			tp_dev.x[0]=0xffff;
			tp_dev.y[0]=0xffff;
		}
	}
	
	return tp_dev.sta&TP_PRES_DOWN;//·µ»Øµ±Ç°µÄ´¥ÆÁ×´Ì¬
}


//////////////////////////////////////////////////////////////////////////	 
//±£´æÔÚEEPROMÀïÃæµÄµØÖ·Çø¼ä»ùÖ·,Õ¼ÓÃ14¸ö×Ö½Ú(RANGE:SAVE_ADDR_BASE~SAVE_ADDR_BASE+13)
#define SAVE_ADDR_BASE 40
//±£´æÐ£×¼²ÎÊý										    
void TP_Save_Adjdata(void)
{
	#if 0
	AT24CXX_Write(SAVE_ADDR_BASE,(uint8_t*)&tp_dev.xfac,14);	//Ç¿ÖÆ±£´æ&tp_dev.xfacµØÖ·¿ªÊ¼µÄ14¸ö×Ö½ÚÊý¾Ý£¬¼´±£´æµ½tp_dev.touchtype
 	AT24CXX_WriteOneByte(SAVE_ADDR_BASE+14,DFT_SCAN_DIR);		//ÔÚ×îºó£¬Ð´DFT_SCAN_DIR±ê¼ÇÐ£×¼·½Ïò
	#endif
	
	#if 1
	{
		uint8_t *buff;
		uint8_t data = DFT_SCAN_DIR;
		
		buff = (uint8_t*)&(tp_dev.xfac);
		HAL_I2C_Mem_Write(&hi2c1, 0xA0, SAVE_ADDR_BASE, I2C_MEMADD_SIZE_8BIT, buff,  14, 100);
		HAL_I2C_Mem_Write(&hi2c1, 0xA0, SAVE_ADDR_BASE+14, I2C_MEMADD_SIZE_8BIT, &data,  1, 100);
		
		{
			uint8_t i,j;
			uint8_t *ptr;
			printf("\nSaved data:");
			ptr = (uint8_t*)&(tp_dev.xfac); 
			for(i=0;i<15;i++)
			{
				j = *(ptr+i);
				printf("\t0x%02X, ",j);
			}
		}
	}
	#endif
}

//µÃµ½±£´æÔÚEEPROMÀïÃæµÄÐ£×¼Öµ
//·µ»ØÖµ£º1£¬³É¹¦»ñÈ¡Êý¾Ý
//        0£¬»ñÈ¡Ê§°Ü£¬ÒªÖØÐÂÐ£×¼
uint8_t TP_Get_Adjdata(void)
{	
	uint8_t i;
	uint8_t readbuf[20];
	uint8_t *ptr;
	
	#if 0
	uint8_t temp;
	temp=AT24CXX_ReadOneByte(SAVE_ADDR_BASE+14);//¶ÁÈ¡±ê¼Ç×Ö,¿´ÊÇ·ñÐ£×¼¹ý£¡ 		 
	if(temp==DFT_SCAN_DIR)//´¥ÃþÆÁÒÑ¾­Ð£×¼¹ýÁË			   
 	{ 
		AT24CXX_Read(SAVE_ADDR_BASE,(uint8_t*)&tp_dev.xfac,14);//¶ÁÈ¡Ö®Ç°±£´æµÄÐ£×¼Êý¾Ý  
		return 1;	 
	}
	#else
	HAL_I2C_Mem_Read(&hi2c1, 0xA0, SAVE_ADDR_BASE+14, I2C_MEMADD_SIZE_8BIT, readbuf,  1, 100);
	if(readbuf[0] == DFT_SCAN_DIR)
	{
		//AT24CXX_Read(SAVE_ADDR_BASE,(uint8_t*)&tp_dev.xfac,14);
		HAL_I2C_Mem_Read(&hi2c1, 0xA0, SAVE_ADDR_BASE, I2C_MEMADD_SIZE_8BIT, readbuf,  14, 100);
		
		ptr = (uint8_t*)&(tp_dev.xfac);
		
		for(i=0;i<14;i++)
		{
			*(ptr+i) = readbuf[i];
		}
		// 
		printf("\nTouch parameter:%f,%d,\t%f,%d,",tp_dev.xfac,tp_dev.xoff,tp_dev.yfac,tp_dev.yoff);
		{
			uint8_t i,j;
			uint8_t *ptr;
			printf("\nRead data:");
			ptr = (uint8_t*)&(tp_dev.xfac); 
			for(i=0;i<15;i++)
			{
				j = *(ptr+i);
				printf("\t0x%02X, ",j);
			}
		}
		return 1;
	}
	#endif
	
	return 0;
}	 

//´¥ÃþÆÁÐ£×¼´úÂë
//µÃµ½ËÄ¸öÐ£×¼²ÎÊý
void TP_Adjust(void)
{								 
	uint16_t pos_temp[4][2];//×ø±ê»º´æÖµ
	uint8_t  cnt=0;	
	uint16_t d1,d2;
	uint32_t tem1,tem2;
	double fac;
 	cnt=0;
 	LCD_Fill(0,0,lcddev.width,lcddev.height,WHITE);//ÇåÆÁ   
	LCD_ShowString(5,40,"Please adjustment the screen.",RED,WHITE,16,0);//ÏÔÊ¾ÌáÊ¾ÐÅÏ¢
	TP_Drow_Touch_Point(20,20,RED);//»­µã1 
	printf("\nSet LcdPoint0 (20,20),");
	tp_dev.sta=0;//Ïû³ý´¥·¢ÐÅºÅ 
	tp_dev.xfac=0;//xfacÓÃÀ´±ê¼ÇÊÇ·ñÐ£×¼¹ý,ËùÒÔÐ£×¼Ö®Ç°±ØÐëÇåµô!ÒÔÃâ´íÎó	 
	while(1)//Èç¹ûÁ¬Ðø10ÃëÖÓÃ»ÓÐ°´ÏÂ,Ôò×Ô¶¯ÍË³ö
	{
		tp_dev.scan(1);//É¨ÃèÎïÀí×ø±ê
		if((tp_dev.sta&0xc0)==TP_CATH_PRES)//°´¼ü°´ÏÂÁËÒ»´Î(´ËÊ±°´¼üËÉ¿ªÁË.)
		{	
			tp_dev.sta&=~(1<<6);//±ê¼Ç°´¼üÒÑ¾­±»´¦Àí¹ýÁË.
			
			pos_temp[cnt][0]=tp_dev.x[0];
			pos_temp[cnt][1]=tp_dev.y[0];
			printf("\nGet TouchPoint%d (%d,%d),",cnt,pos_temp[cnt][0],pos_temp[cnt][1]);
			cnt++;
			switch(cnt)
			{	
				case 1:						 
					TP_Drow_Touch_Point(20,20,WHITE);				//Çå³ýµã1 
					TP_Drow_Touch_Point(lcddev.width-20,20,RED);	//»­µã2
					printf("\nSet LcdPoint%d (%d,20),",cnt,lcddev.width-20);
					break;
				case 2:
 					TP_Drow_Touch_Point(lcddev.width-20,20,WHITE);	//Çå³ýµã2
					TP_Drow_Touch_Point(20,lcddev.height-20,RED);	//»­µã3
					printf("\nSet LcdPoint%d (20,%d),",cnt,lcddev.height-20);
					break;
				case 3:
 					TP_Drow_Touch_Point(20,lcddev.height-20,WHITE);			//Çå³ýµã3
 					TP_Drow_Touch_Point(lcddev.width-20,lcddev.height-20,RED);	//»­µã4
 					printf("\nSet LcdPoint%d (%d,%d),",cnt,lcddev.width-20,lcddev.height-20);
					break;
				case 4:	 //È«²¿ËÄ¸öµãÒÑ¾­µÃµ½
	    		    //¶Ô±ßÏàµÈ
					tem1=abs(pos_temp[0][0]-pos_temp[1][0]);//x1-x2
					tem2=abs(pos_temp[0][1]-pos_temp[1][1]);//y1-y2
					tem1*=tem1;
					tem2*=tem2;
					d1=sqrt(tem1+tem2);//µÃµ½1,2µÄ¾àÀë
					
					tem1=abs(pos_temp[2][0]-pos_temp[3][0]);//x3-x4
					tem2=abs(pos_temp[2][1]-pos_temp[3][1]);//y3-y4
					tem1*=tem1;
					tem2*=tem2;
					d2=sqrt(tem1+tem2);//µÃµ½3,4µÄ¾àÀë
					fac=(float)d1/d2;
					if(fac<0.95||fac>1.05||d1==0||d2==0)//²»ºÏ¸ñ
					{
						cnt=0;
 				    	TP_Drow_Touch_Point(lcddev.width-20,lcddev.height-20,WHITE);	//Çå³ýµã4
   	 					TP_Drow_Touch_Point(20,20,RED);								//»­µã1
						LCD_ShowString(5,40,"Touch Adjust Filed!          ",RED,WHITE,16,0);//Ð£ÕýÊ§°ÜÌáÊ¾
						LCD_ShowString(5,60,"Please Adjust Again!         ",RED,WHITE,16,0);//Ð£ÕýÊ§°ÜÌáÊ¾
						delay_ms(1000);
 						continue;
					}
					tem1=abs(pos_temp[0][0]-pos_temp[2][0]);//x1-x3
					tem2=abs(pos_temp[0][1]-pos_temp[2][1]);//y1-y3
					tem1*=tem1;
					tem2*=tem2;
					d1=sqrt(tem1+tem2);//µÃµ½1,3µÄ¾àÀë
					
					tem1=abs(pos_temp[1][0]-pos_temp[3][0]);//x2-x4
					tem2=abs(pos_temp[1][1]-pos_temp[3][1]);//y2-y4
					tem1*=tem1;
					tem2*=tem2;
					d2=sqrt(tem1+tem2);//µÃµ½2,4µÄ¾àÀë
					fac=(float)d1/d2;
					if(fac<0.95||fac>1.05)//²»ºÏ¸ñ
					{
						cnt=0;
 				    	TP_Drow_Touch_Point(lcddev.width-20,lcddev.height-20,WHITE);	//Çå³ýµã4
   	 					TP_Drow_Touch_Point(20,20,RED);								//»­µã1
						LCD_ShowString(5,40,"Touch Adjust Filed!          ",RED,WHITE,16,0);//Ð£ÕýÊ§°ÜÌáÊ¾
						LCD_ShowString(5,60,"Please Adjust Again!         ",RED,WHITE,16,0);//Ð£ÕýÊ§°ÜÌáÊ¾
						delay_ms(1000);
						continue;
					}//ÕýÈ·ÁË
								   
					//¶Ô½ÇÏßÏàµÈ
					tem1=abs(pos_temp[1][0]-pos_temp[2][0]);//x1-x3
					tem2=abs(pos_temp[1][1]-pos_temp[2][1]);//y1-y3
					tem1*=tem1;
					tem2*=tem2;
					d1=sqrt(tem1+tem2);//µÃµ½1,4µÄ¾àÀë
	
					tem1=abs(pos_temp[0][0]-pos_temp[3][0]);//x2-x4
					tem2=abs(pos_temp[0][1]-pos_temp[3][1]);//y2-y4
					tem1*=tem1;
					tem2*=tem2;
					d2=sqrt(tem1+tem2);//µÃµ½2,3µÄ¾àÀë
					fac=(float)d1/d2;
					if(fac<0.95||fac>1.05)//²»ºÏ¸ñ
					{
						cnt=0;
 				    	TP_Drow_Touch_Point(lcddev.width-20,lcddev.height-20,WHITE);	//Çå³ýµã4
   	 					TP_Drow_Touch_Point(20,20,RED);								//»­µã1
						LCD_ShowString(5,40,"Touch Adjust Filed!          ",RED,WHITE,16,0);//Ð£ÕýÊ§°ÜÌáÊ¾
						LCD_ShowString(5,60,"Please Adjust Again!         ",RED,WHITE,16,0);//Ð£ÕýÊ§°ÜÌáÊ¾
						delay_ms(1000);
 							continue;
					}//ÕýÈ·ÁË
					//¼ÆËã½á¹û
					tp_dev.xfac=(float)(lcddev.width-40)/(pos_temp[1][0]-pos_temp[0][0]);//µÃµ½xfac		 
					tp_dev.xoff=(lcddev.width-tp_dev.xfac*(pos_temp[1][0]+pos_temp[0][0]))/2;//µÃµ½xoff
						  
					tp_dev.yfac=(float)(lcddev.height-40)/(pos_temp[2][1]-pos_temp[0][1]);//µÃµ½yfac
					tp_dev.yoff=(lcddev.height-tp_dev.yfac*(pos_temp[2][1]+pos_temp[0][1]))/2;//µÃµ½yoff  

					printf("\nTouch parameter:%f,%d,\t%f,%d,",tp_dev.xfac,tp_dev.xoff,tp_dev.yfac,tp_dev.yoff);
					
					TP_Drow_Touch_Point(lcddev.width-20,lcddev.height-20,WHITE);	//Çå³ýµã4
					LCD_ShowString(5,40,"Touch Screen Adjust OK!      ",RED,WHITE,16,0);//Ð£ÕýÍê³É
					LCD_ShowString(5,60,"                             ",RED,WHITE,16,0);//Çå³ýÎÄ×Ö
					delay_ms(1000);
 					LCD_ShowString(5,40,"                       ",RED,WHITE,16,0);//Çå³ýÎÄ×Ö
					TP_Save_Adjdata();////±£´æÐ£×¼²ÎÊý	
					return;//Ð£ÕýÍê³É				 
			}
		}
 	}
}	
//´¥ÃþÆÁ³õÊ¼»¯  		    
uint8_t TP_Init(void)
{
	#if 0
  GPIO_InitTypeDef  GPIO_InitStructure;
   	 	
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOB|RCC_AHB1Periph_GPIOC|RCC_AHB1Periph_GPIOF, ENABLE);	 //Ê¹ÄÜPB,PF¶Ë¿ÚÊ±ÖÓ
		
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_1|GPIO_Pin_2;				 // PB1¶Ë¿ÚÅäÖÃ
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN;//ÆÕÍ¨Êä³öÄ£Ê½
  GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;//ÍÆÍìÊä³ö
  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz;//100MHz
  GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;//ÉÏÀ­
  GPIO_Init(GPIOB, &GPIO_InitStructure);//³õÊ¼»¯ //PB15 ÍÆÍìÊä³ö,¿ØÖÆ±³¹â
	GPIO_SetBits(GPIOB,GPIO_Pin_1|GPIO_Pin_2);//ÉÏÀ­
		
  GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0;				 // PB2¶Ë¿ÚÅäÖÃ
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;//ÊäÈë
	GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;//ÍÆÍìÊä³ö
  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz;//100MHz
  GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;//ÉÏÀ­
  GPIO_Init(GPIOB, &GPIO_InitStructure);//³õÊ¼»¯ //PB15 ÍÆÍìÊä³ö,¿ØÖÆ±³¹â
	GPIO_SetBits(GPIOB,GPIO_Pin_0);//ÉÏÀ­		
		
  GPIO_InitStructure.GPIO_Pin = GPIO_Pin_13;				 // PB2¶Ë¿ÚÅäÖÃ
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;//ÊäÈë
	GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;//ÍÆÍìÊä³ö
  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz;//100MHz
  GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;//ÉÏÀ­
  GPIO_Init(GPIOC, &GPIO_InitStructure);//³õÊ¼»¯ //PB15 ÍÆÍìÊä³ö,¿ØÖÆ±³¹â
	GPIO_SetBits(GPIOC,GPIO_Pin_0);//ÉÏÀ­		
		
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_11;				 // F9£¬PF11¶Ë¿ÚÅäÖÃ
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;//ÆÕÍ¨Êä³öÄ£Ê½
  GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;//ÍÆÍìÊä³ö
  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz;//100MHz
  GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;//ÉÏÀ­
  GPIO_Init(GPIOF, &GPIO_InitStructure);//³õÊ¼»¯ //PB15 ÍÆÍìÊä³ö,¿ØÖÆ±³¹â
	GPIO_SetBits(GPIOF, GPIO_Pin_11);//ÉÏÀ­

	TP_Read_XY(&tp_dev.x[0],&tp_dev.y[0]);//µÚÒ»´Î¶ÁÈ¡³õÊ¼»¯	 
	AT24CXX_Init();			//³õÊ¼»¯24CXX
	if(TP_Get_Adjdata())return 0;//ÒÑ¾­Ð£×¼
	else			  		//Î´Ð£×¼?
	{ 										    
		TP_Adjust();  		//ÆÁÄ»Ð£×¼  
	}			
	TP_Get_Adjdata();
	#endif
	return 1;
}



#if 1
// Maybe XPT2046 is not SPI communation;
// So bellow will maybe not standard SPI action.
uint16_t lastpos[2];

uint8_t Usr_TP_Init(void)
{	

	GPIO_InitTypeDef GPIO_InitStruct = {0};
	
	__HAL_RCC_GPIOB_CLK_ENABLE();
	__HAL_RCC_GPIOC_CLK_ENABLE();
	__HAL_RCC_GPIOF_CLK_ENABLE();
	
	// Set SPI_CS pin;
	GPIO_InitStruct.Pin = DEF_SPI1_CS_PIN;
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
	GPIO_InitStruct.Pull = GPIO_PULLUP;
	HAL_GPIO_Init(DEF_SPI1_CS_PORT,&GPIO_InitStruct);
	HAL_GPIO_WritePin(DEF_SPI1_CS_PORT, DEF_SPI1_CS_PIN, GPIO_PIN_SET);
	
	// Set SPI_CLK pin;
	GPIO_InitStruct.Pin = DEF_SPI1_CLK_PIN;
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
	GPIO_InitStruct.Pull = GPIO_PULLUP;
	HAL_GPIO_Init(DEF_SPI1_CLK_PORT,&GPIO_InitStruct);
	HAL_GPIO_WritePin(DEF_SPI1_CLK_PORT, DEF_SPI1_CLK_PIN, GPIO_PIN_SET);
	
	// Set SPI_MOSI pin;
	GPIO_InitStruct.Pin = DEF_SPI1_MOSI_PIN;
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
	GPIO_InitStruct.Pull = GPIO_PULLUP;
	HAL_GPIO_Init(DEF_SPI1_MOSI_PORT,&GPIO_InitStruct);
	HAL_GPIO_WritePin(DEF_SPI1_MOSI_PORT, DEF_SPI1_MOSI_PIN, GPIO_PIN_SET);

	// Set SPI_MISO pin;
	GPIO_InitStruct.Pin = DEF_SPI1_MISO_PIN;
	GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
	GPIO_InitStruct.Pull = GPIO_PULLUP;
	HAL_GPIO_Init(DEF_SPI1_MISO_PORT,&GPIO_InitStruct);
	HAL_GPIO_WritePin(DEF_SPI1_MISO_PORT, DEF_SPI1_MISO_PIN, GPIO_PIN_SET);
	
	// Set Touch_Pen Pin;
	GPIO_InitStruct.Pin = DEF_TP_PEN_PIN;
	GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
	GPIO_InitStruct.Pull = GPIO_PULLUP;
	HAL_GPIO_Init(DEF_TP_PEN_PORT,&GPIO_InitStruct);
	HAL_GPIO_WritePin(DEF_TP_PEN_PORT, DEF_TP_PEN_PIN, GPIO_PIN_SET);
	
	#if 1
	TP_Read_XY(&tp_dev.x[0],&tp_dev.y[0]);//µÚÒ»´Î¶ÁÈ¡³õÊ¼»¯	 
	//AT24CXX_Init(); 		//³õÊ¼»¯24CXX
	if(1 == TP_Get_Adjdata())
	{
		printf("\nTouch had parameters.");
		return 0;//ÒÑ¾­Ð£×¼
	}
	else					//Î´Ð£×¼?
	{	
		printf("\nTouch no parameters. So need calibration touchpad. ");
		TP_Adjust();		//ÆÁÄ»Ð£×¼	
	}
	
	TP_Get_Adjdata();	
	#endif
	
	lastpos[0] = 0xffff;
	
	return 1;
}

uint8_t Usr_TP_Flag = 0;



void Usr_TP_Main(void)
{
	
	//while(1)
	{	
		tp_dev.scan(0);
		
		if(tp_dev.sta&TP_PRES_DOWN)
		{	
			//tx_thread_sleep(1);
			if(tp_dev.x[0]<lcddev.width&&tp_dev.y[0]<lcddev.height)
			{	
				if(lastpos[0]==0XFFFF)
				{
					lastpos[0]=tp_dev.x[0];
					lastpos[1]=tp_dev.y[0];
				}
				//LCD_DrawRoughLine(lastpos[0],lastpos[1],tp_dev.x[0],tp_dev.y[0],RED);//����
				//LCD_DrawPoint(tp_dev.x[0],tp_dev.y[0],RED);
				TP_Draw_Big_Point(tp_dev.x[0],tp_dev.y[0],RED);
				
				lastpos[0]=tp_dev.x[0];
				lastpos[1]=tp_dev.y[0];
				
				Usr_TP_Flag = 1;
				
			}
		}
  	}
}



#endif





#endif



