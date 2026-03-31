#ifndef _TPC116S8_H
#define _TPC116S8_H

#include "TPC116S8.h"

#define MSB(u16) (((u16) & 0xFF00U) >> 8)
#define LSB(u16) ((u16) & 0xFFU)

void set_dac_volt(uint16_t id, uint16_t voltage_dac);
void TCP116S8_Init(void);

#endif /* _TPC116S8_H */
