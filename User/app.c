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
#include "adc.h"
#include "spi.h"
#include "tim.h"
#include "usart.h"
#include "wk2124.h"
#include "TPC116S8.h"
#include "stm32f4xx_it.h"


#include "DNA.h"

#define SLEEP_SYNC -1
#define SLEEPING 0
#define SLEEP_DONE 1


uint32_t temp_adc;
FlowMachine_t MyFlowMachine;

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

// 发送指令1：启动电机
void Flow_SendCommand1(void) {
    uint8_t tx_data[8] = {0x10};  // CMD_START_MOTOR = 0x10
    CAN_SendData(0x100, tx_data, 1);
}

// 发送指令2：设置速度
void Flow_SendCommand2(void) {
    uint8_t tx_data[8] = {0x12, 100};  // CMD_SET_SPEED = 0x12, 速度=100
    CAN_SendData(0x100, tx_data, 2);
}

// 发送指令3：查询状态
void Flow_SendCommand3(void) {
    uint8_t tx_data[8] = {0x13};  // CMD_GET_STATUS = 0x13
    CAN_SendData(0x100, tx_data, 1);
}

// 检查是否收到应答
uint8_t Flow_CheckAck(uint32_t expected_id, uint8_t *ack_code) {
    uint8_t rx_data[8];
    uint8_t rx_len;
    
    //if(CAN_GetAck(expected_id, ack_code, rx_data, &rx_len))
    //{
    //    return 1;
    //}
    return 0;
}

// 超时时间（毫秒）
#define ACK_TIMEOUT_MS    100
#define MAX_RETRY_COUNT   3
void MachineProcessTask(FlowMachine_t *fsm)
{
	uint8_t ack_code;
    uint8_t rx_data[8];
    uint8_t rx_len;
    
    switch(fsm->step) 
	{
        case STEP_START:
            printf("流程开始\r\n");
            fsm->step = STEP_SEND_CMD1;
            fsm->retry_count = 0;
            break;
            
        case STEP_SEND_CMD1:
            printf("发送指令1: 启动电机\r\n");
            //CAN_Send_Msg(&hcan1, CAN1_ID_CT, CAN1_ID_M1, 0x04, 2, dummy);
            fsm->start_time = HAL_GetTick();  // 记录发送时间
            fsm->step = STEP_WAIT_ACK1;
            break;
            
        case STEP_WAIT_ACK1:
            // 检查是否收到应答
            if(Flow_CheckAck(0x101, &ack_code)) {
                if(ack_code == 0x80) {  // ACK_SUCCESS
                    printf("指令1成功,继续下一步\r\n");
                    fsm->step = STEP_SEND_CMD2;
                    fsm->retry_count = 0;
                } else {
                    printf("指令1失败,应答码: 0x%02X\r\n", ack_code);
                    fsm->step = STEP_ERROR;
                }
            }
            // 检查超时
            else if((HAL_GetTick() - fsm->start_time) > ACK_TIMEOUT_MS) {
                fsm->retry_count++;
                if(fsm->retry_count < MAX_RETRY_COUNT) {
                    printf("指令1超时,重试 %d/%d\r\n", fsm->retry_count, MAX_RETRY_COUNT);
                    fsm->step = STEP_SEND_CMD1;  // 重新发送
                } else {
                    printf("指令1超时,重试次数用尽\r\n");
                    fsm->step = STEP_ERROR;
                }
            }
            break;
            
        case STEP_SEND_CMD2:
            printf("发送指令2: 设置速度100\r\n");
           //CAN_Send_Msg(&hcan1, CAN1_ID_CT, CAN1_ID_M1, 0x04, 2, dummy);
            fsm->start_time = HAL_GetTick();
            fsm->step = STEP_WAIT_ACK2;
            break;
            
        case STEP_WAIT_ACK2:
            if(Flow_CheckAck(0x101, &ack_code)) {
                if(ack_code == 0x80) {
                    printf("指令2成功,继续下一步\r\n");
                    fsm->step = STEP_SEND_CMD3;
                    fsm->retry_count = 0;
                } else {
                    printf("指令2失败\r\n");
                    fsm->step = STEP_ERROR;
                }
            }
            else if((HAL_GetTick() - fsm->start_time) > ACK_TIMEOUT_MS) {
                fsm->retry_count++;
                if(fsm->retry_count < MAX_RETRY_COUNT) {
                    printf("指令2超时,重试\r\n");
                    fsm->step = STEP_SEND_CMD2;
                } else {
                    fsm->step = STEP_ERROR;
                }
            }
            break;
            
        case STEP_SEND_CMD3:
            printf("发送指令3: 查询状态\r\n");
            //CAN_Send_Msg(&hcan1, CAN1_ID_CT, CAN1_ID_M1, 0x04, 2, dummy);
            fsm->start_time = HAL_GetTick();
            fsm->step = STEP_WAIT_ACK3;
            break;
            
        case STEP_WAIT_ACK3:
            if(Flow_CheckAck(0x101, &ack_code)) {
                printf("指令3成功,流程完成！\r\n");
                fsm->step = STEP_COMPLETE;
            }
            else if((HAL_GetTick() - fsm->start_time) > ACK_TIMEOUT_MS) {
                printf("指令3超时\r\n");
                fsm->step = STEP_ERROR;
            }
            break;
            
        case STEP_COMPLETE:
            printf("所有指令执行完成\r\n");
            // 可以重新开始或进入空闲
            fsm->step = STEP_START;  // 循环执行
            // 或者 fsm->step = STEP_IDLE;  // 停止
            break;
            
        case STEP_ERROR:
            printf("流程出错，停止执行\r\n");
            // 可以在这里做错误恢复
            // fsm->step = STEP_START;  // 重新开始
            break;
            
        default:
            break;
    }
}

