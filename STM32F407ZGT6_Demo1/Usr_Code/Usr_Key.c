#ifndef __USR_KEY_C__
#define __USR_KEY_C__

//#include "stm32l4xx_hal.h"
#include "stm32f4xx_hal.h"

#include "lwbtn_opt.h"
#include "lwbtn/lwbtn.h"


#include <stdint.h>
#include "Usr_Config.h"
#include "Usr_Comm.h"
#include "Usr_Key.h"
#include "Usr_Led.h"

#include "lv_conf.h"
#include "lvgl.h"
#include "lv_textarea.h"

#include "Usr_LvglTask.h"


uint8_t Usr_KeyCode1 = 0;
uint8_t Usr_KeyCode2 = 0;
uint8_t Usr_KeyCode3 = 0;

uint8_t Flg_Evt_Key1 = 0;
uint8_t Flg_Evt_Key2 = 0;
uint8_t Flg_Evt_Key3 = 0;


#if(defined(DEF_USE_LWBTN_LIB)&&(DEF_USE_LWBTN_LIB==1))

lwbtn_btn_t btns[3];

uint8_t btn1_get_state(void)
//uint8_t btn1_get_state(struct lwbtn* lwobj, struct lwbtn_btn* btn)
{
	//lwobj = lwobj;
	//btn = btn;
	
	if(GPIO_PIN_RESET==HAL_GPIO_ReadPin(DEF_KEY1_PORT, DEF_KEY1_PIN))
	{
		return 1;
	}
	else
	{
		return 0;
	}
}

uint8_t btn2_get_state(void)
{
	if(GPIO_PIN_RESET==HAL_GPIO_ReadPin(DEF_KEY2_PORT, DEF_KEY2_PIN))
	{
		return 1;
	}
	else
	{
		return 0;
	}
}

uint8_t btn3_get_state(void)
{
	

	#if(defined(DEF_BOARD_TYPE)&&(DEF_BOARD_TYPE==BOARD_TYPE_ALI_DEVKIT))
	if(GPIO_PIN_RESET==HAL_GPIO_ReadPin(DEF_KEY3_PORT, DEF_KEY3_PIN))
	{
		return 1;
	}
	else
	{
		return 0;
	}
	#endif
	
	#if(defined(DEF_BOARD_TYPE)&&(DEF_BOARD_TYPE==BOARD_TYPE_F407_ZJY))
	if(GPIO_PIN_SET==HAL_GPIO_ReadPin(DEF_KEY3_PORT, DEF_KEY3_PIN))
	{
		return 1;
	}
	else
	{
		return 0;
	}
	#endif
}

lwbtn_evt_fn ptr_btn1_func;

uint8_t Usr_Flg_Key1 = 0;
uint8_t Usr_Flg_Key2 = 0;
uint8_t Usr_Flg_Key3 = 0;

