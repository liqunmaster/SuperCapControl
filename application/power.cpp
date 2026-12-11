/**
 * @file power.cpp
 * @author LiQun (liqunyan1014@gmail.com)
 * @brief 
 * @version 0.1
 * @date 2026-12-01
 * 
 * @copyright Copyright (c) 2026
 * 
 */
#include "power.hpp"

/**
 * @brief 功率环初始化
 * 
 */
void Power::Init(void) {
        current_.Init();
        voltage_.Init();
}

/**
 * @brief 功率环设置目标功率
 * 
 * @param target_power 目标功率
 */
void Power::Set_Target_Power(float target_power) {
        target_power_ = target_power;
}

/**
 * @brief 功率环输出
 * 
 */
void Power::Output(Feed_Back& feedback) {
        if(feedback.Get_Capacitor_Voltage() < limit_voltage_ * 0.9) {
                current_.Set_Target_Current(target_power_ / feedback.Get_Capacitor_Voltage());
                compare_output_ = current_.Output(feedback);
        } else if(feedback.Get_Capacitor_Voltage() < limit_voltage_ ) {
                current_.Set_Target_Current(target_power_ / feedback.Get_Capacitor_Voltage());
                voltage_.Set_Target_Voltage(limit_voltage_);

                compare_output_ = ((current_.Output(feedback) < voltage_.Output(feedback)) ? current_.Output(feedback) : voltage_.Output(feedback));
        } else {
                voltage_.Set_Target_Voltage(limit_voltage_);
                compare_output_ = voltage_.Output(feedback);
        }

        // voltage_.Set_Target_Voltage(target_power_);
        // compare_output_ = voltage_.Output(feedback);

        if (compare_output_ < 0.8f) {
                PWM_Set_Duty(0.95f * compare_output_, 0.95f);
        } else if (compare_output_ <= 1.25f) {
                PWM_Set_Duty(0.4f + 0.4f * compare_output_, 0.4f + 0.4f / compare_output_);
        } else {
                PWM_Set_Duty(0.95f, 0.95f / compare_output_);
        }

        (feedback.Get_Chassis_Current()   <     20.0f     ) ? GPIO_Write(Led::Purple, 1) : GPIO_Write(Led::Purple, 0);
        (feedback.Get_Capacitor_Voltage() > limit_voltage_) ? GPIO_Write(Led::Green, 1) : GPIO_Write(Led::Green, 0);
}
