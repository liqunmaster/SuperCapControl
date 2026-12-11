/**
 * @file dvc_adc.hpp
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

struct ADC_Frame {
        const volatile uint16_t (&adc1)[2];
        const volatile uint16_t (&adc2)[4];
};

ADC_Frame ADC_Get_Frame(void);

using ADC_Handler = void (*)(const volatile uint16_t* adc1, const volatile uint16_t* adc2);

void ADC_Config(ADC_Handler on_samples);
