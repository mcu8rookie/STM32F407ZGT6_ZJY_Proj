#ifndef __USR_LVGLTASK_C__
#define __USR_LVGLTASK_C__

#include "stdint.h"
#include "stdio.h"

#include "Usr_Config.h"
#include "Usr_Comm.h"

#include "lvgl.h"
#include "lv_port_disp.h"
#include "lv_port_indev.h"

#include "Usr_AppTask.h"

#include "Usr_LvglTask.h"


#if(defined(DEF_GUI_DESIGN_TYPE)&&(DEF_GUI_DESIGN_TYPE==GUI_GUIDER))

#include "gui_guider.h"
#include "events_init.h"

#include "lv_event.h"

lv_ui guider_ui;

#endif



#if 0 //(defined(DEF_OS_TYPE)&&(DEF_OS_TYPE==OS_TYPE_FREERTOS))

#include "FreeRTOSConfig.h"
#include "FreeRTOS.h"
#include "task.h"

#include "event_groups.h"



#define DEF_EVTFLG_LVGL			0x80

#if 1
// About LvglTask, Begin;
#define 	TASK_LVGL_NAME	"TASK_LVGL"
#define 	TASK_LVGL_STACK_SIZE	(1024)
uint8_t 	*Task_Lvgl_Para_Ptr = NULL;
#define 	TASK_LVGL_PRIORITY	(10)
StackType_t	Task_Lvgl_Stack[TASK_LVGL_STACK_SIZE];
TaskHandle_t	Task_Lvgl_TaskHandle = NULL;
StaticTask_t	Task_Lvgl_StaticTCB;

uint32_t Task_Lvgl_RunCnt = 0;

#include "event_groups.h"