#define PORT1  4
#define PORT2  2
#define PORT3  1
#define PORT4  3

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

	// uint8_t test_data[8] = {0x01,0x02,0x03,0x04,0x05,0x06,0x07,0x08};
	// WK2124_SendArray(PORT1, test_data, 8);
	// WK2124_SendArray(PORT2, test_data, 8);
	// WK2124_SendArray(PORT3, test_data, 8);
	// WK2124_SendArray(PORT4, test_data, 8);


	DNA_Test(4);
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

		//MachineProcessTask(&MyFlowMachine);

		get_adc_chip(&temp_adc);
		
		if(rx_complete)
		{
			rx_complete = 0;
			if (WkUartProcess()){
			printf("WKUartProcess error\r\n");}
			else{
			printf("WKUartProcess success\r\n");}
		}
		

//		uint8_t dummy[8] = {0};
//		dummy[0] = 5;
//		dummy[1] = 0;
//		CAN_Send_Msg(&hcan1, CAN1_ID_CT, CAN1_ID_M1, 0x04, 2, dummy);
//		HAL_Delay(10000);
//		dummy[0] = 6;
//		CAN_Send_Msg(&hcan1, CAN1_ID_CT, CAN1_ID_M1, 0x04, 2, dummy);
//		HAL_Delay(10000);
//		dummy[0] = 7;
//		CAN_Send_Msg(&hcan1, CAN1_ID_CT, CAN1_ID_M1, 0x04, 2, dummy);
//		HAL_Delay(10000);
//		dummy[0] = 0;
//		CAN_Send_Msg(&hcan1, CAN1_ID_CT, CAN1_ID_M1, 0x04, 2, dummy);
//		HAL_Delay(10000);
//		dummy[0] = 1;
//		CAN_Send_Msg(&hcan1, CAN1_ID_CT, CAN1_ID_M1, 0x04, 2, dummy);
//		CAN_Send_Msg(&hcan1, CAN1_ID_CT, CAN1_ID_M2, 0x04, 2, dummy);
//		HAL_Delay(10000);
//		dummy[0] = 2;
//		CAN_Send_Msg(&hcan1, CAN1_ID_CT, CAN1_ID_M1, 0x04, 2, dummy);
//		CAN_Send_Msg(&hcan1, CAN1_ID_CT, CAN1_ID_M2, 0x04, 2, dummy);
//		HAL_Delay(10000);
//		dummy[0] = 3;
//		CAN_Send_Msg(&hcan1, CAN1_ID_CT, CAN1_ID_M1, 0x04, 2, dummy);
//		CAN_Send_Msg(&hcan1, CAN1_ID_CT, CAN1_ID_M2, 0x04, 2, dummy);
//		HAL_Delay(10000);
//		dummy[0] = 4;
//		CAN_Send_Msg(&hcan1, CAN1_ID_CT, CAN1_ID_M1, 0x04, 2, dummy);
//		CAN_Send_Msg(&hcan1, CAN1_ID_CT, CAN1_ID_M2, 0x04, 2, dummy);
//		HAL_Delay(10000);

	}
}

