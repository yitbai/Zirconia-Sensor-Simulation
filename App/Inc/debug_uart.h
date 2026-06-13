/**
 * @file debug_uart.h
 * @author yitBai (yit.bai@outlook.com)
 * @brief 
 * @version 0.2
 * @date 2026-06-12
 * 
 * @copyright Copyright (c) 2026 YitingBai. Licensed under the MIT License.
 * 
 */

#ifndef DEBUG_UART_H
#define DEBUG_UART_H

#include "usart.h"

/**
 * @brief 通过调试串口阻塞发送一段数据
 *
 * @param data 要发送的数据指针
 * @param len  要发送的数据长度（字节）
 */
void Debug_UartSend(const uint8_t *data, uint16_t len);

/**
 * @brief 通过调试串口阻塞发送一个以 '\0' 结尾的字符串
 *
 * @param str 要发送的字符串指针
 */
void Debug_UartSendStr(const char *str);

#endif