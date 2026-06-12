# CubeMX 配置项目

## I2C

### I2C1

- PB6：I2C1_SCL
- PB7：I2C1_SDA
- I2C Speed Mode: Fast Mode
- I2C Clock Speed: 400KHz

### I2C2

- PB10：I2C1_SCL
- PBB11：I2C1_SDA
- I2C Speed Mode: Fast Mode
- I2C Clock Speed: 400KHz

## TIM

### TIM2

- PA0：TIM2_CH1
- Combined Channels: PWM Input on CH1
- Prescaler          : 71
- Counter Period     : 65535
- Counter Mode       : Up
- NVIC Settings: 勾选 TIM2 global interruptt，设置合适的优先级。

### TIM3

- Internal Clock
- Prescaler: 7199 (72MHz / 7200 = 10kHz)
- Counter Period: 999 (10kHz / 1000 = 10Hz，即 100ms 触发一次中断)
- auto-reload preload: Enable
- NVIC Settings: 勾选 TIM3 global interrupt，设置合适的优先级。