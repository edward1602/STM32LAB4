/*
 * scheduler.c
 *
 *  Created on: Nov 3, 2025
 *      Author: Acer
 */


#include "scheduler.h"

sTasks SCH_tasks_G[SCH_MAX_TASKS];
uint8_t current_index_task = 0;

void SCH_Init(void){
    unsigned char i;
    for (i = 0; i < SCH_MAX_TASKS; i++) {
        SCH_tasks_G[i].pTask = 0;
        SCH_tasks_G[i].Delay = 0;
        SCH_tasks_G[i].Period = 0;
        SCH_tasks_G[i].RunMe = 0;
        SCH_tasks_G[i].TaskID = 0;
        SCH_tasks_G[i].DeltaTime = 0;
    }
    current_index_task = 0;
}

uint32_t SCH_Add_Task(void(*pFunction)(), uint32_t DELAY, uint32_t PERIOD){
    // 1. Tìm slot trống
    unsigned char emptySlot = SCH_MAX_TASKS;
    for(int i = 0; i < SCH_MAX_TASKS; i++){
        if(SCH_tasks_G[i].pTask == 0){
            emptySlot = i;
            break;
        }
    }
    
    if(emptySlot == SCH_MAX_TASKS){
        return SCH_MAX_TASKS; 
    }
    
    // 2. Tìm vị trí chèn theo thứ tự thời gian
    int insertPos = 0;
    uint32_t thoigiantichluy = 0;
    uint32_t thoigianmuctieu = DELAY; 
    
    // Tích lũy thời gian để tìm vị trí chèn
    while(insertPos < emptySlot && SCH_tasks_G[insertPos].pTask != 0){
        if(thoigiantichluy + SCH_tasks_G[insertPos].DeltaTime >= thoigianmuctieu){
            break;  
        }
        thoigiantichluy += SCH_tasks_G[insertPos].DeltaTime;
        insertPos++;
    }
    
    // 3. Dịch chuyển các tasks để tạo chỗ
    for(int j = emptySlot; j > insertPos; j--){
        SCH_tasks_G[j] = SCH_tasks_G[j - 1];
    }
    
    // 4. Tính DeltaTime tương đối
    uint32_t newDeltaTime;
    if(insertPos == 0){
        newDeltaTime = thoigianmuctieu;  
    } else {
        // DeltaTime = khoảng cách từ thời điểm tích lũy hiện tại đến thoigianmuctieu
        newDeltaTime = thoigianmuctieu - thoigiantichluy;
    }
    
    // 5. Cập nhật DeltaTime của task tiếp theo
    if(insertPos < SCH_MAX_TASKS - 1 && SCH_tasks_G[insertPos+1].pTask != 0){
        SCH_tasks_G[insertPos+1].DeltaTime -= newDeltaTime;
    }
    
    // 6. Thêm task mới
    SCH_tasks_G[insertPos].pTask = pFunction;
    SCH_tasks_G[insertPos].Delay = DELAY;
    SCH_tasks_G[insertPos].Period = PERIOD;
    SCH_tasks_G[insertPos].DeltaTime = newDeltaTime;
    SCH_tasks_G[insertPos].RunMe = 0;
    SCH_tasks_G[insertPos].TaskID = current_index_task++;
    
    return insertPos;
}

void SCH_Update(void){
    if (SCH_tasks_G[0].pTask != 0) {
        if (SCH_tasks_G[0].DeltaTime == 0) {
            SCH_tasks_G[0].RunMe += 1;
        } else {
            SCH_tasks_G[0].DeltaTime -= 1;
        }
    }
}

uint8_t SCH_Delete_Task(uint32_t taskID)
{
    uint8_t Return_code = RETURN_ERROR;

    for(int i = 0; i < SCH_MAX_TASKS; i++){
        if(SCH_tasks_G[i].TaskID == taskID && SCH_tasks_G[i].pTask != 0){
            // Cập nhật DeltaTime của task tiếp theo (nếu có)
            if(i < SCH_MAX_TASKS - 1 && SCH_tasks_G[i + 1].pTask != 0){
                SCH_tasks_G[i + 1].DeltaTime += SCH_tasks_G[i].DeltaTime;
            }
            
            // Dịch chuyển các tasks sau lên để lấp chỗ trống
            for(int j = i; j < SCH_MAX_TASKS - 1; j++){
                SCH_tasks_G[j] = SCH_tasks_G[j + 1];
            }
            
            // Xóa task cuối cùng
            SCH_tasks_G[SCH_MAX_TASKS - 1].pTask = 0x0000;
            SCH_tasks_G[SCH_MAX_TASKS - 1].Delay = 0;
            SCH_tasks_G[SCH_MAX_TASKS - 1].DeltaTime = 0;
            SCH_tasks_G[SCH_MAX_TASKS - 1].Period = 0;
            SCH_tasks_G[SCH_MAX_TASKS - 1].RunMe = 0;
            SCH_tasks_G[SCH_MAX_TASKS - 1].TaskID = 0;
            
            Return_code = RETURN_NORMAL;
            break;
        }
    }

    return Return_code; 
}

void SCH_Dispatch_Tasks(void){
    // Chỉ xử lý task đầu tiên (index 0)
    if (SCH_tasks_G[0].RunMe > 0 && SCH_tasks_G[0].pTask != 0) {
        // Lưu thông tin task trước khi thực thi
        void (*taskFunction)(void) = SCH_tasks_G[0].pTask;
        uint32_t taskPeriod = SCH_tasks_G[0].Period;
        uint32_t originalTaskID = SCH_tasks_G[0].TaskID;
        
        // Thực thi task
        (*SCH_tasks_G[0].pTask)(); 
        SCH_tasks_G[0].RunMe -= 1;
        
        // Sử dụng SCH_Delete_Task để xóa task đã thực thi
        SCH_Delete_Task(originalTaskID);
        
        // Nếu task có Period, thêm lại vào scheduler với TaskID cũ
        if (taskPeriod > 0) {
            uint32_t newIndex = SCH_Add_Task(taskFunction, taskPeriod, taskPeriod);
            // Khôi phục TaskID gốc để có thể xóa task đúng cách
            if(newIndex < SCH_MAX_TASKS) {
                SCH_tasks_G[newIndex].TaskID = originalTaskID;
                current_index_task--; // Điều chỉnh lại counter
            }
        }
    }
}









