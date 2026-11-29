/*
 * software_timer.c
 *
 *  Created on: Nov 12, 2026
 *      Author: Admin
 */

#include "software_timer.h"

// timer0 test tl






// Mảng lưu trữ các timer
static uint32_t timer_counter[MAX_TIMERS];
static uint8_t  timer_flag_array[MAX_TIMERS];

// Hàm khởi tạo
void timer_init(void) {
    for (int i = 0; i < MAX_TIMERS; i++) {
        timer_counter[i] = 0;
        timer_flag_array[i] = 0;
    }
}

// Cài đặt thời gian cho timer
void timer_set(uint8_t index, uint32_t duration) {
    if (index >= MAX_TIMERS) return; // Bảo vệ chống tràn mảng

    // Tính số tick cần đếm (ví dụ: 1000ms / 10ms = 100 tick)
    timer_counter[index] = duration / TIMER_TICK_MS;
    timer_flag_array[index] = 0; // Reset cờ
}

// Lấy cờ
uint8_t timer_flag(uint8_t index) {
    if (index >= MAX_TIMERS) return 0;
    return timer_flag_array[index];
}

// Hàm chạy trong ngắt (được gọi mỗi 10ms)
void timer_run(void) {
    for (int i = 0; i < MAX_TIMERS; i++) {
        if (timer_counter[i] > 0) {
            timer_counter[i]--;
            if (timer_counter[i] == 0) {
                timer_flag_array[i] = 1; // Bật cờ báo hết thời gian
            }
        }
    }
}
