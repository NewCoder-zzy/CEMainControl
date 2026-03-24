/*
 * @Author: Carter
 * @Date: 2025-01-07
 * @LastEditors:
 * @LastEditTime:
 * @Description: APP
 */
#include <stdio.h>
#include "math.h"
#include "app.h"
#include "main.h"
#include "can.h"
#include "CANCmd.h"


#include "can.h"
#include "spi.h"
#include "tim.h"
#include "usart.h"
#include "wk2124.h"


#define SLEEP_SYNC -1
#define SLEEPING 0
#define SLEEP_DONE 1


int32_t sleep_1ms(void)
{
	static size_t time = 0;
	if(uwTick != time)
	{
		time = uwTick;
		return SLEEP_DONE;
	}
	else
	{
		return SLEEPING;
	}
}

void app_init(void)
{

	//CAN_Filter_Config();  //can初始化
	WK2124_Init(); //WK2124初始化
    WK2124_Port_Init(1, 115200, 8, 1, 0);    	// 初始化串口1: 115200, 8数据位, 1停止位, 无校验
	WK2124_Port_Init(2, 115200, 8, 1, 0);		// 初始化串口2: 115200, 8数据位, 1停止位, 无校验
	WK2124_Port_Init(3, 115200, 8, 1, 0);		// 初始化串口3: 115200, 8数据位, 1停止位, 无校验
	WK2124_Port_Init(4, 115200, 8, 1, 0);		// 初始化串口4: 115200, 8数据位, 1停止位, 无校验
	HAL_Delay(1000);

	// 发送数据
    uint8_t test_data[] = "Hello WK2124!\r\n";
    WK2124_SendArray(1, test_data, sizeof(test_data) - 1);
	WK2124_SendArray(2, test_data, sizeof(test_data) - 1);
	WK2124_SendArray(3, test_data, sizeof(test_data) - 1);
	WK2124_SendArray(4, test_data, sizeof(test_data) - 1);

}
void app_run(void)
{
	while(1)
	{
		if (pCan1MsgInedx->rx_index != pCan1MsgInedx->execute_index)  
		{
			Can1CmdProcess(0,CAN1_RxBufferIndex[pCan1MsgInedx->execute_index]->command);
		}
		if (pCan2MsgInedx->rx_index != pCan2MsgInedx->execute_index)  
		{
			Can2CmdProcess(0,CAN2_RxBufferIndex[pCan2MsgInedx->execute_index]->command);
		}
	}
}

