# JMD 0.96D-1 资料

分辨率：128 x 64

驱动芯片：SSD1306

I2C 地址：`0x3C`

I2C 模式：Fast Mode

I2C 通道：I2C2

## 库移植

### 方案A

[STM32 SSD1306 OLED I2C](https://controllerstech.com/oled-display-using-i2c-stm32/)

移植文件：
- `ssd1306.c`
- `ssd1306.h`
- `fonts.c`
- `fonts.h`

1. `ssd1306.c` 修改 I2C 句柄
2. `ssd1306.h` 修改分辨率

|函数|功能|
|---|---|
|`SSD1306_Init`|初始化序列|
|`SSD1306_GotoXY(10,10)`|设置像素光标|
|`SSD1306_Puts()`|写入内部帧缓存区|
|`SSD1306_UpdateScreen()`|帧缓冲区推送到显示器|
|`sprintf()`|将%d和%f转为对应Ascii|
|`SSD1306_DrawBitmap()`|C字节数组图像|
|`SSD1306_ScrollRight()``SSD1306_ScrollLeft()`|屏幕滚动|
|`SSD1306_Stopscroll()`|停止滚动|

### 方案B

[STM32 LEDDrive](https://github.com/BaudDance/LEDDrive.git)

移植文件：
- `oled.c`
- `oled.h`
- `font.c`
- `font.h`

|函数|说明|
|---|---|
|`OLED_Init()`|初始化|
|`OLED_NewFrame()`|绘制新一帧|
|`OLED_DrawXXX()`|绘制到显存|
|`OLED_ShowFrame()`|显存输出到屏幕|

在 gcc-arm-none-eabi.cmake 添加以下内容：
```
set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -u _printf_float")
```

使用方式：在其他任务中调用以下代码发送数据即可触发显示刷新：
```c
float temp = 25.6f;
osMessageQueuePut(tempQueueHandle, &temp, 0, 0);
float curr = 1.23f;
osMessageQueuePut(currQueueHandle, &curr, 0, 0);
```