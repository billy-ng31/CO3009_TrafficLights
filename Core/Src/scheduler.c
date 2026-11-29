/*
 * scheduler.c
 *
 *  Created on: Nov 12, 2026
 *      Author: Admin
 */

#include "scheduler.h"


// Mảng chứa các task. Mảng này LUÔN được sắp xếp theo thời gian chạy.
static sTask SCH_tasks_G[SCH_MAX_TASKS];

// Biến cấp phát ID tự động cho task
static uint32_t NextTaskID = 1;

// Biến lưu mã lỗi toàn cục
uint8_t Error_code_G = 0;

// Đếm tổng số task hiện có trong mảng
static uint32_t get_task_count(void) {
    uint32_t count = 0;
    for (int i = 0; i < SCH_MAX_TASKS; i++) {
        if (SCH_tasks_G[i].pTask != 0) count++;
    }
    return count;
}

void SCH_Init(void) {
    for (int i = 0; i < SCH_MAX_TASKS; i++) {
        SCH_tasks_G[i].pTask = 0;
        SCH_tasks_G[i].Delay = 0;
        SCH_tasks_G[i].Period = 0;
        SCH_tasks_G[i].RunMe = 0;
        SCH_tasks_G[i].TaskID = 0;
    }
    NextTaskID = 1;
    Error_code_G = 0;
}

/* ==========================================================
 * HÀM UPDATE: ĐẠT ĐỘ PHỨC TẠP O(1)
 * Chỉ xử lý task đầu tiên trong mảng (Index 0)
 * ========================================================== */
void SCH_Update(void) {
    if (SCH_tasks_G[0].pTask != 0) { // Nếu có task ở vị trí đầu
        if (SCH_tasks_G[0].Delay > 0) {
            SCH_tasks_G[0].Delay--;  // Giảm delay
        }
        if (SCH_tasks_G[0].Delay == 0) {
            SCH_tasks_G[0].RunMe = 1; // Bật cờ báo task sẵn sàng
        }
    }
}

/* ==========================================================
 * HÀM THÊM TASK: Độ phức tạp O(n)
 * Chèn task vào đúng vị trí để mảng luôn sắp xếp
 * ========================================================== */
uint32_t SCH_Add_Task(void (*pFunction)(void), uint32_t DELAY, uint32_t PERIOD) {
    uint32_t Index = 0;

    __disable_irq(); // Tắt ngắt để tránh xung đột dữ liệu

    // 1. Tìm vị trí chèn dựa trên Delay tương đối
    while (Index < SCH_MAX_TASKS &&
           SCH_tasks_G[Index].pTask != 0 &&
           DELAY >= SCH_tasks_G[Index].Delay) {
        DELAY -= SCH_tasks_G[Index].Delay; // Trừ dần delay tương đối
        Index++;
    }

    // Kiểm tra xem mảng đã đầy chưa
    if (Index >= SCH_MAX_TASKS || get_task_count() >= SCH_MAX_TASKS) {
        Error_code_G = ERROR_SCH_TOO_MANY_TASKS;
        __enable_irq();
        return NO_TASK_ID;
    }

    uint32_t current_task_count = get_task_count();

    // 2. Dịch chuyển các phần tử phía sau sang phải để lấy chỗ trống
    for (int i = current_task_count; i > Index; i--) {
        SCH_tasks_G[i] = SCH_tasks_G[i - 1];
    }

    // 3. Chèn task mới vào
    SCH_tasks_G[Index].pTask = pFunction;
    SCH_tasks_G[Index].Delay = DELAY;
    SCH_tasks_G[Index].Period = PERIOD;
    SCH_tasks_G[Index].RunMe = 0;
    SCH_tasks_G[Index].TaskID = NextTaskID++;

    // 4. Cập nhật lại Delay của task ngay phía sau (nếu có)
    if (Index + 1 < SCH_MAX_TASKS && SCH_tasks_G[Index + 1].pTask != 0) {
        SCH_tasks_G[Index + 1].Delay -= DELAY;
    }

    __enable_irq(); // Bật lại ngắt
    return SCH_tasks_G[Index].TaskID;
}

/* ==========================================================
 * HÀM XÓA TASK: Độ phức tạp O(n)
 * ========================================================== */
uint8_t SCH_Delete_Task(uint32_t taskID) {
    uint32_t Index = 0;

    __disable_irq();

    // Tìm vị trí của task theo ID
    while (Index < SCH_MAX_TASKS &&
          (SCH_tasks_G[Index].pTask == 0 || SCH_tasks_G[Index].TaskID != taskID)) {
        Index++;
    }

    if (Index >= SCH_MAX_TASKS) {
        Error_code_G = ERROR_SCH_CANNOT_DELETE_TASK;
        __enable_irq();
        return RETURN_ERROR; // Không tìm thấy
    }

    // Cộng dồn Delay của task bị xóa cho task phía sau nó
    if (Index + 1 < SCH_MAX_TASKS && SCH_tasks_G[Index + 1].pTask != 0) {
        SCH_tasks_G[Index + 1].Delay += SCH_tasks_G[Index].Delay;
    }

    // Dịch chuyển mảng sang trái để lấp đầy khoảng trống
    for (uint32_t i = Index; i < SCH_MAX_TASKS - 1; i++) {
        SCH_tasks_G[i] = SCH_tasks_G[i + 1];
    }

    // Xóa phần tử cuối cùng
    SCH_tasks_G[SCH_MAX_TASKS - 1].pTask = 0;
    SCH_tasks_G[SCH_MAX_TASKS - 1].Delay = 0;
    SCH_tasks_G[SCH_MAX_TASKS - 1].Period = 0;
    SCH_tasks_G[SCH_MAX_TASKS - 1].RunMe = 0;
    SCH_tasks_G[SCH_MAX_TASKS - 1].TaskID = 0;

    __enable_irq();
    return RETURN_NORMAL;
}

/* ==========================================================
 * HÀM DISPATCH: Chạy các task đã sẵn sàng trong while(1)
 * ========================================================== */
void SCH_Dispatch_Tasks(void) {
    // Chỉ xét task đầu tiên (vì mảng đã sắp xếp)
    if (SCH_tasks_G[0].pTask != 0 && SCH_tasks_G[0].RunMe > 0) {

        // Lưu lại con trỏ hàm và Period trước khi xóa
        void (*tempFunc)(void) = SCH_tasks_G[0].pTask;
        uint32_t period = SCH_tasks_G[0].Period;
        uint32_t taskID = SCH_tasks_G[0].TaskID;

        // 1. Chạy task
        (*tempFunc)();

        // 2. Xóa task này khỏi mảng (vì đã chạy xong)
        SCH_Delete_Task(taskID);

        // 3. Nếu là task tuần hoàn (Period > 0), thêm lại vào mảng
        if (period > 0) {
            SCH_Add_Task(tempFunc, period, period);
        }
    }
}
