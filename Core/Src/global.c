/*
 * global.c
 *
 *  Created on: 13 Nov 2026
 *      Author: Admin
 */

#include "global.h"

SystemMode_t system_mode = MODE_AUTO;
SystemMode_t current_prev_mode = MODE_AUTO; // <-- THÊM DÒNG NÀY
int env_display_timer = 0;

uint8_t is_env_display = 0;
uint8_t is_tuning_set = 0;

int red_duration = 10;
int green_duration = 6;
int yellow_duration = 4;

int temp_red = 10;
int temp_green = 6;

int fsm_auto_state = 0;
int fsm_manual_state = 0;

int lane1_time_left = 10;
int lane2_time_left = 8;
int tuning_blink_flag = 1;

void global_init(void) {
    system_mode = MODE_AUTO;
    current_prev_mode = MODE_AUTO;
    env_display_timer = 0;
    red_duration = 10;
    green_duration = 6;
    yellow_duration = 4;
    fsm_auto_state = 0;
    fsm_manual_state = 0;

    // Khởi tạo đếm ngược ban đầu cho Auto Mode
    lane1_time_left = red_duration;
    lane2_time_left = green_duration;
    tuning_blink_flag = 1;

    // Kích hoạt Software Timer 0 (dùng cho đếm ngược Auto/Manual) chạy mỗi 1s
    timer_set(0, 1000);
}
