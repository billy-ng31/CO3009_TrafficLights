/*
 * fsm_automatic.c
 *
 *  Created on: 13 Nov 2026
 *      Author: Admin
 */


#include "fsm_automatic.h"
#include "button.h"
#include "software_timer.h"

void fsm_auto_run(void) {
    // --- 1. XỬ LÝ CHUYỂN MODE ---
	if (system_mode != MODE_ENV_DISPLAY) {
		if (is_button_pressed_1s(BTN_1A)) {
			system_mode = MODE_MANUAL; fsm_manual_state = 0; return;
		}
		if (is_button_pressed_1s(BTN_1B)) {
				system_mode = MODE_TUNING;
				tuning_blink_flag = 1;
				is_tuning_set = 0;
				temp_red = red_duration;    // <-- LƯU GIÁ TRỊ CŨ VÀO BIẾN TẠM
				temp_green = green_duration; // <-- LƯU GIÁ TRỊ CŨ VÀO BIẾN TẠM
				return;
		}
		if (is_button_pressed_1s(BTN_2A)) {
			system_mode = MODE_YEL_BLINK; timer_set(1, 500); return;
		}

		// B3 bấm nhanh để xem DHT20
		if (is_button_pressed(BTN_2B)) {
			is_env_display = 1;
			timer_set(2, 6000);
		}

		// Kiểm tra hết 6s thì tắt cờ
		if (is_env_display && timer_flag(2) == 1) {
			is_env_display = 0;
		}

		// --- 2. CHẠY ĐÈN VÀ ĐẾM NGƯỢC ---
		if (timer_flag(0) == 1) {
			timer_set(0, 1000); // Lặp lại 1s

			if (lane1_time_left > 0) lane1_time_left--;
			if (lane2_time_left > 0) lane2_time_left--;

			// Chuyển trạng thái dựa trên thời gian còn lại của từng làn
			if (fsm_auto_state == 0) { // Đỏ - Xanh
				if (lane2_time_left == 0) { // Xanh hết giờ -> Sang Vàng
					fsm_auto_state = 1;
					lane2_time_left = yellow_duration; // Bắt đầu đếm ngược Vàng 4s
				}
			}
			else if (fsm_auto_state == 1) { // Đỏ - Vàng
				if (lane2_time_left == 0) { // Vàng hết giờ -> Sang Pha đối diện
					fsm_auto_state = 2;
					lane1_time_left = green_duration;
					lane2_time_left = red_duration;
				}
			}
			else if (fsm_auto_state == 2) { // Xanh - Đỏ
				if (lane1_time_left == 0) { // Xanh hết giờ -> Sang Vàng
					fsm_auto_state = 3;
					lane1_time_left = yellow_duration;
				}
			}
			else if (fsm_auto_state == 3) { // Vàng - Đỏ
				if (lane1_time_left == 0) { // Vàng hết giờ -> Quay lại Pha 1
					fsm_auto_state = 0;
					lane1_time_left = red_duration;
					lane2_time_left = green_duration;
				}
			}
		}

		// --- 3. XUẤT TÍN HIỆU RA ĐÈN ---
		switch (fsm_auto_state) {
			case 0: traffic_set_state(ROUTE_1, LIGHT_RED);   traffic_set_state(ROUTE_2, LIGHT_GREEN); break;
			case 1: traffic_set_state(ROUTE_1, LIGHT_RED);   traffic_set_state(ROUTE_2, LIGHT_AMBER); break;
			case 2: traffic_set_state(ROUTE_1, LIGHT_GREEN); traffic_set_state(ROUTE_2, LIGHT_RED);   break;
			case 3: traffic_set_state(ROUTE_1, LIGHT_AMBER); traffic_set_state(ROUTE_2, LIGHT_RED);   break;
		}
	}
}
