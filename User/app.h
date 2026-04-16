
#ifndef __APP_H
#define __APP_H


#include <stdint.h>

#define Version  "HES-CEMainF407-Test0.0.0.0"

// 步骤定义
typedef enum {
    STEP_START = 0,
    STEP_SEND_CMD1,           // 发送第1条指令
    STEP_WAIT_ACK1,           // 等待第1条应答
    STEP_SEND_CMD2,           // 发送第2条指令
    STEP_WAIT_ACK2,           // 等待第2条应答
    STEP_SEND_CMD3,           // 发送第3条指令
    STEP_WAIT_ACK3,           // 等待第3条应答
    STEP_COMPLETE,            // 流程完成
    STEP_ERROR                // 错误处理
} FlowStep_t;

// 状态机结构体
typedef struct {
    FlowStep_t step;          // 当前步骤
    uint8_t retry_count;      // 重试次数
    uint32_t start_time;      // 开始等待的时间
    uint8_t cmd_result;       // 指令执行结果
} FlowMachine_t;


void app_init(void);
void app_run(void);

#endif

