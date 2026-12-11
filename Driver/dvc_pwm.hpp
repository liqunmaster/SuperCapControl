/**
 * @file dvc_pwm.hpp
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
#include <cmath>

constexpr uint16_t pwm_period_ticks = 21760u;

void PWM_Config(void);

void PWM_Start_Counters(void);

void PWM_Set_Duty(float duty_a, float duty_b);

void PWM_Set_Outputs(bool enable);
