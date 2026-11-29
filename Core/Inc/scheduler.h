/*
 * scheduler.h
 *
 *  Created on: Nov 12, 2026
 *      Author: Admin
 */

#ifndef INC_SCHEDULER_H_
#define INC_SCHEDULER_H_


#include "main.h"

// Cấu hình số lượng task tối đa
#define SCH_MAX_TASKS 10
#define NO_TASK_ID 0

// Định nghĩa mã lỗi và trạng thái trả về
#define RETURN_NORMAL 1
#define RETURN_ERROR  0
#define ERROR_SCH_TOO_MANY_TASKS 1
#define ERROR_SCH_CANNOT_DELETE_TASK 2

extern uint8_t Error_code_G;


// Cấu trúc của một Task
typedef struct {
    void (*pTask)(void);   // Con trỏ hàm (trỏ đến task cần chạy)
    uint32_t Delay;        // Thời gian chờ (tính bằng số tick, Delay tương đối)
    uint32_t Period;       // Chu kỳ (tính bằng số tick, = 0 nếu là one-shot task)
    uint8_t RunMe;         // Cờ báo hiệu task đã sẵn sàng chạy
    uint32_t TaskID;       // ID của task (để xóa task khi cần)
} sTask;


// Các hàm API
void SCH_Init(void);
uint32_t SCH_Add_Task(void (*pFunction)(void), uint32_t DELAY, uint32_t PERIOD);
uint8_t SCH_Delete_Task(uint32_t taskID);
void SCH_Update(void);
void SCH_Dispatch_Tasks(void);



#endif /* INC_SCHEDULER_H_ */