void btn1_evt_fn(struct lwbtn* lwobj, struct lwbtn_btn* btn, lwbtn_evt_t evt)
{
	lwobj = lwobj;
	btn = btn;
	
	if(btn == &btns[0])
	{
		switch(evt)
		{
			
			case LWBTN_EVT_ONPRESS:		/*!< On press event - sent when valid press is detected (after debounce if enabled) */
			{
				printf("\nKey1 Pressed.");
				
				#if 1
				HAL_GPIO_WritePin(DEF_LED1_PORT, DEF_LED1_PIN, GPIO_PIN_RESET);
				#endif
				
				#if 0
				Usr_LedSt_Set(0, DEF_LED_MODE_CONST_ON, 1000, 1000);
				Usr_LedSt_Set(1, DEF_LED_MODE_CONST_OFF, 1000, 1000);
				Usr_LedSt_Set(2, DEF_LED_MODE_CONST_OFF, 1000, 1000);
				#endif
				
				Usr_Flg_Key1 = 1;
				
				#if(defined(DEF_GUI_DESIGN_TYPE	)&&(DEF_GUI_DESIGN_TYPE==GUI_HANDCRAFT))
				{
					lv_label_set_text(label1_obj, "Key1 DN");
					
					lv_textarea_set_text(textarea1_obj,"Key1 DN");
				}
				#endif
			}
			break;
			
			case LWBTN_EVT_ONRELEASE:	/*!< On release event - sent when valid release event is detected (from active to inactive) */
			{
				printf("\nKey1 Released.");
				
				#if 1
				HAL_GPIO_WritePin(DEF_LED1_PORT, DEF_LED1_PIN, GPIO_PIN_SET);
				#endif
				
				#if 0
				Usr_LedSt_Set(0, DEF_LED_MODE_BLINK, 1500, 500);
				Usr_LedSt_Set(1, DEF_LED_MODE_CONST_OFF, 1000, 1000);
				Usr_LedSt_Set(2, DEF_LED_MODE_CONST_ON, 1000, 1000);
				#endif
				
				#if 0
				Usr_LedSt_Set(0, DEF_LED_MODE_CONST_OFF, 1000, 1000);
				Usr_LedSt_Set(1, DEF_LED_MODE_CONST_OFF, 1000, 1000);
				Usr_LedSt_Set(2, DEF_LED_MODE_CONST_OFF, 1000, 1000);
				#endif
				
				Usr_Flg_Key1 = 0;
				
				#if(defined(DEF_GUI_DESIGN_TYPE	)&&(DEF_GUI_DESIGN_TYPE==GUI_HANDCRAFT))
				{
					lv_label_set_text(label1_obj, "Key1 UP");
					
					lv_textarea_set_text(textarea1_obj,"Key1 UP");
				}
				#endif
			}
			break;
			
			#if LWBTN_CFG_USE_CLICK || __DOXYGEN__
	    	case LWBTN_EVT_ONCLICK:		/*!< On Click event - sent when valid sequence of on-press and on-release events occurs */
			{

			}
			break;
			#endif                 /* LWBTN_CFG_USE_CLICK || __DOXYGEN__ */

			#if LWBTN_CFG_USE_KEEPALIVE || __DOXYGEN__
			case LWBTN_EVT_KEEPALIVE:	/*!< Keep alive event - sent periodically when button is active */
			{

			}
			break;
			#endif

			default:
			
			break;
		}
	}
	
	if(btn == &btns[1])
	{
		switch(evt)
		{
			
			case LWBTN_EVT_ONPRESS:		/*!< On press event - sent when valid press is detected (after debounce if enabled) */
			{
				printf("\nKey2 Pressed.");
				
				#if 1
				HAL_GPIO_WritePin(DEF_LED2_PORT, DEF_LED2_PIN, GPIO_PIN_RESET);
				#endif
				
				#if 0
				Usr_LedSt_Set(0, DEF_LED_MODE_CONST_OFF, 1000, 1000);
				Usr_LedSt_Set(1, DEF_LED_MODE_CONST_ON, 1000, 1000);
				Usr_LedSt_Set(2, DEF_LED_MODE_CONST_OFF, 1000, 1000);
				#endif
				
				Usr_Flg_Key2 = 1;
				
				#if(defined(DEF_GUI_DESIGN_TYPE	)&&(DEF_GUI_DESIGN_TYPE==GUI_HANDCRAFT))
				{
					lv_label_set_text(label2_obj, "Key2 DN");
					
					lv_textarea_set_text(textarea2_obj,"Key2 DN");
				}
				#endif
			}
			break;
			
			case LWBTN_EVT_ONRELEASE:	/*!< On release event - sent when valid release event is detected (from active to inactive) */
			{
				printf("\nKey2 Releassed.");
				
				#if 1
				HAL_GPIO_WritePin(DEF_LED2_PORT, DEF_LED2_PIN, GPIO_PIN_SET);
				#endif

				#if 0
				Usr_LedSt_Set(0, DEF_LED_MODE_BLINK, 50, 1500);
				Usr_LedSt_Set(1, DEF_LED_MODE_BLINK, 1000, 1000);
				Usr_LedSt_Set(2, DEF_LED_MODE_BLINK, 1500, 500);
				#endif

				#if 0
				Usr_LedSt_Set(0, DEF_LED_MODE_CONST_OFF, 1000, 1000);
				Usr_LedSt_Set(1, DEF_LED_MODE_CONST_OFF, 1000, 1000);
				Usr_LedSt_Set(2, DEF_LED_MODE_CONST_OFF, 1000, 1000);
				#endif
				
				Usr_Flg_Key2 = 0;
				
				#if(defined(DEF_GUI_DESIGN_TYPE	)&&(DEF_GUI_DESIGN_TYPE==GUI_HANDCRAFT))
				{
					lv_label_set_text(label2_obj, "Key2 UP");
					
					lv_textarea_set_text(textarea2_obj,"Key2 UP");
				}
				#endif
			}
			break;
			
			#if LWBTN_CFG_USE_CLICK || __DOXYGEN__
	    	case LWBTN_EVT_ONCLICK:		/*!< On Click event - sent when valid sequence of on-press and on-release events occurs */
			{

			}
			break;
			#endif                 /* LWBTN_CFG_USE_CLICK || __DOXYGEN__ */

			#if LWBTN_CFG_USE_KEEPALIVE || __DOXYGEN__
			case LWBTN_EVT_KEEPALIVE:	/*!< Keep alive event - sent periodically when button is active */
			{

			}
			break;
			#endif

			default:
			
			break;
		}
	}
	if(btn == &btns[2])
	{
		switch(evt)
		{
			
			case LWBTN_EVT_ONPRESS:		/*!< On press event - sent when valid press is detected (after debounce if enabled) */
			{
				printf("\nKey3 Pressed.");
				
				#if 0
				HAL_GPIO_WritePin(DEF_LED3_PORT, DEF_LED3_PIN, GPIO_PIN_RESET);
				#endif
				
				#if 1
				HAL_GPIO_WritePin(DEF_LED1_PORT, DEF_LED1_PIN, GPIO_PIN_RESET);
				HAL_GPIO_WritePin(DEF_LED2_PORT, DEF_LED2_PIN, GPIO_PIN_RESET);
				#endif
				
				#if 0
				Usr_LedSt_Set(0, DEF_LED_MODE_CONST_OFF, 1000, 1000);
				Usr_LedSt_Set(1, DEF_LED_MODE_CONST_OFF, 1000, 1000);
				Usr_LedSt_Set(2, DEF_LED_MODE_CONST_ON, 1000, 1000);
				#endif
				
				Usr_Flg_Key3 = 1;
				
				#if(defined(DEF_GUI_DESIGN_TYPE	)&&(DEF_GUI_DESIGN_TYPE==GUI_HANDCRAFT))
				{
					lv_label_set_text(label3_obj, "Key3 DN");
					
					lv_textarea_set_text(textarea3_obj,"Key3 DN");
					
				}
				#endif
			}
			break;
			
			case LWBTN_EVT_ONRELEASE:	/*!< On release event - sent when valid release event is detected (from active to inactive) */
			{
				printf("\nKey3 Released.");
				
				#if 0
				HAL_GPIO_WritePin(DEF_LED3_PORT, DEF_LED3_PIN, GPIO_PIN_SET);
				#endif
				#if 1
				HAL_GPIO_WritePin(DEF_LED1_PORT, DEF_LED1_PIN, GPIO_PIN_SET);
				HAL_GPIO_WritePin(DEF_LED2_PORT, DEF_LED2_PIN, GPIO_PIN_SET);
				#endif
				
				#if 0
				Usr_LedSt_Set(0, DEF_LED_MODE_CONST_OFF, 1000, 1000);
				Usr_LedSt_Set(1, DEF_LED_MODE_CONST_OFF, 1000, 1000);
				Usr_LedSt_Set(2, DEF_LED_MODE_CONST_OFF, 1000, 1000);
				#endif
				
				#if 0
				Usr_LedSt_Set(0, DEF_LED_MODE_CONST_OFF, 1000, 1000);
				Usr_LedSt_Set(1, DEF_LED_MODE_CONST_OFF, 1000, 1000);
				Usr_LedSt_Set(2, DEF_LED_MODE_CONST_OFF, 1000, 1000);
				#endif
				
				Usr_Flg_Key3 = 0;
				
				#if(defined(DEF_GUI_DESIGN_TYPE	)&&(DEF_GUI_DESIGN_TYPE==GUI_HANDCRAFT))
				{
					lv_label_set_text(label3_obj, "Key3 UP");
					
					lv_textarea_set_text(textarea3_obj,"Key3 UP");
				}
				#endif
			}
			break;
			
			#if LWBTN_CFG_USE_CLICK || __DOXYGEN__
	    	case LWBTN_EVT_ONCLICK:		/*!< On Click event - sent when valid sequence of on-press and on-release events occurs */
			{

			}
			break;
			#endif                 /* LWBTN_CFG_USE_CLICK || __DOXYGEN__ */

			#if LWBTN_CFG_USE_KEEPALIVE || __DOXYGEN__
			case LWBTN_EVT_KEEPALIVE:	/*!< Keep alive event - sent periodically when button is active */
			{

			}
			break;
			#endif

			default:
			
			break;
		}
	}
}
	
