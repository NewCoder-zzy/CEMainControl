/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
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
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32f4xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */

/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define LASER_EN3_Pin GPIO_PIN_2
#define LASER_EN3_GPIO_Port GPIOE
#define LASER_EN2_Pin GPIO_PIN_3
#define LASER_EN2_GPIO_Port GPIOE
#define LASER_EN1_Pin GPIO_PIN_4
#define LASER_EN1_GPIO_Port GPIOE
#define RS485_DIR1_Pin GPIO_PIN_5
#define RS485_DIR1_GPIO_Port GPIOE
#define RS485_DIR2_Pin GPIO_PIN_6
#define RS485_DIR2_GPIO_Port GPIOE
#define RS485_DIR3_Pin GPIO_PIN_13
#define RS485_DIR3_GPIO_Port GPIOC
#define RS485_DIR4_Pin GPIO_PIN_14
#define RS485_DIR4_GPIO_Port GPIOC
#define LED_ERR_Pin GPIO_PIN_7
#define LED_ERR_GPIO_Port GPIOF
#define LED_RUN_Pin GPIO_PIN_8
#define LED_RUN_GPIO_Port GPIOF
#define WK2124_RST_Pin GPIO_PIN_9
#define WK2124_RST_GPIO_Port GPIOA
#define DAC_CS1_Pin GPIO_PIN_11
#define DAC_CS1_GPIO_Port GPIOA
#define DAC_CS2_Pin GPIO_PIN_12
#define DAC_CS2_GPIO_Port GPIOA
#define LASER_ALL_EN_Pin GPIO_PIN_15
#define LASER_ALL_EN_GPIO_Port GPIOA
#define TPC116S8_CLK_Pin GPIO_PIN_10
#define TPC116S8_CLK_GPIO_Port GPIOC
#define TPC116S8_MOSI_Pin GPIO_PIN_12
#define TPC116S8_MOSI_GPIO_Port GPIOC
#define LASER_ALL_RDY_Pin GPIO_PIN_2
#define LASER_ALL_RDY_GPIO_Port GPIOD
#define LASER_EN16_Pin GPIO_PIN_3
#define LASER_EN16_GPIO_Port GPIOD
#define LASER_EN15_Pin GPIO_PIN_4
#define LASER_EN15_GPIO_Port GPIOD
#define LASER_EN14_Pin GPIO_PIN_5
#define LASER_EN14_GPIO_Port GPIOD
#define LASER_EN13_Pin GPIO_PIN_6
#define LASER_EN13_GPIO_Port GPIOD
#define LASER_EN12_Pin GPIO_PIN_7
#define LASER_EN12_GPIO_Port GPIOD
#define LASER_EN11_Pin GPIO_PIN_9
#define LASER_EN11_GPIO_Port GPIOG
#define LASER_EN10_Pin GPIO_PIN_10
#define LASER_EN10_GPIO_Port GPIOG
#define LASER_EN9_Pin GPIO_PIN_12
#define LASER_EN9_GPIO_Port GPIOG
#define LASER_EN8_Pin GPIO_PIN_15
#define LASER_EN8_GPIO_Port GPIOG
#define WK2124_CLK_Pin GPIO_PIN_3
#define WK2124_CLK_GPIO_Port GPIOB
#define WK2124_MISO_Pin GPIO_PIN_4
#define WK2124_MISO_GPIO_Port GPIOB
#define WK2124_MOSI_Pin GPIO_PIN_5
#define WK2124_MOSI_GPIO_Port GPIOB
#define LASER_EN7_Pin GPIO_PIN_6
#define LASER_EN7_GPIO_Port GPIOB
#define LASER_EN6_Pin GPIO_PIN_7
#define LASER_EN6_GPIO_Port GPIOB
#define LASER_EN5_Pin GPIO_PIN_8
#define LASER_EN5_GPIO_Port GPIOB
#define LASER_EN4_Pin GPIO_PIN_9
#define LASER_EN4_GPIO_Port GPIOB
#define WK2124_IRQ_Pin GPIO_PIN_0
#define WK2124_IRQ_GPIO_Port GPIOE
#define WK2124_IRQ_EXTI_IRQn EXTI0_IRQn
#define WK2124_CS_Pin GPIO_PIN_1
#define WK2124_CS_GPIO_Port GPIOE

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
