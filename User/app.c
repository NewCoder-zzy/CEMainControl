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

	//CAN_Filter_Config();  //can初始化
	WK2124_Init(); //WK2124初始化
	TCP116S8_Init(); //TPC116S8初始化

	for(int i = 0; i<16; i++)
	{
		set_dac_volt(i,0x3FFF);
	}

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



		uint8_t test_data[8];
		test_data[0] = 0x55;
		test_data[1] = 0xaa;
		test_data[2] = 0x55;
		test_data[3] = 0xaa;
		test_data[4] = 0x55;
		test_data[5] = 0xaa;
		test_data[6] = 0x55;
		test_data[7] = 0xaa;

		WK2124_SendArray(1, test_data, 8);
		HAL_Delay(1000);
		WK2124_SendArray(2, test_data, 8);
		HAL_Delay(1000);
		WK2124_SendArray(3, test_data, 8);
		HAL_Delay(1000);
		WK2124_SendArray(4, test_data, 8);
		HAL_Delay(1000);

		get_adc_chip(&temp_adc);
	}
}

