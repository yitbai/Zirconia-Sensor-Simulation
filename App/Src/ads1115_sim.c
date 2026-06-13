#include "ads1115_sim.h"
#include <string.h>

static uint8_t regs[4][2];
static uint8_t pointer_reg;

typedef enum {
    SIM_IDLE,
    SIM_WAIT_DATA,
} SimState;

static SimState state;
static I2C_HandleTypeDef *i2c_handle;
static uint8_t rx_buf[3];
static uint8_t tx_buf[2];

static int16_t sim_values[4];

static void start_listen(void)
{
    HAL_I2C_EnableListen_IT(i2c_handle);
}

void ADS1115_Sim_Init(I2C_HandleTypeDef *hi2c)
{
    i2c_handle = hi2c;
    state = SIM_IDLE;
    pointer_reg = ADS1115_REG_CONV;

    memset(regs, 0, sizeof(regs));
    regs[ADS1115_REG_CONFIG][0] = 0x00;
    regs[ADS1115_REG_CONFIG][1] = 0x00;
    regs[ADS1115_REG_LO_THRESH][0] = 0x80;
    regs[ADS1115_REG_LO_THRESH][1] = 0x00;
    regs[ADS1115_REG_HI_THRESH][0] = 0x7F;
    regs[ADS1115_REG_HI_THRESH][1] = 0xFF;

    for (int i = 0; i < 4; i++)
        sim_values[i] = 0;

    regs[ADS1115_REG_CONV][0] = 0;
    regs[ADS1115_REG_CONV][1] = 0;

    hi2c->Init.OwnAddress1 = ADS1115_ADDR;
    hi2c->Init.ClockSpeed = 100000;
    HAL_I2C_Init(hi2c);

    start_listen();
}

void ADS1115_Sim_SetConversionRaw(uint8_t channel, int16_t raw)
{
    if (channel > 3) return;
    sim_values[channel] = raw;
}

void ADS1115_Sim_SetConversionMillivolts(uint8_t channel, float mv)
{
    static const float pga_fs_mv[] = {6144.0f, 4096.0f, 2048.0f, 1024.0f, 512.0f, 256.0f};
    uint16_t cfg = (regs[ADS1115_REG_CONFIG][0] << 8) | regs[ADS1115_REG_CONFIG][1];
    uint8_t pga_idx = (cfg & ADS1115_PGA_MASK) >> ADS1115_PGA_SHIFT;
    if (pga_idx > 5) pga_idx = 1;
    float fs_mv = pga_fs_mv[pga_idx];

    float raw_f = (mv / fs_mv) * 32767.0f;
    if (raw_f > 32767.0f) raw_f = 32767.0f;
    if (raw_f < -32768.0f) raw_f = -32768.0f;
    sim_values[channel] = (int16_t)raw_f;
}

static uint8_t get_current_channel(void)
{
    uint16_t cfg = (regs[ADS1115_REG_CONFIG][0] << 8) | regs[ADS1115_REG_CONFIG][1];
    uint8_t mux = (cfg & ADS1115_MUX_MASK) >> ADS1115_MUX_SHIFT;
    return (mux < 4) ? mux : 0;
}

static void handle_config_write(void)
{
    uint16_t cfg = (regs[ADS1115_REG_CONFIG][0] << 8) | regs[ADS1115_REG_CONFIG][1];

    if (cfg & (1 << ADS1115_OS_BIT))
    {
        uint8_t ch = get_current_channel();
        regs[ADS1115_REG_CONV][0] = (sim_values[ch] >> 8) & 0xFF;
        regs[ADS1115_REG_CONV][1] = sim_values[ch] & 0xFF;

        cfg &= ~(1 << ADS1115_OS_BIT);
        regs[ADS1115_REG_CONFIG][0] = (cfg >> 8) & 0xFF;
        regs[ADS1115_REG_CONFIG][1] = cfg & 0xFF;
    }
}

void HAL_I2C_AddrCallback(I2C_HandleTypeDef *hi2c, uint8_t TransferDirection,
                           uint16_t AddrMatchCode)
{
    if (hi2c != i2c_handle) return;

    if (TransferDirection == I2C_DIRECTION_TRANSMIT)
    {
        HAL_I2C_Slave_Receive_IT(i2c_handle, &rx_buf[0], 1);
    }
    else
    {
        uint8_t reg = pointer_reg & 0x03;
        tx_buf[0] = regs[reg][0];
        tx_buf[1] = regs[reg][1];

        HAL_I2C_Slave_Transmit_IT(i2c_handle, tx_buf, 2);
    }
}

void HAL_I2C_SlaveRxCpltCallback(I2C_HandleTypeDef *hi2c)
{
    if (hi2c != i2c_handle) return;

    if (state == SIM_IDLE)
    {
        pointer_reg = rx_buf[0];

        if (pointer_reg <= ADS1115_REG_HI_THRESH)
        {
            state = SIM_WAIT_DATA;
            HAL_I2C_Slave_Receive_IT(i2c_handle, rx_buf, 2);
        }
        else
        {
            start_listen();
        }
    }
    else if (state == SIM_WAIT_DATA)
    {
        uint8_t reg = pointer_reg & 0x03;
        regs[reg][0] = rx_buf[0];
        regs[reg][1] = rx_buf[1];

        if (reg == ADS1115_REG_CONFIG)
        {
            handle_config_write();
        }

        state = SIM_IDLE;
        start_listen();
    }
}

void HAL_I2C_SlaveTxCpltCallback(I2C_HandleTypeDef *hi2c)
{
    if (hi2c != i2c_handle) return;
    state = SIM_IDLE;
    start_listen();
}

void HAL_I2C_ListenCpltCallback(I2C_HandleTypeDef *hi2c)
{
    if (hi2c != i2c_handle) return;
    state = SIM_IDLE;
    start_listen();
}

void HAL_I2C_ErrorCallback(I2C_HandleTypeDef *hi2c)
{
    if (hi2c != i2c_handle) return;

    __HAL_I2C_CLEAR_FLAG(hi2c, I2C_FLAG_AF | I2C_FLAG_BERR | I2C_FLAG_OVR);
    state = SIM_IDLE;
    start_listen();
}
