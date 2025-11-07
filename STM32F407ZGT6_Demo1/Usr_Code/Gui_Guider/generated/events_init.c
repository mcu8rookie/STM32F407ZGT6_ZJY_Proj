/*
* Copyright 2025 NXP
* NXP Proprietary. This software is owned or controlled by NXP and may only be used strictly in
* accordance with the applicable license terms. By expressly accepting such terms or by downloading, installing,
* activating and/or otherwise using the software, you are agreeing that you have read, and that you agree to
* comply with and are bound by, such license terms.  If you do not agree to be bound by the applicable license
* terms, then you may not retain, install, activate or otherwise use the software.
*/

#include "events_init.h"
#include <stdio.h>
#include "lvgl.h"

#if LV_USE_GUIDER_SIMULATOR && LV_USE_FREEMASTER
#include "freemaster_client.h"
#endif


#include "gui_guider.h"

static void screen_btn_1_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
    case LV_EVENT_PRESSED:
    {
        /* LiluNote: Button1 Pressed. */
        printf("\nBtn1 Pressed.");
		
		//lv_label_set_text(guider_ui.screen_label_2, "Btn1 Pressed.");
		lv_textarea_set_text(guider_ui.screen_ta_1,"Btn1 Pressed.");
        
        break;
    }
    case LV_EVENT_RELEASED:
    {
        /* LiluNote: Button1 Released. */
        printf("\nBtn1 Released.");

		//lv_label_set_text(guider_ui.screen_label_2, "Btn1 Released.");
		lv_textarea_set_text(guider_ui.screen_ta_1,"Btn1 Released.");
		
        break;
    }
    default:
        break;
    }
}

static void screen_btn_2_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
    case LV_EVENT_PRESSED:
    {
        /* LiluNote: Button2 Pressed. */
        printf("\nBtn2 Pressed.");
		
		//lv_label_set_text(guider_ui.screen_label_2, "Btn2 Pressed.");
		lv_textarea_set_text(guider_ui.screen_ta_1,"Btn2 Pressed.");
		
        break;
    }
    case LV_EVENT_RELEASED:
    {
        /* LiluNote: Button2 Released. */
        printf("\nBtn2 Released.");

		//lv_label_set_text(guider_ui.screen_label_2, "Btn2 Released.");
		lv_textarea_set_text(guider_ui.screen_ta_1,"Btn2 Released.");
		
        break;
    }
    default:
        break;
    }
}

static void screen_btn_3_event_handler (lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    switch (code) {
    case LV_EVENT_PRESSED:
    {
        /* LiluNote: Button3 Pressed. */
        printf("\nBtn3 Pressed.");
		
		//lv_label_set_text(guider_ui.screen_label_2, "Btn3 Pressed.");
		lv_textarea_set_text(guider_ui.screen_ta_1,"Btn3 Pressed.");
		
        break;
    }
    case LV_EVENT_RELEASED:
    {
        /* LiluNote: Button3 Released. */
        printf("\nBtn3 Released.");

		//lv_label_set_text(guider_ui.screen_label_2, "Btn3 Released.");
		lv_textarea_set_text(guider_ui.screen_ta_1,"Btn3 Released.");
		
        break;
    }
    default:
        break;
    }
}

void events_init_screen (lv_ui *ui)
{
    lv_obj_add_event_cb(ui->screen_btn_1, screen_btn_1_event_handler, LV_EVENT_ALL, ui);
    lv_obj_add_event_cb(ui->screen_btn_2, screen_btn_2_event_handler, LV_EVENT_ALL, ui);
    lv_obj_add_event_cb(ui->screen_btn_3, screen_btn_3_event_handler, LV_EVENT_ALL, ui);
}


void events_init(lv_ui *ui)
{

}
