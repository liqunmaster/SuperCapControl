/**
 * @file dvc_uart.hpp
 * @author LiQun (liqunyan1014@gmail.com)
 * @author LiQun (liqunyan1014@gmail.com)
 * @brief 
 * @version 0.1
 * @date 2026-12-01
 * 
 * @copyright Copyright (c) 2026
 * 
 */
#pragma once

#include "stm32g4xx.hpp"

enum UART_Event {
        Receive_Complete  = 0,
        Transmit_Complete = 1
};

using UART_Handler = void (*)(UART_Event event);

void UART_Config(UART_Handler on_event);

void UART_Receive_DMA(uint8_t* data, uint16_t length);

void UART_Send_DMA(const uint8_t* data, uint16_t length);

extern "C" int _write(int file, const void* buffer, int length);
