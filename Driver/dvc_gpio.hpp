/**
 * @file dvc_gpio.hpp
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

enum Led {
        Green  = 12,
        Blue   = 13,
        Red    = 14,
        Purple = 15,
};

void GPIO_Write(Led indicator, bool on);

void GPIO_Blink(void);
