#include "DNA.h"
#include "DataStruct.h"
#include "usart.h"
#include "SEGGER_RTT.h"
#include "SEGGER_RTT_Conf.h"

static UART_HandleTypeDef *dna_uart = NULL;
static uint8_t rx_buffer[RX_BUFFER_SIZE];
static uint8_t rx_len = 0;
static uint8_t rx_complete = 0;

/**
 * @brief 计算校验和 (根据协议: 累加和取反+1, 然后bit7清零, bit6置1)
 * @param data ASCII数据部分
 * @return 校验和字节 (0x40-0x7F)
 */
static uint8_t DNA_CalculateChecksum(const char* data)
{
    uint32_t sum = 0;
    
    // 累加ASCII值
    for(int i = 0; data[i]; i++) {
        sum += (uint8_t)data[i];
    }
    
    // 取反加一(低8位)
    uint8_t checksum = (uint8_t)(0 - (sum & 0xFF));
    
    // bit7清零, bit6置1
    checksum = (checksum & 0x7F) | 0x40;
    
    return checksum;
}

/**
 * @brief 构建完整命令帧
 * @param addr 电源地址
 * @param cmd 命令(2字符)
 * @param args 参数(可选,可为NULL)
 * @param buffer 输出缓冲区
 * @return 命令帧长度
 */
static uint16_t DNA_BuildCommand(uint8_t addr, const char* cmd, const char* args, uint8_t* buffer)
{
    char data_part[64];
    uint16_t idx = 0;
    
    // 构建ASCII数据部分: "ADDR,CMD,ARG,"
    if(args && args[0]) {
        sprintf(data_part, "%02X,%s,%s,", addr, cmd, args);
    } else {
        sprintf(data_part, "%02X,%s,", addr, cmd);
    }
    
    // 计算校验和
    uint8_t checksum = DNA_CalculateChecksum(data_part);
    
    // 构建完整帧: STX + 数据部分 + 校验和 + ETX
    buffer[idx++] = STX;
    for(int i = 0; data_part[i]; i++) {
        buffer[idx++] = data_part[i];
    }
    sprintf((char*)&buffer[idx], "%02X", checksum);
    idx += 2;
    buffer[idx++] = ETX;
    
    return idx;
}

/**
 * @brief 解析响应帧
 * @param response 响应数据
 * @param len 数据长度
 * @param out_addr 返回地址(可选)
 * @param out_cmd 返回命令(可选)
 * @param out_data 返回数据部分(可选)
 * @return 状态码
 */
static int DNA_ParseResponse(uint8_t* response, uint16_t len, 
                            uint8_t* out_addr, char* out_cmd, char* out_data)
{
    if(len < 6 || response[0] != STX || response[len-1] != ETX) {
        return DNA_ERR_RESP;
    }
    
    // 提取地址
    char addr_str[3] = {response[1], response[2], 0};
    uint8_t addr = (uint8_t)strtol(addr_str, NULL, 16);
    if(out_addr) *out_addr = addr;
    
    // 提取命令
    if(response[4] == ',' && out_cmd) {
        out_cmd[0] = response[5];
        out_cmd[1] = response[6];
        out_cmd[2] = 0;
    }
    
    // 提取校验和
    char csum_str[3] = {response[len-3], response[len-2], 0};
    uint8_t recv_csum = (uint8_t)strtol(csum_str, NULL, 16);
    
    // 重新计算校验和
    char data_part[64];
    uint16_t data_len = len - 4;  // 减去STX、校验和(2字节)、ETX
    for(uint16_t i = 0; i < data_len; i++) {
        data_part[i] = response[i+1];  // 跳过STX
    }
    data_part[data_len] = 0;
    
    uint8_t calc_csum = DNA_CalculateChecksum(data_part);
    
    if(calc_csum != recv_csum) {
        return DNA_ERR_CSUM;
    }
    
    // 提取数据部分(去掉末尾的逗号)
    if(out_data) {
        // 从第8个字符开始(跳过"ADDR,CMD,")
        uint16_t start = 0;
        for(uint16_t i = 0; i < data_len; i++) {
            if(data_part[i] == ',' && start == 0) start = i+1;
            else if(data_part[i] == ',' && start > 0) {
                strncpy(out_data, data_part + start, i - start);
                out_data[i - start] = 0;
                break;
            }
        }
    }
    
    return DNA_OK;
}

