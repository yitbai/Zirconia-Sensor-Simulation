# Zirconia-Sensor-Simulation
为 [Zirconia-Oxygen-Analyzer](https://github.com/yitbai/Zirconia-Oxygen-Analyzer.git) 项目模拟一个真实的氧化锆传感器。

## 项目说明

[Zirconia-Oxygen-Analyzer](https://github.com/yitbai/Zirconia-Oxygen-Analyzer.git) 项目为传感器下位机项目，因为缺少真实氧化锆氧传感探头，故使用 STM32 模拟一个氧化锆传感器，输出模拟数据供下位机调试使用。

## 项目功能

- [ ] 模拟 ADS1115 输出氧化锆探头放大后的电流信号。
- [ ] 模拟氧化锆探头加热器，接收 PWM 信号，模拟升温曲线。
- [ ] 使用 I2C 模拟输出氧化锆热电偶探头温度。

## 硬件

使用 STM32F103R8T6 最小系统板，两路 I2C 通道分别模拟 ADS1115 和氧化锆热电偶输出。

使用 PWM Input 捕获 PWM 输入信号。

## License

MIT License