#endif


void Usr_Key_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStruct = {0};
	
	__HAL_RCC_GPIOE_CLK_ENABLE();
	
	GPIO_InitStruct.Pin = DEF_KEY1_PIN;
	GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
	GPIO_InitStruct.Pull = GPIO_PULLUP;
	HAL_GPIO_Init(DEF_KEY1_PORT,&GPIO_InitStruct);

	
	GPIO_InitStruct.Pin = DEF_KEY2_PIN;
	GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
	GPIO_InitStruct.Pull = GPIO_PULLUP;
	HAL_GPIO_Init(DEF_KEY2_PORT,&GPIO_InitStruct);

	#if(defined(DEF_BOARD_TYPE)&&(DEF_BOARD_TYPE==BOARD_TYPE_ALI_DEVKIT))
	GPIO_InitStruct.Pin = DEF_KEY3_PIN;
	GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
	GPIO_InitStruct.Pull = GPIO_PULLUP;
	HAL_GPIO_Init(DEF_KEY3_PORT,&GPIO_InitStruct);
	#endif
	
	#if(defined(DEF_BOARD_TYPE)&&(DEF_BOARD_TYPE==BOARD_TYPE_F407_ZJY))
	GPIO_InitStruct.Pin = DEF_KEY3_PIN;
	GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
	GPIO_InitStruct.Pull = GPIO_PULLDOWN;
	HAL_GPIO_Init(DEF_KEY3_PORT,&GPIO_InitStruct);
	#endif
	
	
	#if(defined(DEF_USE_LWBTN_LIB)&&(DEF_USE_LWBTN_LIB==1))
	ptr_btn1_func = btn1_evt_fn;
	
	#if(defined(LWBTN_CFG_GET_STATE_MODE)&&(LWBTN_CFG_GET_STATE_MODE == LWBTN_GET_STATE_MODE_MANUAL))
	lwbtn_init_ex(NULL, btns, sizeof(btns) / sizeof(btns[0]), NULL, ptr_btn1_func);
	#endif
	
	#if !(defined(LWBTN_CFG_GET_STATE_MODE)&&(LWBTN_CFG_GET_STATE_MODE == LWBTN_GET_STATE_MODE_MANUAL))
	//lwbtn_init_ex(NULL, btns, sizeof(btns) / sizeof(btns[0]), btn1_get_state, ptr_btn1_func);
	#endif
	
	#endif
}


