/*
 * software_timer.h
 *
 *  Created on: Nov 12, 2026
 *      Author: Admin
 */

#ifndef INC_SOFTWARE_TIMER_H_
#define INC_SOFTWARE_TIMER_H_

#include "main.h"

#define MAX_TIMERS 10   // Số lượng timer tối đa có thể dùng
#define TIMER_TICK_MS 10 // Chu kỳ ngắt timer phần cứng (10ms)

/**
 * @brief Khởi tạo tất cả software timer (đưa counter và flag về 0)
 */
void timer_init(void);

/**
 * @brief Cài đặt thời gian cho một timer (đơn vị: ms)
 * @param index: ID của timer (từ 0 đến MAX_TIMERS - 1)
 * @param duration: Thời gian cần đếm (ms)
 */
void timer_set(uint8_t index, uint32_t duration);

/**
 * @brief Lấy cờ báo hiệu timer đã hết hạn chưa
 * @param index: ID của timer
 * @return 1 nếu hết hạn, 0 nếu chưa
 */
uint8_t timer_flag(uint8_t index);

/**
 * @brief Hàm này BẮT BUỘC phải được gọi trong ngắt Timer (mỗi 10ms)
 */
void timer_run(void);

#endif /* INC_SOFTWARE_TIMER_H_ */
