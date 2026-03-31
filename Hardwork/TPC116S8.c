#include <stdint.h>
#include "TPC116S8.h"
#include "gpio.h"
#include "spi.h"

typedef struct TPC116S8_Device
{
	SPI_HandleTypeDef *pSpi116S8;
	void (*cs_control)(FunctionalState);
} TPC116S8_Device;
typedef struct TPC116S8_Device *TPC116S8_Handle;

static void TPC116S8_cs0_control(FunctionalState state)
{
	HAL_GPIO_WritePin(DAC_CS1_GPIO_Port, DAC_CS1_Pin, !state);
}
static void TPC116S8_cs1_control(FunctionalState state)
{
	HAL_GPIO_WritePin(DAC_CS2_GPIO_Port, DAC_CS2_Pin, !state);
}

static TPC116S8_Device TPC116S8_0_device = {
	.cs_control = TPC116S8_cs0_control,
	.pSpi116S8 = &hspi3,
};
static TPC116S8_Device TPC116S8_1_device = {
	.cs_control = TPC116S8_cs1_control,
	.pSpi116S8 = &hspi3,
};

const TPC116S8_Handle TPC116S8_0 = &TPC116S8_0_device;
const TPC116S8_Handle TPC116S8_1 = &TPC116S8_1_device;

static void TPC116S8_write_register(TPC116S8_Handle device_handle, uint8_t *data_buffer)
{
	device_handle->cs_control(ENABLE);
	HAL_SPI_Transmit(device_handle->pSpi116S8, (uint8_t *)data_buffer, 3, 1000);
	device_handle->cs_control(DISABLE);
}

static void TPC116S8_write(TPC116S8_Handle device_handle, int regAddr, uint16_t value)
{
	uint8_t txBuf[3];

	txBuf[0] = regAddr << 1;
	txBuf[1] = MSB(value);
	txBuf[2] = LSB(value);
	TPC116S8_write_register(device_handle, txBuf);
}

void set_dac_volt(uint16_t id, uint16_t voltage_dac)
{
	if (id < 8)
	{
		TPC116S8_write(TPC116S8_0, id, voltage_dac);
	}
	else if (id < 16)
	{
		TPC116S8_write(TPC116S8_1, id-8, voltage_dac);
	}
}

void TCP116S8_Init(void)
{
	for(int i = 0; i<16; i++)
	{
		set_dac_volt(i,0x0);
	}
	printf("TCP116S8_INIT! \r\n");
}
