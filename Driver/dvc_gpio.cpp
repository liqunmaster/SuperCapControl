/**
 * @file dvc_gpio.cpp
 * @author LiQun (liqunyan1014@gmail.com)
 * @brief 
 * @version 0.1
 * @date 2026-12-01
 * 
 * @copyright Copyright (c) 2026
 * 
 */
#include "dvc_gpio.hpp"
#include <cstdint>

void GPIO_Write(Led indicator, bool on) {
        const uint32_t pin = 1U << static_cast<uint8_t>(indicator);
        GPIOB->BSRR = on ? pin : (pin << 16U);
}

void GPIO_Blink(void) {
        bool Led_Sates = 1;
        uint16_t cycle = 10000000;

        if((DWT -> CYCCNT) % cycle == 0 ) {
                Led_Sates = ! Led_Sates;
        }

        GPIO_Write(Led::Red, ! Led_Sates);
        GPIO_Write(Led::Blue,  Led_Sates);
}