void Usr_Task_Lvgl_Func(void *ptr)
{
	EventBits_t Task_Lvgl_EvtBits;
	
	ptr = ptr;
	
	printf("\nTask Lvgl Startup.");	
	
	lv_init();
	lv_port_disp_init();
	lv_port_indev_init();
	
	#if 0
	lv_obj_t *checkbox_obj = lv_checkbox_create(lv_scr_act());
	lv_obj_set_size(checkbox_obj,160,30);
	lv_obj_align(checkbox_obj,LV_ALIGN_CENTER,0,0);
	#endif
	
	#if 0
	
	//void lv_100ask_demo_course_2_1_1(void)
	{
	    lv_obj_t * obj = lv_obj_create(lv_scr_act());
	    //lv_obj_set_size(obj, LV_PCT(20), LV_PCT(10));
	    lv_obj_set_size(obj, 200, 50);
	    lv_obj_align(obj, LV_ALIGN_TOP_MID, 0, 0);
		
	    lv_obj_t * label = lv_label_create(obj);
	    lv_label_set_text(label, "Hello, LVGL!");
	    lv_obj_align(label, LV_ALIGN_CENTER, 0, 0);
	}
	#endif
	
	
	#if 1
	#include "gui_guider.h"
	#include "events_init.h"
	extern lv_ui guider_ui;
	
	setup_ui(&guider_ui);
	events_init(&guider_ui);
	#endif
	
	while(1)
	{
		Task_Lvgl_RunCnt++;
		
		//printf("\nTask Lvgl RunCnt,%d,",Task_Lvgl_RunCnt);
		
		//Task_Lvgl_EvtBits = xEventGroupSetBits(GroupHandle_Task_Ints_To_Task_Lcd, DEF_EVTFLG_LVGL);
		//printf("\tSet_EvtBits,0x%08X, TimeCnt,%d,",Task_Lvgl_EvtBits,Usr_TickCounter0);
		
		//vTaskDelay(1000);
		
		lv_timer_handler();
		
		vTaskDelay(5);
		
	}
}
uint8_t Usr_Create_Task_Lvgl(void)
{
	// Create Task_Lvgl;
	Task_Lvgl_TaskHandle = NULL;
	Task_Lvgl_TaskHandle = xTaskCreateStatic(
		Usr_Task_Lvgl_Func,
		TASK_LVGL_NAME,
		TASK_LVGL_STACK_SIZE,
		Task_Lvgl_Para_Ptr,
		TASK_LVGL_PRIORITY,
		Task_Lvgl_Stack,
		&Task_Lvgl_StaticTCB
		);
	
	printf("\nUsr_Create_Task_Lvgl().");
	
	if(Task_Lvgl_TaskHandle != NULL)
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

#endif


#if(defined(DEF_OS_TYPE)&&(DEF_OS_TYPE==OS_TYPE_THREADX))

#include "tx_api.h"

TX_THREAD	Task_Lvgl_TCB;
#define		TASK_LVGL_NAME		"TASK_LVGL_NAME"
extern 		void Task_Lvgl_Main(ULONG arg);
ULONG 		Task_Lvgl_Arg;
#define 	TASK_LVGL_STACK_SIZE	(4048)
//#define 	TASK_LVGL_STACK_SIZE	(3072)
uint64_t	Task_Lvgl_Stack[TASK_LVGL_STACK_SIZE/8];
#define 	TASK_Lvgl_PRIORITY	(10)
#define		TASK_Lvgl_PREE_TH	(10)



#define DEF_EVTFLG_LVGL			0x80

#if 1

uint32_t Task_Lvgl_RunCnt = 0;

extern TX_EVENT_FLAGS_GROUP GroupStatic_Task_Ints_To_Task_Lcd;

// Label;
lv_obj_t * label1_obj = NULL;
lv_obj_t * label2_obj = NULL;
lv_obj_t * label3_obj = NULL;

lv_obj_t * label_tick_obj = NULL;

//  Button;
lv_obj_t * switch1_obj = NULL;
lv_obj_t * switch2_obj = NULL;
lv_obj_t * switch3_obj = NULL;

// Checkbox.
lv_obj_t *checkbox1_obj = NULL;
lv_obj_t *checkbox2_obj = NULL;
lv_obj_t *checkbox3_obj = NULL;


// Textarea;
lv_obj_t *textarea1_obj = NULL;
lv_obj_t *textarea2_obj = NULL;		
lv_obj_t *textarea3_obj = NULL;


uint8_t label_tick_text[6] = {'0','0','0','0','0',0};
uint8_t label_tick_buff[5] = {0,0,0,0,0};

static void event_handler(lv_event_t * e)
{
    lv_event_code_t code = lv_event_get_code(e);
    lv_obj_t * obj = lv_event_get_target(e);
    if(code == LV_EVENT_VALUE_CHANGED) //当值切换时执行如下操作
    {
        LV_LOG_USER("State: %s\n", lv_obj_has_state(obj, LV_STATE_CHECKED) ? "On" : "Off");
    }
}

static void Usr_Button_Event_Handler(lv_event_t *e)
{
	lv_event_code_t code = lv_event_get_code(e);
	lv_obj_t *obj = lv_event_get_target(e);
	
	//printf("\nButton Event code, %d, obj, 0x%08X,\tstate, %d,",code,obj,lv_obj_get_state(obj));
	
	if((obj == switch1_obj)&&(code == LV_EVENT_VALUE_CHANGED))
	{
		printf("\n");
		if(true == lv_obj_has_state(obj, LV_STATE_CHECKED))
		{
			printf("Btn1 ON;");
			
			#if 1
			{
				lv_label_set_text(label1_obj, "Btn1 ON");
				
				lv_textarea_set_text(textarea1_obj,"Btn1 ON");
			}
			#endif
		}
		else
		{
			printf("Btn1 OFF;");
			
			#if 1
			{
				lv_label_set_text(label1_obj, "Btn1 OFF");
				
				lv_textarea_set_text(textarea1_obj,"Btn1 OFF");
			}
			#endif
		}
	}
	
	if((obj == switch2_obj)&&(code == LV_EVENT_VALUE_CHANGED))
	{
		printf("\n");
		if(true == lv_obj_has_state(obj, LV_STATE_CHECKED))
		{
			printf("Btn2 ON;");

			
			#if 1
			{
				lv_label_set_text(label2_obj, "Btn2 ON");
				
				lv_textarea_set_text(textarea2_obj,"Btn2 ON");
			}
			#endif
		}
		else
		{
			printf("Btn2 OFF;");
			
			#if 1
			{
				lv_label_set_text(label2_obj, "Btn2 OFF");
				
				lv_textarea_set_text(textarea2_obj,"Btn2 OFF");
			}
			#endif
		}
	}
	
	if((obj == switch3_obj)&&(code == LV_EVENT_VALUE_CHANGED))
	{
		printf("\n");
		if(true == lv_obj_has_state(obj, LV_STATE_CHECKED))
		{
			printf("Btn3 ON;");
			
			#if 1
			{
				lv_label_set_text(label3_obj, "Btn3 ON");
				
				lv_textarea_set_text(textarea3_obj,"Btn3 ON");
			}
			#endif
		}
		else
		{
			printf("Btn3 OFF;");
			
			#if 1
			{
				lv_label_set_text(label3_obj, "Btn3 OFF");
				
				lv_textarea_set_text(textarea3_obj,"Btn3 OFF");
			}
			#endif
		}
	}
}

static void Usr_Checkbox_Event_Handler(lv_event_t *e)
{
	lv_event_code_t code = lv_event_get_code(e);
	lv_obj_t *obj = lv_event_get_target(e);

	
	//printf("\nCheckbox Event code, %d, obj, 0x%08X,\tstate, %d,",code,obj,lv_obj_get_state(obj));
	
	if((obj == checkbox1_obj)&&(code == LV_EVENT_VALUE_CHANGED))
	{
		printf("\n");
		if(true == lv_obj_has_state(obj, LV_STATE_CHECKED))
		{
			printf("Ckbx1 ON;");
			
			#if 1
			{
				lv_label_set_text(label1_obj, "Ckbx1  ON");
				
				lv_textarea_set_text(textarea1_obj,"Ckbx1  ON");
			}
			#endif
		}
		else
		{
			printf("Ckbx1  OFF;");
			
			#if 1
			{
				lv_label_set_text(label1_obj, "Ckbx1  OFF");
				
				lv_textarea_set_text(textarea1_obj,"Ckbx1  OFF");
			}
			#endif
		}
	}
	
	if((obj == checkbox2_obj)&&(code == LV_EVENT_VALUE_CHANGED))
	{
		printf("\n");
		if(true == lv_obj_has_state(obj, LV_STATE_CHECKED))
		{
			printf("Ckbx2 ON;");
			
			#if 1
			{
				lv_label_set_text(label2_obj, "Ckbx2  ON");
				
				lv_textarea_set_text(textarea2_obj,"Ckbx2  ON");
			}
			#endif
		}
		else
		{
			printf("Ckbx2  OFF;");
			
			#if 1
			{
				lv_label_set_text(label2_obj, "Ckbx2  OFF");
				
				lv_textarea_set_text(textarea2_obj,"Ckbx2  OFF");
			}
			#endif
		}
	}
	
	if((obj == checkbox3_obj)&&(code == LV_EVENT_VALUE_CHANGED))
	{
		printf("\n");
		if(true == lv_obj_has_state(obj, LV_STATE_CHECKED))
		{
			printf("Ckbx3 ON;");
			
			#if 1
			{
				lv_label_set_text(label3_obj, "Ckbx3  ON");
				
				lv_textarea_set_text(textarea3_obj,"Ckbx3  ON");
			}
			#endif
		}
		else
		{
			printf("Ckbx3  OFF;");
			
			#if 1
			{
				lv_label_set_text(label3_obj, "Ckbx3  OFF");
				
				lv_textarea_set_text(textarea3_obj,"Ckbx3  OFF");
			}
			#endif
		}
	}
}




void Task_Lvgl_Main(ULONG arg)
{
	//EventBits_t Task_Lvgl_EvtBits;
	UINT Rtn;
	
	arg = arg;
	
	printf("\nTask Lvgl Startup.");	
	
	#if 1
	lv_init();
	lv_port_disp_init();
	lv_port_indev_init();
	#endif
	
	#if(defined(DEF_GUI_DESIGN_TYPE)&&(DEF_GUI_DESIGN_TYPE==GUI_HANDCRAFT))
	{
		// Label;
		//lv_obj_t * label1_obj = lv_label_create(lv_scr_act());
		label1_obj = lv_label_create(lv_scr_act());
		lv_obj_set_size(label1_obj,90,30);
		lv_label_set_text(label1_obj,"Label1");
		lv_obj_align(label1_obj,LV_ALIGN_TOP_LEFT,10,10);
		
		//lv_obj_t * label2_obj = lv_label_create(lv_scr_act());
		label2_obj = lv_label_create(lv_scr_act());
		lv_obj_set_size(label2_obj,90,30);
		lv_label_set_text(label2_obj,"Label2");
		lv_obj_align(label2_obj,LV_ALIGN_TOP_LEFT,110,10);
		
		//lv_obj_t * label3_obj = lv_label_create(lv_scr_act());
		label3_obj = lv_label_create(lv_scr_act());
		lv_obj_set_size(label3_obj,90,30);
		lv_label_set_text(label3_obj,"Label3");
		lv_obj_align(label3_obj,LV_ALIGN_TOP_LEFT,210,10);
		
		label_tick_obj = lv_label_create(lv_scr_act());
		lv_obj_set_size(label_tick_obj,90,30);
		lv_label_set_text(label_tick_obj,"TickCnt !");
		lv_obj_align(label_tick_obj,LV_ALIGN_BOTTOM_RIGHT,0,0);
		
		
		//  Button;
		switch1_obj = lv_switch_create(lv_scr_act());
		lv_obj_set_size(switch1_obj,60,30);
		lv_obj_align(switch1_obj,LV_ALIGN_TOP_LEFT,10,50);
		lv_obj_add_event_cb(switch1_obj,Usr_Button_Event_Handler,LV_EVENT_ALL,NULL);
		
		switch2_obj = lv_switch_create(lv_scr_act());
		lv_obj_set_size(switch2_obj,60,30);
		lv_obj_align(switch2_obj,LV_ALIGN_TOP_LEFT,110,50);
		lv_obj_add_event_cb(switch2_obj,Usr_Button_Event_Handler,LV_EVENT_ALL,NULL);
		
		switch3_obj = lv_switch_create(lv_scr_act());
		lv_obj_set_size(switch3_obj,60,30);
		lv_obj_align(switch3_obj,LV_ALIGN_TOP_LEFT,210,50);
		lv_obj_add_event_cb(switch3_obj,Usr_Button_Event_Handler,LV_EVENT_ALL,NULL);
		
		
		// Checkbox.
		checkbox1_obj = lv_checkbox_create(lv_scr_act());
		lv_obj_set_size(checkbox1_obj,100,30);
		lv_checkbox_set_text(checkbox1_obj,"ckbx1");
		lv_obj_align(checkbox1_obj,LV_ALIGN_TOP_LEFT,10,90);
		lv_obj_add_event_cb(checkbox1_obj,Usr_Checkbox_Event_Handler,LV_EVENT_ALL,NULL);
		
		checkbox2_obj = lv_checkbox_create(lv_scr_act());
		lv_obj_set_size(checkbox2_obj,100,30);
		lv_checkbox_set_text(checkbox2_obj,"ckbx2");
		lv_obj_align(checkbox2_obj,LV_ALIGN_TOP_LEFT,110,90);
		lv_obj_add_event_cb(checkbox2_obj,Usr_Checkbox_Event_Handler,LV_EVENT_ALL,NULL);
		
		checkbox3_obj = lv_checkbox_create(lv_scr_act());
		lv_obj_set_size(checkbox3_obj,100,30);
		lv_checkbox_set_text(checkbox3_obj,"ckbx3");
		lv_obj_align(checkbox3_obj,LV_ALIGN_TOP_LEFT,210,90);
		lv_obj_add_event_cb(checkbox3_obj,Usr_Checkbox_Event_Handler,LV_EVENT_ALL,NULL);
		
		
		// Textarea;
		//lv_obj_t *textarea1_obj = lv_textarea_create(lv_scr_act());
		textarea1_obj = lv_textarea_create(lv_scr_act());
		lv_obj_set_size(textarea1_obj,95,50);
		lv_textarea_set_text(textarea1_obj, "Key1 ON");
		lv_obj_align(textarea1_obj,LV_ALIGN_TOP_LEFT,10,130);
		
		//lv_obj_t *textarea2_obj = lv_textarea_create(lv_scr_act());
		textarea2_obj = lv_textarea_create(lv_scr_act());
		lv_obj_set_size(textarea2_obj,95,50);
		lv_textarea_set_text(textarea2_obj, "Key2 ON");
		lv_obj_align(textarea2_obj,LV_ALIGN_TOP_LEFT,110,130);
		
		//lv_obj_t *textarea3_obj = lv_textarea_create(lv_scr_act());
		textarea3_obj = lv_textarea_create(lv_scr_act());
		lv_obj_set_size(textarea3_obj,95,50);
		lv_textarea_set_text(textarea3_obj, "Key3 ON");
		lv_obj_align(textarea3_obj,LV_ALIGN_TOP_LEFT,210,130);
	}
	#endif
	
	
	#if(defined(DEF_GUI_DESIGN_TYPE)&&(DEF_GUI_DESIGN_TYPE==GUI_GUIDER))
	{
	//lv_style_t style_tmp;

	//lv_style_init(&style_tmp);
	//lv_style_set_text_font(&style_tmp,&lv_font_montserrat_48);
	//lv_style_set_text_color(&style_tmp,lv_color_make(0x00, 0x00, 0xff));
	//lv_style_set_bg_color(&style_tmp,lv_color_make(0xff, 0x00, 0xff));

	
	
	setup_ui(&guider_ui);
	events_init(&guider_ui);

	//lv_obj_add_style(guider_ui.screen_ta_1, &style_tmp, LV_STATE_DEFAULT);
	lv_obj_set_style_bg_color(guider_ui.screen_ta_1,lv_color_hex(0x111111),LV_PART_MAIN);
	lv_obj_set_style_text_font(guider_ui.screen_ta_1,&lv_font_montserratMedium_48,LV_PART_MAIN|LV_STATE_DEFAULT);
	}
	#endif
	
	while(1)
	{
		Task_Lvgl_RunCnt++;
		
		//printf("\nTask Lvgl RunCnt,%d,",Task_Lvgl_RunCnt);
		
		#if 0
		Rtn = tx_event_flags_set(&GroupStatic_Task_Ints_To_Task_Lcd,DEF_EVTFLG_LVGL,TX_OR);
		
		if(Rtn == TX_SUCCESS)
		{
			printf("\nTask Lvgl call tx_event_flags_set() Success. ");
		}
		else
		{
			printf("\nTask Lvgl call tx_event_flags_set() False. Rtn, %d, ",Rtn);
		}
		
		tx_thread_sleep(1000);
		#endif
		
		#if 1
		{
			if(Flg_EvtMs_1000==1)
			{	
				Flg_EvtMs_1000 = 0;
				
				label_tick_buff[4]++;
				if(label_tick_buff[4]>=10)
				{
					label_tick_buff[4] = 0;
					label_tick_buff[3]++;
					if(label_tick_buff[3]>=10)
					{
						label_tick_buff[3] = 0;
						label_tick_buff[2]++;
						if(label_tick_buff[2]>=10)
						{
							label_tick_buff[2] = 0;
							label_tick_buff[1]++;
							if(label_tick_buff[1]>=10)
							{
								label_tick_buff[1] = 0;
								label_tick_buff[0]++;
								if(label_tick_buff[0]>=10)
								{
									label_tick_buff[0]=0;
								}
							}
						}
					}
				}
				
				label_tick_text[4] = label_tick_buff[4] + '0';
				label_tick_text[3] = label_tick_buff[3] + '0';
				label_tick_text[2] = label_tick_buff[2] + '0';
				label_tick_text[1] = label_tick_buff[1] + '0';
				label_tick_text[0] = label_tick_buff[0] + '0';
				
				#if(defined(DEF_GUI_DESIGN_TYPE)&&(DEF_GUI_DESIGN_TYPE==GUI_HANDCRAFT))
				lv_label_set_text(label_tick_obj,label_tick_text);
				#endif
				
				#if(defined(DEF_GUI_DESIGN_TYPE)&&(DEF_GUI_DESIGN_TYPE==GUI_GUIDER))
				//lv_label_set_text(guider_ui.screen_label_2, label_tick_text);
				//lv_textarea_set_text(guider_ui.screen_ta_1,label_tick_text);
				#endif
				
			}
		}
		#endif
		
		#if 1
		lv_timer_handler();
		
		//vTaskDelay(5);
		tx_thread_sleep(5);
		#endif
		
	}
}

extern uint8_t TaskNbr;
uint8_t Usr_Create_Task_Lvgl(void)
{
	// Create Task_Lvgl;
	UINT Rtn = 0;
	
	Rtn = tx_thread_create(
		&Task_Lvgl_TCB,
		TASK_LVGL_NAME,
		Task_Lvgl_Main,
		Task_Lvgl_Arg,
		Task_Lvgl_Stack,
		TASK_LVGL_STACK_SIZE,
		TASK_Lvgl_PRIORITY,
		TASK_Lvgl_PREE_TH,
		TX_NO_TIME_SLICE,
		TX_AUTO_START
		);
	
	if(Rtn == TX_SUCCESS)
	{
		TaskNbr++;
		printf("\nCreate Task %s Success. Total Task Number is %d, ",TASK_LVGL_NAME,TaskNbr);
	}
	else
	{
		printf("\nCreate Task %s False. Total Task Number is %d, ",TASK_LVGL_NAME,TaskNbr);
	}
	
	return TaskNbr;
}

// About Task1, End;
#endif

#endif



#endif



