/**
 * @file dvc_can.hpp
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

struct Can_Frame {
        uint32_t ID;
        bool     Extended;
        uint8_t  Length;
        uint8_t  Data[8];
};

using Can_Handler = void (*)(const Can_Frame& frame);

void CAN_Config(Can_Handler on_frame);

void CAN_Send_Data(const Can_Frame& frame);
