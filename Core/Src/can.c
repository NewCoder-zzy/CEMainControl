/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    can.c
  * @brief   This file provides code for the configuration
  *          of the CAN instances.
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
/* Includes ------------------------------------------------------------------*/
#include "can.h"

/* USER CODE BEGIN 0 */
CanMsgInedx *pCan1MsgInedx;    
CANMsg *CAN1_RxBufferIndex[3];
CanMsgInedx *pCan2MsgInedx;    
CANMsg *CAN2_RxBufferIndex[3];
/* USER CODE END 0 */

CAN_HandleTypeDef hcan1;
CAN_HandleTypeDef hcan2;

/* CAN1 init function */
void MX_CAN1_Init(void)
{

  /* USER CODE BEGIN CAN1_Init 0 */

  /* USER CODE END CAN1_Init 0 */

  /* USER CODE BEGIN CAN1_Init 1 */

  /* USER CODE END CAN1_Init 1 */
  hcan1.Instance = CAN1;
  hcan1.Init.Prescaler = 6;
  hcan1.Init.Mode = CAN_MODE_NORMAL;
  hcan1.Init.SyncJumpWidth = CAN_SJW_1TQ;
  hcan1.Init.TimeSeg1 = CAN_BS1_8TQ;
  hcan1.Init.TimeSeg2 = CAN_BS2_5TQ;
  hcan1.Init.TimeTriggeredMode = DISABLE;
  hcan1.Init.AutoBusOff = DISABLE;
  hcan1.Init.AutoWakeUp = DISABLE;
  hcan1.Init.AutoRetransmission = DISABLE;
  hcan1.Init.ReceiveFifoLocked = DISABLE;
  hcan1.Init.TransmitFifoPriority = DISABLE;
  if (HAL_CAN_Init(&hcan1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN CAN1_Init 2 */

  /* USER CODE END CAN1_Init 2 */

}
/* CAN2 init function */
void MX_CAN2_Init(void)
{

  /* USER CODE BEGIN CAN2_Init 0 */

  /* USER CODE END CAN2_Init 0 */

  /* USER CODE BEGIN CAN2_Init 1 */

  /* USER CODE END CAN2_Init 1 */
  hcan2.Instance = CAN2;
  hcan2.Init.Prescaler = 6;
  hcan2.Init.Mode = CAN_MODE_NORMAL;
  hcan2.Init.SyncJumpWidth = CAN_SJW_1TQ;
  hcan2.Init.TimeSeg1 = CAN_BS1_8TQ;
  hcan2.Init.TimeSeg2 = CAN_BS2_5TQ;
  hcan2.Init.TimeTriggeredMode = DISABLE;
  hcan2.Init.AutoBusOff = DISABLE;
  hcan2.Init.AutoWakeUp = DISABLE;
  hcan2.Init.AutoRetransmission = DISABLE;
  hcan2.Init.ReceiveFifoLocked = DISABLE;
  hcan2.Init.TransmitFifoPriority = DISABLE;
  if (HAL_CAN_Init(&hcan2) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN CAN2_Init 2 */

  /* USER CODE END CAN2_Init 2 */

}

static uint32_t HAL_RCC_CAN1_CLK_ENABLED=0;

void HAL_CAN_MspInit(CAN_HandleTypeDef* canHandle)
{

  GPIO_InitTypeDef GPIO_InitStruct = {0};
  if(canHandle->Instance==CAN1)
  {
  /* USER CODE BEGIN CAN1_MspInit 0 */

  /* USER CODE END CAN1_MspInit 0 */
    /* CAN1 clock enable */
    HAL_RCC_CAN1_CLK_ENABLED++;
    if(HAL_RCC_CAN1_CLK_ENABLED==1){
      __HAL_RCC_CAN1_CLK_ENABLE();
    }

    __HAL_RCC_GPIOD_CLK_ENABLE();
    /**CAN1 GPIO Configuration
    PD0     ------> CAN1_RX
    PD1     ------> CAN1_TX
    */
    GPIO_InitStruct.Pin = GPIO_PIN_0|GPIO_PIN_1;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
    GPIO_InitStruct.Alternate = GPIO_AF9_CAN1;
    HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);

  /* USER CODE BEGIN CAN1_MspInit 1 */

  /* USER CODE END CAN1_MspInit 1 */
  }
  else if(canHandle->Instance==CAN2)
  {
  /* USER CODE BEGIN CAN2_MspInit 0 */

  /* USER CODE END CAN2_MspInit 0 */
    /* CAN2 clock enable */
    __HAL_RCC_CAN2_CLK_ENABLE();
    HAL_RCC_CAN1_CLK_ENABLED++;
    if(HAL_RCC_CAN1_CLK_ENABLED==1){
      __HAL_RCC_CAN1_CLK_ENABLE();
    }

    __HAL_RCC_GPIOB_CLK_ENABLE();
    /**CAN2 GPIO Configuration
    PB12     ------> CAN2_RX
    PB13     ------> CAN2_TX
    */
    GPIO_InitStruct.Pin = GPIO_PIN_12|GPIO_PIN_13;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
    GPIO_InitStruct.Alternate = GPIO_AF9_CAN2;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /* USER CODE BEGIN CAN2_MspInit 1 */

  /* USER CODE END CAN2_MspInit 1 */
  }
}

void HAL_CAN_MspDeInit(CAN_HandleTypeDef* canHandle)
{

  if(canHandle->Instance==CAN1)
  {
  /* USER CODE BEGIN CAN1_MspDeInit 0 */

  /* USER CODE END CAN1_MspDeInit 0 */
    /* Peripheral clock disable */
    HAL_RCC_CAN1_CLK_ENABLED--;
    if(HAL_RCC_CAN1_CLK_ENABLED==0){
      __HAL_RCC_CAN1_CLK_DISABLE();
    }

    /**CAN1 GPIO Configuration
    PD0     ------> CAN1_RX
    PD1     ------> CAN1_TX
    */
    HAL_GPIO_DeInit(GPIOD, GPIO_PIN_0|GPIO_PIN_1);

  /* USER CODE BEGIN CAN1_MspDeInit 1 */

  /* USER CODE END CAN1_MspDeInit 1 */
  }
  else if(canHandle->Instance==CAN2)
  {
  /* USER CODE BEGIN CAN2_MspDeInit 0 */

  /* USER CODE END CAN2_MspDeInit 0 */
    /* Peripheral clock disable */
    __HAL_RCC_CAN2_CLK_DISABLE();
    HAL_RCC_CAN1_CLK_ENABLED--;
    if(HAL_RCC_CAN1_CLK_ENABLED==0){
      __HAL_RCC_CAN1_CLK_DISABLE();
    }

    /**CAN2 GPIO Configuration
    PB12     ------> CAN2_RX
    PB13     ------> CAN2_TX
    */
    HAL_GPIO_DeInit(GPIOB, GPIO_PIN_12|GPIO_PIN_13);

  /* USER CODE BEGIN CAN2_MspDeInit 1 */

  /* USER CODE END CAN2_MspDeInit 1 */
  }
}

/* USER CODE BEGIN 1 */
void CAN1_Filter_Config(void)
{
    CAN_FilterTypeDef  sFilterConfig;
    
    /*配置CAN过滤器*/
    sFilterConfig.FilterBank = 0;                     
    sFilterConfig.FilterMode = CAN_FILTERMODE_IDMASK;
    sFilterConfig.FilterScale = CAN_FILTERSCALE_32BIT;
    sFilterConfig.FilterIdHigh = (((uint32_t)CAN1_ID_CT<<3)&0xFFFF0000)>>16;
    sFilterConfig.FilterIdLow = (((uint32_t)CAN1_ID_CT<<3)|CAN_ID_EXT)&0xFFFF;
    sFilterConfig.FilterMaskIdHigh = 0x0000;          
    sFilterConfig.FilterMaskIdLow = 0x07F8;
    sFilterConfig.FilterFIFOAssignment = CAN_RX_FIFO0;   //用FIFO0接收
    sFilterConfig.FilterActivation = ENABLE;          
    sFilterConfig.SlaveStartFilterBank = 0;
    //过滤器配置
    if (HAL_CAN_ConfigFilter(&hcan1, &sFilterConfig) != HAL_OK)
    {
    	Error_Handler();
    }

    /*配置CAN过滤器*/
    sFilterConfig.FilterBank = 1;                     
    sFilterConfig.FilterMode = CAN_FILTERMODE_IDMASK;
    sFilterConfig.FilterScale = CAN_FILTERSCALE_32BIT;
    sFilterConfig.FilterIdHigh = (((uint32_t)CAN2_ID_CT<<3)&0xFFFF0000)>>16;
    sFilterConfig.FilterIdLow = (((uint32_t)CAN2_ID_CT<<3)|CAN_ID_EXT)&0xFFFF;
    sFilterConfig.FilterMaskIdHigh = 0x0000;          
    sFilterConfig.FilterMaskIdLow = 0x07F8;
    sFilterConfig.FilterFIFOAssignment = CAN_RX_FIFO0;   //用FIFO0接收
    sFilterConfig.FilterActivation = ENABLE;          
    sFilterConfig.SlaveStartFilterBank = 0;
    //过滤器配置
    if (HAL_CAN_ConfigFilter(&hcan1, &sFilterConfig) != HAL_OK)
    {
    	Error_Handler();
    }


    //启动CAN外围设备
    if (HAL_CAN_Start(&hcan1) != HAL_OK)
    {
    	Error_Handler();
    }
      
    //激活可以RX通知
    if (HAL_CAN_ActivateNotification(&hcan1, CAN_IT_RX_FIFO0_MSG_PENDING) != HAL_OK)
    {
    	Error_Handler();
    }
}
void CAN2_Filter_Config(void)
{
    CAN_FilterTypeDef  sFilterConfig;
    
    /*配置CAN过滤器*/
    sFilterConfig.FilterBank = 14;                     
    sFilterConfig.FilterMode = CAN_FILTERMODE_IDMASK;
    sFilterConfig.FilterScale = CAN_FILTERSCALE_32BIT;
    sFilterConfig.FilterIdHigh = (((uint32_t)CAN2_ID_CT<<3)&0xFFFF0000)>>16;
    sFilterConfig.FilterIdLow = (((uint32_t)CAN2_ID_CT<<3)|CAN_ID_EXT)&0xFFFF;
    sFilterConfig.FilterMaskIdHigh = 0x0000;          
    sFilterConfig.FilterMaskIdLow = 0x07F8;
    sFilterConfig.FilterFIFOAssignment = CAN_RX_FIFO1;   //用FIFO1接收
    sFilterConfig.FilterActivation = ENABLE;          
    sFilterConfig.SlaveStartFilterBank = 14;
    
    //过滤器配置
    if (HAL_CAN_ConfigFilter(&hcan2, &sFilterConfig) != HAL_OK)
    {
    	Error_Handler();
    }

    //启动CAN外围设备
    if (HAL_CAN_Start(&hcan2) != HAL_OK)
    {
    	Error_Handler();
    }
      
    //激活可以RX通知
    if (HAL_CAN_ActivateNotification(&hcan2, CAN_IT_RX_FIFO1_MSG_PENDING) != HAL_OK)
    {
    	Error_Handler();
    }
}


void HAL_CAN_RxFifo0MsgPendingCallback(CAN_HandleTypeDef *hcan)
{
    uint8_t  data[8];
    CAN_RxHeaderTypeDef RxMessage;
    CANMsg *pCAN_RxBuffer;
    HAL_StatusTypeDef	status;
    status = HAL_CAN_GetRxMessage(&hcan1, CAN_RX_FIFO0, &RxMessage, data);
    if (HAL_OK == status)
    {
      pCAN_RxBuffer = CAN1_RxBufferIndex[pCan1MsgInedx->rx_index];
      if(RxMessage.IDE == CAN_ID_EXT)
      {
        pCAN_RxBuffer->local_id = RxMessage.ExtId & 0xFF;				//本地地址
        pCAN_RxBuffer->target_id = (RxMessage.ExtId >> 8) & 0xFF;		//目标地址
        pCAN_RxBuffer->command = (RxMessage.ExtId >> 16) & 0xFF; 		//指令
        pCAN_RxBuffer->dataLen = RxMessage.DLC;						//获取数据包长度

        pCan1MsgInedx->tail_index = pCan1MsgInedx->rx_index;

        if((pCAN_RxBuffer->dataLen > 0)&&(pCAN_RxBuffer->dataLen <= 8))
        {
          for(int i = 0;i < pCAN_RxBuffer->dataLen;i ++)
          {
            pCAN_RxBuffer->data[i] = data[i];
          }
        }

        if(pCan1MsgInedx->rx_index >= 2)			//CAN报文缓存区接收索引计数++
          pCan1MsgInedx->rx_index = 0;
        else
          pCan1MsgInedx->rx_index ++;

        if(pCan1MsgInedx->execute_index == pCan1MsgInedx->rx_index)		//CAN报文缓存区溢出判断
        {
          printf("CAN1 OVER!\r\n");
        }
      }
    }
}

void HAL_CAN_RxFifo1MsgPendingCallback(CAN_HandleTypeDef *hcan)
{
    uint8_t  data[8];
    CAN_RxHeaderTypeDef RxMessage;
    CANMsg *pCAN_RxBuffer;
    HAL_StatusTypeDef	status;
    status = HAL_CAN_GetRxMessage(&hcan2, CAN_RX_FIFO1, &RxMessage, data);
    if (HAL_OK == status)
    {
    	pCAN_RxBuffer = CAN2_RxBufferIndex[pCan2MsgInedx->rx_index];
      if(RxMessage.IDE == CAN_ID_EXT)
      {
        pCAN_RxBuffer->local_id = RxMessage.ExtId & 0xFF;				//本地地址
        pCAN_RxBuffer->target_id = (RxMessage.ExtId >> 8) & 0xFF;		//目标地址
        pCAN_RxBuffer->command = (RxMessage.ExtId >> 16) & 0xFF; 		//指令
        pCAN_RxBuffer->dataLen = RxMessage.DLC;						//获取数据包长度

        pCan2MsgInedx->tail_index = pCan2MsgInedx->rx_index;

        if((pCAN_RxBuffer->dataLen > 0)&&(pCAN_RxBuffer->dataLen <= 8))
        {
          for(int i = 0;i < pCAN_RxBuffer->dataLen;i ++)
          {
            pCAN_RxBuffer->data[i] = data[i];
          }
        }

        if(pCan2MsgInedx->rx_index >= 2)			//CAN报文缓存区接收索引计数++
          pCan2MsgInedx->rx_index = 0;
        else
          pCan2MsgInedx->rx_index ++;

        if(pCan2MsgInedx->execute_index == pCan2MsgInedx->rx_index)		//CAN报文缓存区溢出判断
        {
          printf("CAN2 OVER!\r\n");
        }
      }
    }
}

/*******************
发送函数
*******************/
void CAN_Send_Msg(CAN_HandleTypeDef *hcan,uint8_t local_id,uint8_t target_id,uint8_t command,uint8_t datalen,uint8_t *buf)
{
    uint32_t TxMailbox;
    CAN_TxHeaderTypeDef TxMessage;
	if(datalen > 8)
	{
	   datalen = 8;
	}
	/***************ID***********/
	TxMessage.ExtId = 0;
	TxMessage.ExtId = command;
	TxMessage.ExtId <<= 8;
	TxMessage.ExtId |= local_id;
	TxMessage.ExtId <<= 8;
	TxMessage.ExtId |= target_id;		 
	/***************报文类型***********/
	TxMessage.RTR = CAN_RTR_DATA;         //数据帧
	TxMessage.IDE = CAN_ID_EXT;           //扩展模式
	TxMessage.DLC = datalen;              //设置数据长度

	if (HAL_CAN_AddTxMessage(hcan, &TxMessage,buf, &TxMailbox) != HAL_OK)
	{
        Error_Handler();
    }
	else
	{
		//printf("send cuscess,%d,%d!\r\n",uwTick,SysTick->VAL);
	}
}

void CAN1SendMsg_ACK(uint8_t id,uint8_t data)
{
	uint8_t l_send_buffer[8];

	l_send_buffer[0] = data;
	CAN_Send_Msg(&hcan1,CAN1_ID_CT,id,0x05,1,l_send_buffer);
}
void CAN2SendMsg_ACK(uint8_t id,uint8_t data)
{
	uint8_t l_send_buffer[8];

	l_send_buffer[0] = data;
	CAN_Send_Msg(&hcan1,CAN2_ID_CT,id,0x05,1,l_send_buffer);
}
/* USER CODE END 1 */
