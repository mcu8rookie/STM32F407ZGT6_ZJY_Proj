#ifndef __USR_LVGLTASK_H__
#define __USR_LVGLTASK_H__

#include "stdint.h"
#include "Usr_Config.h"
#include "Usr_Comm.h"


#if 1

#define DEF_EVTFLG_LVGL		0x80

extern uint32_t Task_Lvgl_RunCnt;

extern lv_obj_t * label1_obj;
extern lv_obj_t * label2_obj;
extern lv_obj_t * label3_obj;

extern lv_obj_t * label_tick_obj;

extern lv_obj_t *textarea1_obj;		
extern lv_obj_t *textarea2_obj;		
extern lv_obj_t *textarea3_obj;


uint8_t Usr_Create_Task_Lvgl(void);

#endif





#endif