void Usr_Key_Main(void)
{
	#if 0
	if(GPIO_PIN_RESET==HAL_GPIO_ReadPin(DEF_KEY1_PORT, DEF_KEY1_PIN))
	{
		HAL_GPIO_WritePin(DEF_LED1_PORT, DEF_LED1_PIN, GPIO_PIN_RESET);
	}
	else
	{
		HAL_GPIO_WritePin(DEF_LED1_PORT, DEF_LED1_PIN, GPIO_PIN_SET);
	}

	if(GPIO_PIN_RESET==HAL_GPIO_ReadPin(DEF_KEY2_PORT, DEF_KEY2_PIN))
	{
		HAL_GPIO_WritePin(DEF_LED2_PORT, DEF_LED2_PIN, GPIO_PIN_RESET);
	}
	else
	{
		HAL_GPIO_WritePin(DEF_LED2_PORT, DEF_LED2_PIN, GPIO_PIN_SET);
	}
	
	if(GPIO_PIN_RESET==HAL_GPIO_ReadPin(DEF_KEY3_PORT, DEF_KEY3_PIN))
	{
		HAL_GPIO_WritePin(DEF_LED3_PORT, DEF_LED3_PIN, GPIO_PIN_RESET);
	}
	else
	{
		HAL_GPIO_WritePin(DEF_LED3_PORT, DEF_LED3_PIN, GPIO_PIN_SET);
	}

	#endif
	
	#if(defined(DEF_USE_LWBTN_LIB)&&(DEF_USE_LWBTN_LIB==1))
	if(Flg_EvtMs_10 == 1)
	{
		#if(LWBTN_CFG_GET_STATE_MODE == LWBTN_GET_STATE_MODE_MANUAL)
		if(1 == btn1_get_state())
		{
			lwbtn_set_btn_state(&btns[0], 1);
		}
		else
		{
			lwbtn_set_btn_state(&btns[0], 0);
		}
		if(1 == btn2_get_state())
		{
			lwbtn_set_btn_state(&btns[1], 1);
		}
		else
		{
			lwbtn_set_btn_state(&btns[1], 0);
		}
		if(1 == btn3_get_state())
		{
			lwbtn_set_btn_state(&btns[2], 1);
		}
		else
		{
			lwbtn_set_btn_state(&btns[2], 0);
		}
		#endif
		
		lwbtn_process_ex(NULL, Usr_TickCounter0);
		Flg_EvtMs_10 = 0;
	}
	#endif
}



void Usr_Key_Proc1(void)
{
	
	#if(LWBTN_CFG_GET_STATE_MODE == LWBTN_GET_STATE_MODE_MANUAL)
	if(1 == btn1_get_state())
	{
		lwbtn_set_btn_state(&btns[0], 1);
	}
	else
	{
		lwbtn_set_btn_state(&btns[0], 0);
	}
	if(1 == btn2_get_state())
	{
		lwbtn_set_btn_state(&btns[1], 1);
	}
	else
	{
		lwbtn_set_btn_state(&btns[1], 0);
	}
	if(1 == btn3_get_state())
	{
		lwbtn_set_btn_state(&btns[2], 1);
	}
	else
	{
		lwbtn_set_btn_state(&btns[2], 0);
	}
	#endif
	
	lwbtn_process_ex(NULL, Usr_TickCounter0);
}




#endif






