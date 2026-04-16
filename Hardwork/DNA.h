#ifndef __DNA_H__
#define	__DNA_H__
#include "stm32f4xx_hal.h"
#include <string.h>
#include <stdio.h>
#include <stdint.h>

// 协议常量定义
#define STX         0x02
#define ETX         0x03
#define CMD_SEP     ','     // 0x2C

// 超时定义
#define CMD_TIMEOUT     100     // 命令超时时间(ms)
#define RX_BUFFER_SIZE  256     // 接收缓冲区大小

// 命令ID定义
#define CMD_SET_ADDR    "F6"    // 设置地址
#define CMD_READ_STATUS "A0"    // 读取状态
#define CMD_HV_ONOFF    "98"    // 高压开关
#define CMD_MODE        "99"    // 本地/远程模式切换
#define CMD_READ_ANA    "A1"    // 读取模拟通道
#define CMD_SET_GIVE    "A2"    // 设置给定值
#define CMD_READ_GIVE   "A3"    // 读取给定值
#define CMD_LOGIN       "F1"    // 用户登录
#define CMD_LOGOUT      "F0"    // 用户注销

// 响应状态
#define RESP_SUCCESS    '$'     // 成功响应

// 函数返回值
#define DNA_OK          0
#define DNA_ERR_ADDR    -1      // 地址错误
#define DNA_ERR_CMD     -2      // 命令错误
#define DNA_ERR_CSUM    -3      // 校验和错误
#define DNA_ERR_TIMEOUT -4      // 超时
#define DNA_ERR_RESP    -5      // 响应格式错误

// 数据结构定义
typedef struct {
    uint8_t addr;               // 电源地址
    uint8_t remote_mode;        // 远程模式标志
    uint32_t status_word;       // 状态字
    uint16_t hv_given;          // 高压给定
    uint16_t current_given;     // 电流给定
    uint16_t hv_feedback;       // 高压反馈
    uint16_t current_feedback;  // 电流反馈
    uint8_t interlock;          // 互锁状态
    uint8_t hv_on;              // 高压开状态
    uint8_t hv_off;              // 高压关状态
    uint8_t over_curr;			// 过流
	uint8_t over_volt;			// 过压
	uint8_t over_power;			// 过功率
	uint8_t power_err;			// 电源故障
} DNA_Status_t;

extern uint16_t rx_len;
extern uint8_t rx_complete;

// 函数声明
void DNA_Init(void);  // 改为WK2124端口号

int DNA_SendCommand(uint8_t wk_port, uint8_t addr, const char* cmd, const char* args, char* response, uint16_t resp_len);
int DNA_SetAddress(uint8_t wk_port,uint8_t current_addr, uint8_t new_addr);
int DNA_ReadStatus(uint8_t wk_port,uint8_t addr, DNA_Status_t *status);
int DNA_HVControl(uint8_t wk_port,uint8_t addr, uint8_t on);
int DNA_SetMode(uint8_t wk_port,uint8_t addr, uint8_t remote);
int DNA_SetGiven(uint8_t wk_port,uint8_t addr, uint16_t hv, uint16_t current);
int DNA_ReadGiven(uint8_t wk_port,uint8_t addr, uint16_t *hv, uint16_t *current);

void DNA_Test(uint8_t wk_port);

#endif

