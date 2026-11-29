/*
 * traffic-light.h
 *
 *  Created on: Nov 12, 2026
 *      Author: Admin
 */

#ifndef INC_TRAFFIC_LIGHT_H_
#define INC_TRAFFIC_LIGHT_H_

#include "main.h"

// Định nghĩa các trạng thái của đèn
typedef enum {
    LIGHT_OFF = 0,
    LIGHT_AMBER,    // Vàng
    LIGHT_GREEN,    // Xanh
    LIGHT_RED       // Đỏ
} LightState;

// Định nghĩa 2 tuyến đường
#define ROUTE_1 1
#define ROUTE_2 2

/**
 * @brief Khởi tạo trạng thái ban đầu cho cả 2 tuyến đèn (Tắt hết)
 */
void traffic_init(void);

/**
 * @brief Đặt trạng thái cho một tuyến đèn
 * @param route: Tuyến đường (ROUTE_1 hoặc ROUTE_2)
 * @param state: Trạng thái đèn (LIGHT_OFF, LIGHT_AMBER, LIGHT_GREEN, LIGHT_RED)
 */
void traffic_set_state(uint8_t route, LightState state);

/**
 * @brief Lấy trạng thái hiện tại của một tuyến đèn (nếu cần)
 * @param route: Tuyến đường (ROUTE_1 hoặc ROUTE_2)
 * @return LightState
 */
LightState traffic_get_state(uint8_t route);


#endif /* INC_TRAFFIC_LIGHT_H_ */
