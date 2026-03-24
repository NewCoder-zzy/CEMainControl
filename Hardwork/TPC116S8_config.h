#ifndef _TPC116S8_CONFIG_H
#define _TPC116S8_CONFIG_H

#include "TPC116S8_config.h"
#include <stdint.h>
#include <string.h>
#include "stm32f4xx_hal.h"



void set_dac_volt(uint16_t id, uint16_t voltage_dac);

#endif /* _TPC116S8_CONFIG_H */
