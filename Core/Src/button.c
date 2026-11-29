/*
 * button.c
 *
 *  Created on: Nov 12, 2026
 *      Author: Admin
 */

#include "button.h"


GPIO_PinState debug_button_state[4] = {GPIO_PIN_SET, GPIO_PIN_SET, GPIO_PIN_SET, GPIO_PIN_SET};



// Định nghĩa các trạng thái logic (theo sơ đồ mạch Pull-up)
#define BUTTON_IS_PRESSED   GPIO_PIN_RESET  // Nhấn = 0
#define BUTTON_IS_RELEASED  GPIO_PIN_SET    // Nhả = 1

// Số lần đọc để xác nhận nhấn giữ 1 giây (100 lần * 10ms = 1000ms)
#define DURATION_FOR_AUTO_INCREASING 100

//Mảng lưu cờ sự kiện (chỉ bật 1 lần khi vừa nhấn)
static uint8_t button_event_flag[NO_OF_BUTTONS] = {0, 0, 0, 0};

// Mảng lưu trữ trạng thái của 4 nút
static GPIO_PinState buttonBuffer[NO_OF_BUTTONS];
static GPIO_PinState debounceButtonBuffer1[NO_OF_BUTTONS];
static GPIO_PinState debounceButtonBuffer2[NO_OF_BUTTONS];

// Mảng cờ báo hiệu nhấn giữ 1 giây
static uint8_t flagForButtonPress1s[NO_OF_BUTTONS];
static uint16_t counterForButtonPress1s[NO_OF_BUTTONS];

// Hàm đọc chân phần cứng tương ứng với ID nút
static GPIO_PinState read_hardware_pin(uint8_t index) {
    switch (index) {
        case BTN_1A: return HAL_GPIO_ReadPin(BT1A_GPIO_Port, BT1A_Pin);
        case BTN_1B: return HAL_GPIO_ReadPin(BT1B_GPIO_Port, BT1B_Pin);
        case BTN_2A: return HAL_GPIO_ReadPin(BT2A_GPIO_Port, BT2A_Pin);
        case BTN_2B: return HAL_GPIO_ReadPin(BT2B_GPIO_Port, BT2B_Pin);
        default:     return GPIO_PIN_SET; // Mặc định là nhả
    }
}

void button_reading(void) {
    for (uint8_t i = 0; i < NO_OF_BUTTONS; i++) {
        debounceButtonBuffer2[i] = debounceButtonBuffer1[i];
        debounceButtonBuffer1[i] = read_hardware_pin(i);

        GPIO_PinState previous_state = buttonBuffer[i];

        if (debounceButtonBuffer1[i] == debounceButtonBuffer2[i]) {
            buttonBuffer[i] = debounceButtonBuffer1[i];
        }

        if (previous_state == BUTTON_IS_RELEASED && buttonBuffer[i] == BUTTON_IS_PRESSED) {
            button_event_flag[i] = 1;
        }

        // FIX 1S BOUNCE: Chỉ bật cờ đúng 1 lần khi đếm đủ 100
        if (buttonBuffer[i] == BUTTON_IS_PRESSED) {
            if (counterForButtonPress1s[i] < DURATION_FOR_AUTO_INCREASING) {
                counterForButtonPress1s[i]++;
                if (counterForButtonPress1s[i] == DURATION_FOR_AUTO_INCREASING) {
                    flagForButtonPress1s[i] = 1; // Chỉ bật 1 lần duy nhất
                }
            }
        } else {
            counterForButtonPress1s[i] = 0;
            flagForButtonPress1s[i] = 0;
        }
    }
}

// Thêm hàm này để LCD hiển thị chữ 'p' mà không làm mất cờ của FSM
uint8_t is_button_holding_1s(uint8_t index) {
    if (index >= NO_OF_BUTTONS) return 0;
    return (flagForButtonPress1s[index] == 1);
}

uint8_t is_button_pressed(uint8_t index) {
    if (index >= NO_OF_BUTTONS) return 0;

    if (button_event_flag[index] == 1) {
        button_event_flag[index] = 0; // XÓA CỜ NGAY SAU KHI ĐỌC
        return 1; // Trả về 1 báo hiệu có sự kiện
    }
    return 0;
}

uint8_t is_button_pressed_1s(uint8_t index) {
    if (index >= NO_OF_BUTTONS) return 0;

    if (flagForButtonPress1s[index] == 1) {
        flagForButtonPress1s[index] = 0; // Xóa cờ ngay
        return 1;
    }
    return 0;
}
