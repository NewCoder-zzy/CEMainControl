#include "DNA.h"
#include "usart.h"
#include "wk2124.h"
#include <stdlib.h>
#include <string.h>

uint8_t rx_complete = 0;
#define MODE_Remote  1
#define MODE_Local   0

/**
 * @brief 清空接收缓冲区 (新增函数)是否需要
 */
static void DNA_ClearRxBuffer(uint8_t wk_port)
{
    rx_complete = 0;
    wk2124_port[wk_port-1].rx_len = 0;
}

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
    char data_part[64] = {0};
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
    //sprintf((char*)&buffer[idx], "%02X", checksum);
    buffer[idx++] = checksum;  // 只占1字节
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
    uint8_t addr = (uint8_t)strtol(addr_str, NULL, 16);  	//将一个字符串解析为十六进制数，并将其转换为 uint8_t 类型
    if(out_addr) *out_addr = addr;                       	//如果指针 out_addr 不为空，就把 addr 的值存到它指向的那个地址里去。
    
    // 提取命令
    if(response[3] == ',' && out_cmd) 
    {
        out_cmd[0] = response[4];
        out_cmd[1] = response[5];
        out_cmd[2] = 0;
    }
    
    // 提取数据   uint8转char
    char data_part[64];
    uint16_t data_len = len - 3;  // 减去STX、校验和(1字节)、ETX
    for(uint16_t i = 0; i < data_len; i++)
    {
        data_part[i] = response[i+1];  // 跳过STX
    }
    data_part[data_len] = 0;
    
    //提取校验和
    uint8_t recv_csum = response[len-2];
    // 重新计算校验和
    uint8_t calc_csum = DNA_CalculateChecksum(data_part);
    
    if(calc_csum != recv_csum)
    {
    	printf("%x = %x\r\n",calc_csum,recv_csum);
        return DNA_ERR_CSUM;
    }
    
    // 提取数据部分(去掉末尾的逗号)
    if(out_data) 
    {
    	// 提取：第3个逗号 和 最后一个逗号 之间的数据
    	uint16_t start = 0;
    	uint16_t end = 0;
    	int comma_count = 0;

    	// 第一步：遍历找到所有逗号，记录第3个逗号位置 + 最后一个逗号位置
    	for(uint16_t i = 0; i < data_len; i++)
    	{
    	    if(data_part[i] == ',')
    	    {
    	        comma_count++;

    	        // 第3个逗号 → 记录起始位置（逗号后一位）
    	        if(comma_count == 2)
    	        {
    	            start = i + 1;
    	        }

    	        // 每次遇到逗号都更新 end → 最终 end = 最后一个逗号的位置
    	        end = i;
    	    }
    	}

    	// 第二步：拷贝 start 到 end 之间的内容（第3个逗号 ~ 最后一个逗号）
    	if(comma_count >= 2 && start < end)
    	{
    	    uint16_t copy_len = end - start;

    	    // 安全拷贝（防止越界）
    	    strncpy(out_data, data_part + start, copy_len);
    	    out_data[copy_len] = '\0';
    	}
    	else
    	{
    	    // 没找到 → 清空
    	    out_data[0] = '\0';
    	}
    }
    
    return DNA_OK;
}

/**
 * @brief 初始化DNA模块
 */
