/*
 * fsm_blink.c
 *
 *  Created on: 19 Nov 2026
 *      Author: Admin
 */


#include "fsm_blink.h"
#include "button.h"
#include "software_timer.h"

void fsm_blink_run(void) {
    if (is_button_pressed_1s(BTN_2A)) { system_mode = MODE_AUTO; fsm_auto_state = 0; lane1_time_left = red_duration; lane2_time_left = green_duration; timer_set(0, 1000); return; }

    if (timer_flag(1) == 1) {
        static uint8_t blink_state = 0;
        if (blink_state == 0) { traffic_set_state(ROUTE_1, LIGHT_AMBER); traffic_set_state(ROUTE_2, LIGHT_AMBER); blink_state = 1; }
        else { traffic_set_state(ROUTE_1, LIGHT_OFF); traffic_set_state(ROUTE_2, LIGHT_OFF); blink_state = 0; }
        timer_set(1, 500);
    }
}