/**
 * @brief 初始化DNA模块
 */
void DNA_Init(UART_HandleTypeDef *huart)
{
    dna_uart = huart;
    rx_len = 0;
    rx_complete = 0;
    
    // 启动中断接收
    HAL_UART_Receive_IT(dna_uart, rx_buffer, 1);
}

/**
 * @brief 发送命令并等待响应
 * @param addr 电源地址
 * @param cmd 命令(2字符)
 * @param args 参数(可为NULL)
 * @param response 响应缓冲区
 * @param resp_len 缓冲区大小
 * @return 状态码
 */
int DNA_SendCommand(uint8_t addr, const char* cmd, const char* args, char* response, uint16_t resp_len)
{
    uint8_t tx_cmd[32];
    uint16_t tx_len;
    uint8_t rx_data[32];
    uint16_t rx_index = 0;
    uint32_t tick_start;
    
    if(addr < 0x01 || addr > 0x7F) {
        return DNA_ERR_ADDR;
    }
    
    // 构建命令
    tx_len = DNA_BuildCommand(addr, cmd, args, tx_cmd);
    
    // 发送命令
    HAL_UART_Transmit(dna_uart, tx_cmd, tx_len, CMD_TIMEOUT);
    
    // 等待接收响应
    tick_start = HAL_GetTick();
    rx_index = 0;
    
    while(HAL_GetTick() - tick_start < CMD_TIMEOUT) {
        if(rx_complete) {
            rx_complete = 0;
            
            // 复制接收到的数据
            for(uint16_t i = 0; i < rx_len && i < sizeof(rx_data); i++) {
                rx_data[i] = rx_buffer[i];
            }
            
            // 解析响应
            uint8_t resp_addr;
            char resp_cmd[4];
            char resp_data[32];
            int ret = DNA_ParseResponse(rx_data, rx_len, &resp_addr, resp_cmd, resp_data);
            
            if(ret == DNA_OK) {
                if(resp_addr == addr && strcmp(resp_cmd, cmd) == 0) {
                    if(response) {
                        strncpy(response, resp_data, resp_len);
                    }
                    return DNA_OK;
                }
            }
            return ret;
        }
        HAL_Delay(1);
    }
    
    return DNA_ERR_TIMEOUT;
}

/**
 * @brief 设置电源地址
 * @param current_addr 当前地址
 * @param new_addr 新地址
 * @return 状态码
 */
int DNA_SetAddress(uint8_t current_addr, uint8_t new_addr)
{
    char args[8];
    char response[16];
    
    sprintf(args, "%02X", new_addr);
    int ret = DNA_SendCommand(current_addr, CMD_SET_ADDR, args, response, sizeof(response));
    
    if(ret == DNA_OK && response[0] == '$') {
        return DNA_OK;
    }
    return ret;
}

/**
 * @brief 读取电源状态
 * @param addr 电源地址
 * @param status 状态结构体指针
 * @return 状态码
 */
int DNA_ReadStatus(uint8_t addr, DNA_Status_t *status)
{
    char response[32];
    int ret = DNA_SendCommand(addr, CMD_READ_STATUS, NULL, response, sizeof(response));
    
    if(ret == DNA_OK) {
        // 解析响应格式: ARG1,ARG2
        char *p = response;
        char *token;
        
        // ARG1: 远程模式标志
        token = strtok(p, ",");
        if(token) status->remote_mode = atoi(token);
        
        // ARG2: 状态字
        token = strtok(NULL, ",");
        if(token) {
            status->status_word = atol(token);
            
            // 解析状态字
            status->hv_on = (status->status_word >> 4) & 1;     // bit4
            status->interlock = (status->status_word >> 27) & 1; // bit27
        }
        
        return DNA_OK;
    }
    
    return ret;
}

/**
 * @brief 控制高压开关
 * @param addr 电源地址
 * @param on 1:开, 0:关
 * @return 状态码
 */
int DNA_HVControl(uint8_t addr, uint8_t on)
{
    char args[4];
    char response[8];
    
    sprintf(args, "%d", on ? 1 : 0);
    int ret = DNA_SendCommand(addr, CMD_HV_ONOFF, args, response, sizeof(response));
    
    if(ret == DNA_OK && response[0] == '$') {
        return DNA_OK;
    }
    return ret;
}

