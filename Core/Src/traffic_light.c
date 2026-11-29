/*
 * traffic-light.c
 *
 *  Created on: Nov 12, 2026
 *      Author: Admin
 */

#include "traffic_light.h"


// Biến lưu trạng thái hiện tại của 2 tuyến (dùng mảng, index 1 là tuyến 1, index 2 là tuyến 2)
static LightState current_state[3] = {LIGHT_OFF, LIGHT_OFF, LIGHT_OFF};

void traffic_init(void) {
    // Mặc định khởi động: Tuyến 1 Đỏ, Tuyến 2 Xanh (hoặc tắt hết tùy logic của bạn)
    // Ở đây ta tắt hết trước
    traffic_set_state(ROUTE_1, LIGHT_OFF);
    traffic_set_state(ROUTE_2, LIGHT_OFF);
}

void traffic_set_state(uint8_t route, LightState state) {
    if (route < 1 || route > 2) return; // Bảo vệ chống truyền sai tuyến

    // Lưu lại trạng thái
    current_state[route] = state;

    // Xác định xem đang điều khiển tuyến nào
    GPIO_TypeDef* port_A;
    uint16_t pin_A;
    GPIO_TypeDef* port_B;
    uint16_t pin_B;

    if (route == ROUTE_1) {
        port_A = TL1A_GPIO_Port; pin_A = TL1A_Pin;
        port_B = TL1B_GPIO_Port; pin_B = TL1B_Pin;
    } else {
        port_A = TL2A_GPIO_Port; pin_A = TL2A_Pin;
        port_B = TL2B_GPIO_Port; pin_B = TL2B_Pin;
    }

    // Áp dụng bảng trạng thái:
    // 00: TẮT (A=0, B=0)
    // 01: VÀNG (A=0, B=1)
    // 10: XANH (A=1, B=0)
    // 11: ĐỎ (A=1, B=1)
    switch (state) {
        case LIGHT_OFF:
            HAL_GPIO_WritePin(port_A, pin_A, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(port_B, pin_B, GPIO_PIN_RESET);
            break;

        case LIGHT_AMBER:
            HAL_GPIO_WritePin(port_A, pin_A, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(port_B, pin_B, GPIO_PIN_SET);
            break;

        case LIGHT_GREEN:
            HAL_GPIO_WritePin(port_A, pin_A, GPIO_PIN_SET);
            HAL_GPIO_WritePin(port_B, pin_B, GPIO_PIN_RESET);
            break;

        case LIGHT_RED:
            HAL_GPIO_WritePin(port_A, pin_A, GPIO_PIN_SET);
            HAL_GPIO_WritePin(port_B, pin_B, GPIO_PIN_SET);
            break;

        default:
            break;
    }
}


LightState traffic_get_state(uint8_t route) {
    if (route >= 1 && route <= 2) {
        return current_state[route];
    }
    return LIGHT_OFF;
}