void DNA_Init()
{
    wk2124_port[0].rx_len = 0;
    wk2124_port[1].rx_len = 0;
    wk2124_port[2].rx_len = 0;
    wk2124_port[3].rx_len = 0;
    rx_complete = 0;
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
int DNA_SendCommand(uint8_t wk_port, uint8_t addr, const char* cmd, const char* args, char* response, uint16_t resp_len)
{
    uint8_t tx_cmd[32];
    uint16_t tx_len;
    uint8_t rx_data[32] = {0};
    uint16_t rx_index = 0;
    uint32_t tick_start;
    
    if(addr < 0x01 || addr > 0x7F) 
    {
        return DNA_ERR_ADDR;
    }
    
    DNA_ClearRxBuffer(wk_port);  // 发送前清空接收缓冲区？？？？？？

    // 构建命令
    tx_len = DNA_BuildCommand(addr, cmd, args, tx_cmd);
    
    // 发送命令
    if(WK2124_SendArray(wk_port, tx_cmd, tx_len) != HAL_OK) {
        return DNA_ERR_TIMEOUT;
    }
    
    // 等待接收响应
    tick_start = HAL_GetTick();
    rx_index = 0;
    
    while(HAL_GetTick() - tick_start < CMD_TIMEOUT) 
    {
        if(rx_complete) 
        {
            rx_complete = 0;
            if (WkUartProcess()){
                printf("WKUartProcess error\r\n");}
            else{
                printf("WKUartProcess success\r\n");}
            
            // 复制接收到的数据
            for(uint16_t i = 0; i < wk2124_port[wk_port-1].rx_len && i < sizeof(rx_data); i++) 
            {
                rx_data[i] = wk2124_port[wk_port-1].rx_buffer[i];
                printf("rx data[%d] = %x\r\n ", i,rx_data[i]);
            }
            
            // 解析响应
            uint8_t resp_addr;
            char resp_cmd[2] = {0};
            char resp_data[32] = {0};
            int ret = DNA_ParseResponse(rx_data, wk2124_port[wk_port-1].rx_len, &resp_addr, resp_cmd, resp_data);
            
            if(ret == DNA_OK) 
            {
                if(resp_addr == addr && strcmp(resp_cmd, cmd) == 0)
                {
                    if(response)
                    {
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
int DNA_SetAddress(uint8_t wk_port,uint8_t current_addr, uint8_t new_addr)
{
    char args[8];
    char response[16];
    
    sprintf(args, "%02X", new_addr);
    int ret = DNA_SendCommand(wk_port,current_addr, CMD_SET_ADDR, args, response, sizeof(response));
    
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
int DNA_ReadStatus(uint8_t wk_port,uint8_t addr, DNA_Status_t *status)
{
    char response[32];
    int ret = DNA_SendCommand(wk_port,addr, CMD_READ_STATUS, NULL, response, sizeof(response));
    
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
        	status->status_word = strtoul(token, NULL, 10);
            
            // 解析状态字
            status->over_curr = (status->status_word >> 1) & 1;     // bit1
            status->over_volt = (status->status_word >> 3) & 1;     // bit3
            status->hv_on = (status->status_word >> 4) & 1;     	// bit4
            status->power_err = (status->status_word >> 26) & 1;	// bit26
            status->interlock = (status->status_word >> 27) & 1;	// bit27
            status->hv_off = (status->status_word >> 28) & 1;		// bit28
            status->over_power = (status->status_word >> 30) & 1;	// bit30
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
int DNA_HVControl(uint8_t wk_port,uint8_t addr, uint8_t on)
{
    char args[4];
    char response[8];
    
    sprintf(args, "%d", on ? 1 : 0);
    int ret = DNA_SendCommand(wk_port,addr, CMD_HV_ONOFF, args, response, sizeof(response));
    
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
int DNA_SetMode(uint8_t wk_port, uint8_t addr, uint8_t remote)
{
    char args[4];
    char response[8];
    
    sprintf(args, "%d", remote ? 1 : 0);
    int ret = DNA_SendCommand(wk_port,addr, CMD_MODE, args, response, sizeof(response));
    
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
int DNA_SetGiven(uint8_t wk_port, uint8_t addr, uint16_t hv, uint16_t current)
{
    char args[32];
    char response[8];
    
    // 格式: 5,高压,电流,0,0
    sprintf(args, "5,%d,%d,0,0", hv, current);
    int ret = DNA_SendCommand(wk_port,addr, CMD_SET_GIVE, args, response, sizeof(response));
    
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
int DNA_ReadGiven(uint8_t wk_port,uint8_t addr, uint16_t *hv, uint16_t *current)
{
    char response[32];
    int ret = DNA_SendCommand(wk_port,addr, CMD_READ_GIVE, "5", response, sizeof(response));
    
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





//使用实例

extern UART_HandleTypeDef huart1;

void DNA_Test(uint8_t wk_port)
{

	//DNA_SendCommand(PORT1, 0x01, CMD_SET_ADDR, "01", NULL, 0);
	//DNA_SendCommand(PORT1, 0x01, CMD_READ_STATUS, NULL, NULL, 0);

    DNA_Status_t status;
    int ret;
    
    // 初始化
    DNA_Init();
    WK2124_Init();

    // 1. 设置电源地址(将地址0x10改为0x01)
    ret = DNA_SetAddress(wk_port, 0x01, 0x01);
    if(ret == DNA_OK) {
        printf("address set success\r\n");
    }
    else{
    	printf("address set error = %d\r\n",ret);
    }
    
    // 2. 设置为远程模式
    ret = DNA_SetMode(wk_port, 0x01, MODE_Remote);
    if(ret == DNA_OK) {
    	printf("Remote Mode set success\r\n");
	}
	else{
		printf("Remote Mode set error = %d\r\n",ret);
	}
    
    // 3. 设置给定值(1000对应约1.83V输出)  //电压量程20Kv对应54600
    ret = DNA_SetGiven(wk_port, 0x01, 5460, 50000);
    if(ret == DNA_OK) {
    	printf("Value set success\r\n");
    }
    else{
    	printf("Value set error\r\n");
    }
    
    // 4. 开启高压
    ret = DNA_HVControl(wk_port, 0x01, 1);
    if(ret == DNA_OK) {
        printf("Open success\r\n");
    }
    else{
    	printf("Open error\r\n");
    }
    // 5. 读取状态
    ret = DNA_ReadStatus(wk_port, 0x01, &status);
    if(ret == DNA_OK) {
        printf("mode: %d, hv_state: on = %d,off = %d\r\n",status.remote_mode, status.hv_on, status.hv_off);
        printf("power err: %d, lock: %d\r\n",status.power_err,status.interlock);
        printf("curr state: %d, volt state: %d, power state: %d\r\n",status.over_curr, status.over_volt, status.over_power);
    }

    //6. 关闭高压
    ret = DNA_HVControl(wk_port, 0x01, 0);
    if(ret == DNA_OK) {
        printf("Close success\r\n");
    }
    else{
    	printf("Close error\r\n");
    }
    

    // 7. 读取状态
    ret = DNA_ReadStatus(wk_port, 0x01, &status);
    if(ret == DNA_OK) {
        printf("mode: %d, hv_state: on = %d,off = %d\r\n",status.remote_mode, status.hv_on, status.hv_off);
        printf("power err: %d, lock: %d\r\n",status.power_err,status.interlock);
        printf("curr state: %d, volt state: %d, power state: %d\r\n",status.over_curr, status.over_volt, status.over_power);
    }
    
    // 8. 读取给定值
    uint16_t hv, curr;
    ret = DNA_ReadGiven(wk_port, 0x01, &hv, &curr);
    if(ret == DNA_OK) {
        printf("hv set: %d, curr set: %d\r\n", hv, curr);
    }
}
