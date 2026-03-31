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
#include "adc.h"
#include "spi.h"
#include "tim.h"
#include "usart.h"
#include "wk2124.h"
#include "TPC116S8.h"


#define SLEEP_SYNC -1
#define SLEEPING 0
#define SLEEP_DONE 1


uint32_t temp_adc;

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

	CAN1_Filter_Config();  //can1初始化
	CAN2_Filter_Config();  //can1初始化
	WK2124_Init();         //WK2124初始化
	TCP116S8_Init();       //TPC116S8初始化

	for(int i = 0; i<16; i++)
	{
		set_dac_volt(i,0x3FFF);
	}

	uint8_t test_data[8] = {0x01,0x02,0x03,0x04,0x05,0x06,0x07,0x08};
	WK2124_SendArray(1, test_data, 8);
	WK2124_SendArray(2, test_data, 8);
	WK2124_SendArray(3, test_data, 8);
	WK2124_SendArray(4, test_data, 8);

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

		get_adc_chip(&temp_adc);
	}
}

