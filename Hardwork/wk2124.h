#ifndef __WK2124_H
#define __WK2124_H
#include "stm32f4xx.h"
#include "DELAY/delay.h"
#include "USART1/usart1.h"
/*
	WK2124驱动程序  模拟SPI驱动
*/

/************管脚配置**************/
//RST 配置
#define WK2124_RST_RCC		RCC_APB2Periph_GPIOE
#define WK2124_RST_PORT		GPIOE			  	    													  
#define WK2124_RST_PIN		GPIO_Pin_0

//CS 配置
#define WK2124_CS_RCC		RCC_APB2Periph_GPIOA
#define WK2124_CS_PORT		GPIOA		  	    													  
#define WK2124_CS_PIN		GPIO_Pin_5

//SCK 配置
#define WK2124_SCK_RCC		RCC_APB2Periph_GPIOF
#define WK2124_SCK_PORT		GPIOF				  	    													  
#define WK2124_SCK_PIN		GPIO_Pin_1

//MOSI 配置
#define WK2124_MOSI_RCC		RCC_APB2Periph_GPIOF
#define WK2124_MOSI_PORT	GPIOF				  	    													  
#define WK2124_MOSI_PIN		GPIO_Pin_2

//MISO 配置
#define WK2124_MISO_RCC		RCC_APB2Periph_GPIOF
#define WK2124_MISO_PORT	GPIOF				  	    													  
#define WK2124_MISO_PIN		GPIO_Pin_3


#define WK2124_RST_1  			GPIO_SetBits(WK2124_RST_PORT,WK2124_RST_PIN)
#define WK2124_RST_0  			GPIO_ResetBits(WK2124_RST_PORT,WK2124_RST_PIN)

#define WK2124_CS_1  			GPIO_SetBits(WK2124_CS_PORT,WK2124_CS_PIN)
#define WK2124_CS_0  			GPIO_ResetBits(WK2124_CS_PORT,WK2124_CS_PIN)

#define WK2124_SCK_1  			GPIO_SetBits(WK2124_SCK_PORT,WK2124_SCK_PIN)
#define WK2124_SCK_0  			GPIO_ResetBits(WK2124_SCK_PORT,WK2124_SCK_PIN)

#define WK2124_MOSI_1  			GPIO_SetBits(WK2124_MOSI_PORT,WK2124_MOSI_PIN)
#define WK2124_MOSI_0  			GPIO_ResetBits(WK2124_MOSI_PORT,WK2124_MOSI_PIN)

#define WK2124_MISO_READ 		GPIO_ReadInputDataBit(WK2124_MISO_PORT, WK2124_MISO_PIN)

#define WK2124_BuffMaxLen		256



//初始化部分
void WK2124_Init(void);
void WK2124_Usart1_Init(uint32_t bound);	
void WK2124_Usart2_Init(uint32_t bound);
void WK2124_Usart3_Init(uint32_t bound);
void WK2124_Usart4_Init(uint32_t bound);

//基础函数
void WK2124_Usart1_SendArray(uint8_t *array, uint16_t num);
void WK2124_Usart1_SendString(char *str);
uint16_t WK2124_Usart1_Get_Data(uint8_t *dat);


void WK2124_Usart2_SendArray(uint8_t *array, uint16_t num);
void WK2124_Usart2_SendString(char *str);
uint16_t WK2124_Usart2_Get_Data(uint8_t *dat);


void WK2124_Usart3_SendArray(uint8_t *array, uint16_t num);
void WK2124_Usart3_SendString(char *str);
uint16_t WK2124_Usart3_Get_Data(uint8_t *dat);


void WK2124_Usart4_SendArray(uint8_t *array, uint16_t num);
void WK2124_Usart4_SendString(char *str);
uint16_t WK2124_Usart4_Get_Data(uint8_t *dat);




//其他
void Wk2124WriteReg(uint8_t port,uint8_t reg,uint8_t dat);
uint8_t Wk2124ReadReg(uint8_t port,uint8_t reg);
void Wk2124WriteFifo(uint8_t port,uint8_t *wbuf,uint16_t len);
void Wk2124ReadFifo(uint8_t port,uint8_t *rbuf,uint16_t len);
uint8_t Wk2124Test(void);
void Wk2124Init(uint8_t port);
void Wk2124Close(uint8_t port);
void Wk2124SetBaud(uint8_t port,uint32_t baud);
uint32_t Wk2124SendBuf(uint8_t port,uint8_t *sendbuf,uint32_t len);
uint32_t Wk2124GetBuf(uint8_t port,uint8_t *getbuf);

#endif

