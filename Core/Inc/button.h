/*
 * button.h
 *
 *  Created on: Nov 12, 2026
 *      Author: Admin
 */

#ifndef INC_BUTTON_H_
#define INC_BUTTON_H_

#include "main.h"


#define NO_OF_BUTTONS 4

// Định nghĩa ID cho từng nút (để dễ gọi trong code)
#define BTN_1A 0
#define BTN_1B 1
#define BTN_2A 2
#define BTN_2B 3

/**
 * @brief Hàm đọc trạng thái nút và chống dội (phải gọi mỗi 10ms trong ngắt Timer)
 */
void button_reading(void);


/**
 * @brief Kiểm tra nút có đang được nhấn hay không
 * @param index: ID của nút (BTN_1A, BTN_1B, BTN_2A, BTN_2B)
 * @return 1 nếu đang nhấn, 0 nếu không
 */
uint8_t is_button_pressed(uint8_t index);


/**
 * @brief Kiểm tra nút có được nhấn giữ hơn 1 giây hay không
 * @param index: ID của nút
 * @return 1 nếu nhấn giữ > 1s, 0 nếu không
 */
uint8_t is_button_pressed_1s(uint8_t index);

#endif /* INC_BUTTON_H_ */
