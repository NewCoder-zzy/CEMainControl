/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    can.h
  * @brief   This file contains all the function prototypes for
  *          the can.c file
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __CAN_H__
#define __CAN_H__

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

extern CAN_HandleTypeDef hcan1;

extern CAN_HandleTypeDef hcan2;

/* USER CODE BEGIN Private defines */
#define CAN1_ID_CT			  				0x01	//主控板 
#define CAN1_ID_M1			  				0x10	//电机控制板1
#define CAN1_ID_M2			  				0x20	//电机控制板2

#define CAN2_ID_CT			  				0x80	//主控板 
#define CAN2_ID_MC			  				0x01	//中位机

typedef struct 
{
	uint8_t local_id;		      //本机地址
	uint8_t target_id;		    //目标地址
	uint8_t command;		      //指令
	uint8_t IDE;      		    //是否为扩展ID格式
	uint8_t RTR;      		    //是否为远程帧
	uint8_t data[8];  	      //帧数据
	uint8_t dataLen;  		    //帧数据长度
}CANMsg;

//CAN接受报文数组计数下标
typedef struct 
{
	uint8_t rx_index;		    //接受下标计数器
	uint8_t execute_index;		//执行命令下标计数器
	uint8_t tail_index;  	  	//跟踪下标
}CanMsgInedx;

extern CanMsgInedx *pCan1MsgInedx;    
extern CANMsg *CAN1_RxBufferIndex[3];
extern CANMsg *pCAN_RxBuffer;

extern CanMsgInedx *pCan2MsgInedx;    
extern CANMsg *CAN2_RxBufferIndex[3];
extern CANMsg *pCAN2_RxBuffer;

/* USER CODE END Private defines */

void MX_CAN1_Init(void);
void MX_CAN2_Init(void);

/* USER CODE BEGIN Prototypes */
void CAN1_Filter_Config(void);
void CAN2_Filter_Config(void);
void CAN1SendMsg_ACK(uint8_t id, uint8_t data);
void CAN2SendMsg_ACK(uint8_t id, uint8_t data);
void CAN_Send_Msg(CAN_HandleTypeDef *hcan,uint8_t local_id,uint8_t target_id,uint8_t command,uint8_t datalen,uint8_t *buf);
/* USER CODE END Prototypes */

#ifdef __cplusplus
}
#endif

#endif /* __CAN_H__ */

