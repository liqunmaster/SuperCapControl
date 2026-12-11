/**
 * @file voltage.cpp
 * @author LiQun (liqunyan1014@gmail.com)
 * @brief 
 * @version 0.1
 * @date 2026-12-01
 * 
 * @copyright Copyright (c) 2026
 * 
 */
#include "voltage.hpp"

/**
 * @brief 电压环初始化
 * 
 */
void Voltage::Init(void){
        voltage_loop_.Init(0.25f, 0.0f, 0.0f, 0.0f, 0.064f, 0.0f, 95u, 0u);
}

/**
 * @brief 电压环设置目标电压
 * 
 * @param target_voltage 目标电压
 */
void Voltage::Set_Target_Voltage(float target_voltage) {
        target_voltage_ = target_voltage;
        voltage_loop_.SetTarget(target_voltage_);
}

/**
 * @brief 电压环输出
 * 
 * @return float 目标占空比
 */
float Voltage::Output(Feed_Back& feedback) {
        feed_forward_   = target_voltage_ / feedback.Get_Chassis_Voltage();
        compare_output_ = voltage_loop_.Calculate(feedback.Get_Capacitor_Voltage()) + feed_forward_;
        // compare_output_ = + feed_forward_;

        return compare_output_;
}