/**
 * @brief 设置本地/远程模式
 * @param addr 电源地址
 * @param remote 1:远程模式, 0:本地模式
 * @return 状态码
 */
int DNA_SetMode(uint8_t addr, uint8_t remote)
{
    char args[4];
    char response[8];
    
    sprintf(args, "%d", remote ? 1 : 0);
    int ret = DNA_SendCommand(addr, CMD_MODE, args, response, sizeof(response));
    
    if(ret == DNA_OK && response[0] == '$') {
        return DNA_OK;
    }
    return ret;
}

/**
 * @brief 设置给定值(高压和电流)
 * @param addr 电源地址
 * @param hv 高压给定值(0-54600)
 * @param current 电流给定值(0-54600)
 * @return 状态码
 */
int DNA_SetGiven(uint8_t addr, uint16_t hv, uint16_t current)
{
    char args[32];
    char response[8];
    
    // 格式: 5,高压,电流,0,0
    sprintf(args, "5,%d,%d,0,0", hv, current);
    int ret = DNA_SendCommand(addr, CMD_SET_GIVE, args, response, sizeof(response));
    
    if(ret == DNA_OK && response[0] == '$') {
        return DNA_OK;
    }
    return ret;
}

/**
 * @brief 读取给定值
 * @param addr 电源地址
 * @param hv 返回高压给定值
 * @param current 返回电流给定值
 * @return 状态码
 */
int DNA_ReadGiven(uint8_t addr, uint16_t *hv, uint16_t *current)
{
    char response[32];
    int ret = DNA_SendCommand(addr, CMD_READ_GIVE, "5", response, sizeof(response));
    
    if(ret == DNA_OK) {
        // 格式: 5,高压,电流,备用,备用,备用
        char *p = response;
        char *token;
        
        token = strtok(p, ",");  // 跳过"5"
        token = strtok(NULL, ",");
        if(token && hv) *hv = atoi(token);
        
        token = strtok(NULL, ",");
        if(token && current) *current = atoi(token);
        
        return DNA_OK;
    }
    
    return ret;
}

/**
 * @brief 串口接收中断回调(在stm32f1xx_it.c中调用)
 */
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    if(huart == dna_uart) {
        static uint8_t receiving = 0;
        uint8_t data = rx_buffer[0];
        
        if(data == STX) {
            // 开始新帧
            receiving = 1;
            rx_len = 0;
            rx_buffer[rx_len++] = data;
        }
        else if(receiving) {
            rx_buffer[rx_len++] = data;
            
            if(data == ETX) {
                // 帧接收完成
                receiving = 0;
                rx_complete = 1;
            }
            else if(rx_len >= RX_BUFFER_SIZE) {
                // 缓冲区满
                receiving = 0;
                rx_len = 0;
            }
        }
        
        // 继续接收
        HAL_UART_Receive_IT(dna_uart, rx_buffer, 1);
    }
}





//使用实例

extern UART_HandleTypeDef huart1;

void DNA_Test(void)
{
    DNA_Status_t status;
    int ret;
    
    // 初始化
    DNA_Init(&huart1);
    
    // 1. 设置电源地址(将地址0x10改为0x01)
    ret = DNA_SetAddress(0x10, 0x01);
    if(ret == DNA_OK) {
        printf("地址设置成功\r\n");
    }
    
    // 2. 设置为远程模式
    ret = DNA_SetMode(0x01, 1);
    if(ret == DNA_OK) {
        printf("远程模式设置成功\r\n");
    }
    
    // 3. 设置给定值(1000对应约1.83V输出)
    ret = DNA_SetGiven(0x01, 1000, 500);
    if(ret == DNA_OK) {
        printf("给定值设置成功\r\n");
    }
    
    // 4. 开启高压
    ret = DNA_HVControl(0x01, 1);
    if(ret == DNA_OK) {
        printf("高压开启成功\r\n");
    }
    
    // 5. 读取状态
    ret = DNA_ReadStatus(0x01, &status);
    if(ret == DNA_OK) {
        printf("远程模式: %d, 高压状态: %d, 互锁: %d\r\n",
               status.remote_mode, status.hv_on, status.interlock);
    }
    
    // 6. 读取给定值
    uint16_t hv, curr;
    ret = DNA_ReadGiven(0x01, &hv, &curr);
    if(ret == DNA_OK) {
        printf("高压给定: %d, 电流给定: %d\r\n", hv, curr);
    }
}