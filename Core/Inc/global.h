#ifndef INC_GLOBAL_H_
#define INC_GLOBAL_H_

#include "main.h"
#include "software_timer.h"
#include "button.h"
#include "i2c-lcd.h"
#include "scheduler.h"
#include "traffic_light.h"

// --- CÁC CHẾ ĐỘ HOẠT ĐỘNG LỚN ---
typedef enum {
    MODE_AUTO,
    MODE_MANUAL,
    MODE_TUNING,
    MODE_YEL_BLINK,
    MODE_ENV_DISPLAY // Xem DHT20 trong 6s
} SystemMode_t;

// --- TRẠNG THÁI ĐÈN ---
typedef enum {
    STATE_OFF = 0,
    STATE_RED,
    STATE_GREEN,
    STATE_YELLOW
} LightState_t;

// --- BIẾN TOÀN CỤC DÙNG CHUNG ---
extern SystemMode_t system_mode;      // Chế độ hiện tại của hệ thống
extern SystemMode_t current_prev_mode;
extern int env_display_timer;         // Đếm ngược 6s hiển thị DHT20

extern uint8_t is_env_display;
extern uint8_t is_tuning_set;

// Thời gian cài đặt (tính bằng giây)
extern int red_duration;
extern int green_duration;
extern int yellow_duration; // always 4s

extern int temp_red;
extern int temp_green;

// Các trạng thái phụ của FSM
extern int fsm_auto_state;   // 0: Red-Green, 1: Red-Yellow, 2: Green-Red, 3: Yellow-Red
extern int fsm_manual_state; // 0: Man Red-Green, 1: Man Green-Red, 2: Đang chuyển tiếp Vàng

// Thời gian còn lại của 2 lane (dùng để hiển thị)
extern int lane1_time_left;
extern int lane2_time_left;


// Cờ nhấp nháy (1: hiển thị, -1: ẩn)
extern int tuning_blink_flag;

// Hàm khởi tạo các giá trị mặc định
void global_init(void);

#endif
