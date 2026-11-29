#include "fsm_tuning.h"
#include "button.h"

void fsm_tuning_run(void) {
    // 1. Nút B1 (BTN_1B) giữ 1s -> HỦY, Về AUTO (Không lưu)
    if (is_button_pressed_1s(BTN_1B)) {
        system_mode = MODE_AUTO;
        fsm_auto_state = 0;
        lane1_time_left = red_duration; // Dùng lại giá trị CŨ
        lane2_time_left = green_duration; // Dùng lại giá trị CŨ
        timer_set(0, 1000);
        return;
    }

    // 3. Tăng/Giảm thời gian (B2, B3) - TÁC ĐỘNG LÊN BIẾN TẠM
    if (is_button_pressed(BTN_2A)) {
        if(temp_red < 99) { temp_red++;
        temp_green++;
        tuning_blink_flag = 1;
        }
    }
    if (is_button_pressed(BTN_2B)) {
        if(temp_red > 5) {
        temp_red--;
        temp_green--;
        tuning_blink_flag = 1;
        }
    }

    // 3. Nút B0 giữ 1s -> SET (LƯU)
	if (is_button_pressed_1s(BTN_1A)) {
		red_duration = temp_red;
		green_duration = temp_green;
		is_tuning_set = 1;
	}

    // 4. Hiệu ứng nháy vàng cho cả 2 lane (1s sáng, 1s tắt)
	if (tuning_blink_flag == 1) {
		traffic_set_state(ROUTE_1, LIGHT_AMBER);
		traffic_set_state(ROUTE_2, LIGHT_AMBER);
	} else {
		traffic_set_state(ROUTE_1, LIGHT_OFF);
		traffic_set_state(ROUTE_2, LIGHT_OFF);
	}
}
