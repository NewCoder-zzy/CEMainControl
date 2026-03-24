#ifndef __WK2124_H
#define __WK2124_H
#include "stm32f4xx.h"
#include "spi.h"
/*
	WK2124��������
*/
#define WK2124_BuffMaxLen		256

typedef struct {
    uint8_t port;           // ���ں� 1-4
    uint32_t baudrate;      // ������
    uint8_t databits;       // ����λ 5-8
    uint8_t stopbits;       // ֹͣλ 1-2
    uint8_t parity;         // У��λ 0:��,1:��,2:ż
    uint8_t rx_buffer[256]; // ���ջ�����
    uint16_t rx_count;      // ���ռ���
    uint8_t tx_buffer[256]; // ���ͻ�����
    uint16_t tx_count;      // ���ͼ���
} WK2124_Port_TypeDef;

extern WK2124_Port_TypeDef wk2124_port[4];
extern uint8_t rx_buffer[4][WK2124_BuffMaxLen];




void WK2124_Init(void);	
void WK2124_Port_Init(uint8_t port, uint32_t baudrate, uint8_t databits, uint8_t stopbits, uint8_t parity);

HAL_StatusTypeDef WK2124_SendArray(uint8_t port, uint8_t *pData, uint16_t len);
uint16_t WK2124_ReceiveArray(uint8_t port, uint8_t *pBuffer, uint16_t maxLen);

uint8_t WK2124_GetIRQStatus(void);
uint8_t WK2124_GetFIFOStatus(uint8_t port);
uint16_t WK2124_GetRxCount(uint8_t port);
uint16_t WK2124_GetTxCount(uint8_t port);

#endif

