/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    i2c.c
  * @brief   This file provides code for the configuration
  *          of the I2C instances.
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
#include "i2c.h"

/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

I2C_HandleTypeDef hi2c2;
I2C_HandleTypeDef hi2c3;
DMA_HandleTypeDef hdma_i2c3_rx;
DMA_HandleTypeDef hdma_i2c3_tx;

/* I2C2 init function */
void MX_I2C2_Init(void)
{

  /* USER CODE BEGIN I2C2_Init 0 */

  /* USER CODE END I2C2_Init 0 */

  /* USER CODE BEGIN I2C2_Init 1 */

  /* USER CODE END I2C2_Init 1 */
  hi2c2.Instance = I2C2;
  hi2c2.Init.ClockSpeed = 100000;
  hi2c2.Init.DutyCycle = I2C_DUTYCYCLE_2;
  hi2c2.Init.OwnAddress1 = 0;
  hi2c2.Init.AddressingMode = I2C_ADDRESSINGMODE_7BIT;
  hi2c2.Init.DualAddressMode = I2C_DUALADDRESS_DISABLE;
  hi2c2.Init.OwnAddress2 = 0;
  hi2c2.Init.GeneralCallMode = I2C_GENERALCALL_DISABLE;
  hi2c2.Init.NoStretchMode = I2C_NOSTRETCH_DISABLE;
  if (HAL_I2C_Init(&hi2c2) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN I2C2_Init 2 */

  /* USER CODE END I2C2_Init 2 */

}
/* I2C3 init function */
void MX_I2C3_Init(void)
{

  /* USER CODE BEGIN I2C3_Init 0 */

  /* USER CODE END I2C3_Init 0 */

  /* USER CODE BEGIN I2C3_Init 1 */

  /* USER CODE END I2C3_Init 1 */
  hi2c3.Instance = I2C3;
  hi2c3.Init.ClockSpeed = 100000;
  hi2c3.Init.DutyCycle = I2C_DUTYCYCLE_2;
  hi2c3.Init.OwnAddress1 = 0;
  hi2c3.Init.AddressingMode = I2C_ADDRESSINGMODE_7BIT;
  hi2c3.Init.DualAddressMode = I2C_DUALADDRESS_DISABLE;
  hi2c3.Init.OwnAddress2 = 0;
  hi2c3.Init.GeneralCallMode = I2C_GENERALCALL_DISABLE;
  hi2c3.Init.NoStretchMode = I2C_NOSTRETCH_DISABLE;
  if (HAL_I2C_Init(&hi2c3) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN I2C3_Init 2 */

  /* USER CODE END I2C3_Init 2 */

}

void HAL_I2C_MspInit(I2C_HandleTypeDef* i2cHandle)
{

  GPIO_InitTypeDef GPIO_InitStruct = {0};
  if(i2cHandle->Instance==I2C2)
  {
  /* USER CODE BEGIN I2C2_MspInit 0 */

  /* USER CODE END I2C2_MspInit 0 */

    __HAL_RCC_GPIOF_CLK_ENABLE();
    /**I2C2 GPIO Configuration
    PF0     ------> I2C2_SDA
    PF1     ------> I2C2_SCL
    */
    GPIO_InitStruct.Pin = GPIO_PIN_0|GPIO_PIN_1;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_OD;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
    GPIO_InitStruct.Alternate = GPIO_AF4_I2C2;
    HAL_GPIO_Init(GPIOF, &GPIO_InitStruct);

    /* I2C2 clock enable */
    __HAL_RCC_I2C2_CLK_ENABLE();
  /* USER CODE BEGIN I2C2_MspInit 1 */

  /* USER CODE END I2C2_MspInit 1 */
  }
  else if(i2cHandle->Instance==I2C3)
  {
  /* USER CODE BEGIN I2C3_MspInit 0 */

  /* USER CODE END I2C3_MspInit 0 */

    __HAL_RCC_GPIOC_CLK_ENABLE();
    __HAL_RCC_GPIOA_CLK_ENABLE();
    /**I2C3 GPIO Configuration
    PC9     ------> I2C3_SDA
    PA8     ------> I2C3_SCL
    */
    GPIO_InitStruct.Pin = GPIO_PIN_9;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_OD;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
    GPIO_InitStruct.Alternate = GPIO_AF4_I2C3;
    HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

    GPIO_InitStruct.Pin = GPIO_PIN_8;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_OD;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
    GPIO_InitStruct.Alternate = GPIO_AF4_I2C3;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    /* I2C3 clock enable */
    __HAL_RCC_I2C3_CLK_ENABLE();

    /* I2C3 DMA Init */
    /* I2C3_RX Init */
    hdma_i2c3_rx.Instance = DMA1_Stream2;
    hdma_i2c3_rx.Init.Channel = DMA_CHANNEL_3;
    hdma_i2c3_rx.Init.Direction = DMA_PERIPH_TO_MEMORY;
    hdma_i2c3_rx.Init.PeriphInc = DMA_PINC_DISABLE;
    hdma_i2c3_rx.Init.MemInc = DMA_MINC_ENABLE;
    hdma_i2c3_rx.Init.PeriphDataAlignment = DMA_PDATAALIGN_BYTE;
    hdma_i2c3_rx.Init.MemDataAlignment = DMA_MDATAALIGN_BYTE;
    hdma_i2c3_rx.Init.Mode = DMA_NORMAL;
    hdma_i2c3_rx.Init.Priority = DMA_PRIORITY_LOW;
    hdma_i2c3_rx.Init.FIFOMode = DMA_FIFOMODE_DISABLE;
    if (HAL_DMA_Init(&hdma_i2c3_rx) != HAL_OK)
    {
      Error_Handler();
    }

    __HAL_LINKDMA(i2cHandle,hdmarx,hdma_i2c3_rx);

    /* I2C3_TX Init */
    hdma_i2c3_tx.Instance = DMA1_Stream4;
    hdma_i2c3_tx.Init.Channel = DMA_CHANNEL_3;
    hdma_i2c3_tx.Init.Direction = DMA_MEMORY_TO_PERIPH;
    hdma_i2c3_tx.Init.PeriphInc = DMA_PINC_DISABLE;
    hdma_i2c3_tx.Init.MemInc = DMA_MINC_ENABLE;
    hdma_i2c3_tx.Init.PeriphDataAlignment = DMA_PDATAALIGN_BYTE;
    hdma_i2c3_tx.Init.MemDataAlignment = DMA_MDATAALIGN_BYTE;
    hdma_i2c3_tx.Init.Mode = DMA_NORMAL;
    hdma_i2c3_tx.Init.Priority = DMA_PRIORITY_LOW;
    hdma_i2c3_tx.Init.FIFOMode = DMA_FIFOMODE_DISABLE;
    if (HAL_DMA_Init(&hdma_i2c3_tx) != HAL_OK)
    {
      Error_Handler();
    }

    __HAL_LINKDMA(i2cHandle,hdmatx,hdma_i2c3_tx);

  /* USER CODE BEGIN I2C3_MspInit 1 */

  /* USER CODE END I2C3_MspInit 1 */
  }
}

void HAL_I2C_MspDeInit(I2C_HandleTypeDef* i2cHandle)
{

  if(i2cHandle->Instance==I2C2)
  {
  /* USER CODE BEGIN I2C2_MspDeInit 0 */

  /* USER CODE END I2C2_MspDeInit 0 */
    /* Peripheral clock disable */
    __HAL_RCC_I2C2_CLK_DISABLE();

    /**I2C2 GPIO Configuration
    PF0     ------> I2C2_SDA
    PF1     ------> I2C2_SCL
    */
    HAL_GPIO_DeInit(GPIOF, GPIO_PIN_0);

    HAL_GPIO_DeInit(GPIOF, GPIO_PIN_1);

  /* USER CODE BEGIN I2C2_MspDeInit 1 */

  /* USER CODE END I2C2_MspDeInit 1 */
  }
  else if(i2cHandle->Instance==I2C3)
  {
  /* USER CODE BEGIN I2C3_MspDeInit 0 */

  /* USER CODE END I2C3_MspDeInit 0 */
    /* Peripheral clock disable */
    __HAL_RCC_I2C3_CLK_DISABLE();

    /**I2C3 GPIO Configuration
    PC9     ------> I2C3_SDA
    PA8     ------> I2C3_SCL
    */
    HAL_GPIO_DeInit(GPIOC, GPIO_PIN_9);

    HAL_GPIO_DeInit(GPIOA, GPIO_PIN_8);

    /* I2C3 DMA DeInit */
    HAL_DMA_DeInit(i2cHandle->hdmarx);
    HAL_DMA_DeInit(i2cHandle->hdmatx);
  /* USER CODE BEGIN I2C3_MspDeInit 1 */

  /* USER CODE END I2C3_MspDeInit 1 */
  }
}

/* USER CODE BEGIN 1 */
// 从机地址宏定义
#define SLAVE1_ADDR     0x01
#define SLAVE2_ADDR     0x02
#define SLAVE3_ADDR     0x03
#define SLAVE4_ADDR     0x04
#define SLAVE5_ADDR     0x05
#define SLAVE6_ADDR     0x06
#define SLAVE7_ADDR     0x07
#define SLAVE8_ADDR     0x08

// 指令码定义
#define CMD_START       0xAA  // 开始测量
#define CMD_STOP        0xBB  // 停止测量
#define CMD_READ_STATUS 0xCC  // 读取状态
#define CMD_READ_DATA   0xDD  // 读取数据
#define CMD_RESET       0xEE  // 复位

/*主机操作序列：
1. 发送启动指令 (0xAA)  → 从机开始测试
2. 循环读取数据块：
   - 发送请求数据块指令 (0xCC) + 块序号
   - 读取256字节数据块
   - 重复直到4KB全部读完 (16个块)
3. 发送停止指令 (0xBB)  → 从机停止工作*/
// 4KB数据相关定义
#define SLAVE_ADDR_BASE 0x01
#define SLAVE_COUNT     8
#define DATA_SIZE_4KB   4096
#define MAX_BLOCK_SIZE  256
#define BLOCK_COUNT     (DATA_SIZE_4KB / MAX_BLOCK_SIZE)  // 16个块

uint8_t slave_data_buffer[SLAVE_COUNT][DATA_SIZE_4KB];  // 存储8个从机的4KB数据
uint8_t block_buffer[MAX_BLOCK_SIZE];                    // 临时块缓冲区

/**
 * 向指定从机发送指令
 * @param slave_addr: 从机地址（1-8）
 * @param cmd: 指令码
 * @retval HAL_OK:成功 其他:失败
 */
HAL_StatusTypeDef I2C_WriteCommand(uint8_t slave_addr, uint8_t cmd)
{
    // 参数检查：地址必须在1-8范围内
    if (slave_addr < 1 || slave_addr > 8) {
        return HAL_ERROR;
    }  
    // HAL库要求地址左移1位
    uint16_t dev_addr = (uint16_t)(slave_addr << 1);
    
    // 发送起始 + 从机地址(写) + 指令码 + 停止
    return HAL_I2C_Master_Transmit(&hi2c3, dev_addr, &cmd, 1, 100);
}
/**
 * 向从机发送请求数据块指令
 * @param slave_addr: 从机地址
 * @param block_num: 块序号 (0-15)
 */
HAL_StatusTypeDef I2C_RequestDataBlock(uint8_t slave_addr, uint8_t block_num)
{
    uint8_t cmd[2];
    cmd[0] = CMD_READ_DATA;
    cmd[1] = block_num;  // 请求的块序号
    return HAL_I2C_Master_Transmit(&hi2c3, slave_addr << 1, cmd, 2, 100);
}
/**
 * 从从机读取一个数据块 (256字节)
 */
HAL_StatusTypeDef I2C_ReadDataBlock(uint8_t slave_addr, uint8_t *pBuffer)
{
    return HAL_I2C_Master_Receive(&hi2c3, slave_addr << 1, pBuffer, MAX_BLOCK_SIZE, 500);
}


/**
 * 从单个从机读取完整的4KB数据
 * @param slave_addr: 从机地址 (1-8)
 * @param data_buffer: 存储4KB数据的缓冲区
 * @retval 0:成功 1:失败
 */
uint8_t I2C_Read4KBFromSlave(uint8_t slave_addr, uint8_t *data_buffer)
{
    HAL_StatusTypeDef status;
    uint32_t start_time, block_time;
    uint8_t failed_blocks[BLOCK_COUNT];
    uint8_t failed_count = 0;
    
    printf("\r\n====== 开始读取从机%d 4KB数据 ======\r\n", slave_addr);
    start_time = HAL_GetTick();
    
    // 1. 发送启动指令
    printf("步骤1: 发送启动指令...");
    status = I2C_WriteCommand(slave_addr, CMD_START);
    if (status != HAL_OK) {
        printf("失败！\r\n");
        return 1;
    }
    printf("成功\r\n");
    
    // 等待从机准备数据
    HAL_Delay(5000);
    
    // 2. 分16次读取4KB数据
    printf("步骤2: 开始读取16个数据块...\r\n");
    
    for (uint8_t block = 0; block < BLOCK_COUNT; block++) {
        block_time = HAL_GetTick();
        
        printf("  块%2d/16: ", block + 1);
        
        // 请求数据块
        status = I2C_RequestDataBlock(slave_addr, block);
        if (status != HAL_OK) {
            printf("请求失败\r\n");
            failed_blocks[failed_count++] = block;
            continue;
        }
        
        // 短暂延时，等待从机准备数据
        HAL_Delay(1);
        
        // 读取256字节数据
        status = I2C_ReadDataBlock(slave_addr, data_buffer + (block * MAX_BLOCK_SIZE));
        if (status != HAL_OK) {
            printf("读取失败\r\n");
            failed_blocks[failed_count++] = block;
            continue;
        }
        
        printf("成功 (%lu ms)\r\n", HAL_GetTick() - block_time);
        
        // 每4个块打印一个进度提示
        if ((block + 1) % 4 == 0) {
            printf("  已读取 %d/16 块\r\n", block + 1);
        }
    }
    
    // 3. 发送停止指令
    printf("步骤3: 发送停止指令...");
    status = I2C_WriteCommand(slave_addr, CMD_STOP);
    if (status != HAL_OK) {
        printf("失败！\r\n");
    } else {
        printf("成功\r\n");
    }
    
    // 4. 报告结果
    uint32_t total_time = HAL_GetTick() - start_time;
    printf("====== 从机%d读取完成 ======\r\n", slave_addr);
    printf("总耗时: %lu ms\r\n", total_time);
    
    if (failed_count > 0) {
        printf("警告: %d个块读取失败: ", failed_count);
        for (uint8_t i = 0; i < failed_count; i++) {
            printf("%d ", failed_blocks[i] + 1);
        }
        printf("\r\n");
        return 2;  // 部分失败
    }
    
    printf("成功读取全部16个块！\r\n");
    
    // 可选：打印前16字节作为验证
    printf("数据预览(前16字节): ");
    for (int i = 0; i < 16; i++) {
        printf("%02X ", data_buffer[i]);
    }
    printf("\r\n");
    
    return 0;  // 完全成功
}





void PollAllSlaves_4KBData(void)
{
    uint32_t total_start = HAL_GetTick();
    uint8_t failed_slaves[8] = {0};
    uint8_t failed_count = 0;
    
    printf("\r\n========== 开始轮询所有从机 4KB数据 ==========\r\n");
    
    for (uint8_t i = 1; i <= 8; i++) {
        printf("\r\n------ 从机%d (地址:0x%02X) ------\r\n", i, i);
        
        // 读取4KB数据
        if (I2C_Read4KBFromSlave(i, slave_data_buffer[i-1]) == 0) {
            printf("从机%d 读取成功\r\n", i);
            
            // 可选：验证前几个字节或计算校验和
            uint32_t checksum = 0;
            for (int j = 0; j < 16; j++) {  // 只计算前16字节作为快速验证
                checksum += slave_data_buffer[i-1][j];
            }
            printf("数据校验和(前16字节): %lu\r\n", checksum);
        } else {
            printf("从机%d 读取失败\r\n", i);
            failed_slaves[failed_count++] = i;
        }
        
        // 从机之间留出处理时间
        HAL_Delay(50);
    }
    
    printf("\r\n========== 轮询完成 ==========\r\n");
    printf("总耗时: %lu ms\r\n", HAL_GetTick() - total_start);
    if (failed_count > 0) {
        printf("失败从机: ");
        for (uint8_t i = 0; i < failed_count; i++) {
            printf("%d ", failed_slaves[i]);
        }
        printf("\r\n");
    } else {
        printf("所有从机读取成功！\r\n");
    }
}
/* USER CODE END 1 */
