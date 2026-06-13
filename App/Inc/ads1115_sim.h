#ifndef ADS1115_SIM_H
#define ADS1115_SIM_H

#include "stm32f1xx_hal.h"

#define ADS1115_ADDR            (0x48 << 1)

#define ADS1115_REG_CONV        0x00
#define ADS1115_REG_CONFIG      0x01
#define ADS1115_REG_LO_THRESH   0x02
#define ADS1115_REG_HI_THRESH   0x03

#define ADS1115_OS_BIT          15
#define ADS1115_MUX_SHIFT       12
#define ADS1115_MUX_MASK        (0x07 << ADS1115_MUX_SHIFT)
#define ADS1115_PGA_SHIFT       9
#define ADS1115_PGA_MASK        (0x07 << ADS1115_PGA_SHIFT)
#define ADS1115_MODE_BIT        8

void ADS1115_Sim_Init(I2C_HandleTypeDef *hi2c);
void ADS1115_Sim_SetConversionRaw(uint8_t channel, int16_t raw);
void ADS1115_Sim_SetConversionMillivolts(uint8_t channel, float mv);

#endif
