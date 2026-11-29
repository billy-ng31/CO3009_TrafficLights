/*
 * fsm_manual.c
 *
 *  Created on: 13 Nov 2026
 *      Author: Admin
 */


#include "fsm_manual.h"
#include "button.h"
#include "software_timer.h"

void fsm_manual_run(void) {
    if (is_button_pressed_1s(BTN_1A)) {
    	system_mode = MODE_AUTO;
    	fsm_auto_state = 0;
    	lane1_time_left = red_duration;
    	lane2_time_left = green_duration;
    	timer_set(0, 1000);
    	return;
    }

    switch (fsm_manual_state) {
        case 0: // MAN Đỏ - Xanh
            traffic_set_state(ROUTE_1, LIGHT_RED);
            traffic_set_state(ROUTE_2, LIGHT_GREEN);
            lane1_time_left = -1; // -1 để LCD biết không hiển thị số
            lane2_time_left = -1;
            if (is_button_pressed(BTN_1A)) { fsm_manual_state = 1; timer_set(0, 1000); lane2_time_left = yellow_duration; }
            break;
        case 1: // Đỏ - Vàng
            traffic_set_state(ROUTE_1, LIGHT_RED);
            traffic_set_state(ROUTE_2, LIGHT_AMBER);
            if (timer_flag(0) == 1) {
                timer_set(0, 1000);
                lane2_time_left--;
                if (lane2_time_left <= 0) { fsm_manual_state = 2; lane1_time_left = -1; lane2_time_left = -1; }
            }
            break;
        case 2: // Xanh - Đỏ
            traffic_set_state(ROUTE_1, LIGHT_GREEN);
            traffic_set_state(ROUTE_2, LIGHT_RED);
            if (is_button_pressed(BTN_1A)) { fsm_manual_state = 3; timer_set(0, 1000); lane1_time_left = yellow_duration; }
            break;
        case 3: // Vàng - Đỏ
            traffic_set_state(ROUTE_1, LIGHT_AMBER);
            traffic_set_state(ROUTE_2, LIGHT_RED);
            if (timer_flag(0) == 1) {
                timer_set(0, 1000);
                lane1_time_left--;
                if (lane1_time_left <= 0) { fsm_manual_state = 0; lane1_time_left = -1; lane2_time_left = -1; }
            }
            break;
    }
}
