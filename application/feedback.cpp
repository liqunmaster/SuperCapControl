/**
 * @file feedback.cpp
 * @author LiQun (liqunyan1014@gmail.com)
 * @brief 
 * @version 0.1
 * @date 2026-12-01
 * 
 * @copyright Copyright (c) 2026
 * 
 */
#include "feedback.hpp"

float Calibration::calibration(float bias, float gain, float data) {
        bias_ = bias;
        gain_ = gain;
        data_ = data;

        return (bias_ * data_ + gain_);
}

void Feed_Back::Process_Raw_Data(void) {
        const auto frame = ADC_Get_Frame();
        constexpr float voltage_scale = 3.0f * 11.0f / 4096.0f;
        constexpr float current_scale = 3.0f / (4096.0f * 50.0f * 0.005f);
        constexpr float current_zero  = 2048.0f;

        Chassis_Current_   = (frame.adc1[0] - current_zero) * current_scale;
        Output_Voltage_    =  frame.adc1[1] * voltage_scale;
        Capacitor_Current_ = (frame.adc2[0] - current_zero) * current_scale;
        Chassis_Voltage_   =  frame.adc2[1] * voltage_scale;
        Output_Current_    = (frame.adc2[2] - current_zero) * current_scale;
        Capacitor_Voltage_ =  frame.adc2[3] * voltage_scale;
}

float Feed_Back::Get_Chassis_Current(void) {
        return Chassis_Current_;
}

float Feed_Back::Get_Output_Voltage(void) {
        return Output_Voltage_;
}

float Feed_Back::Get_Capacitor_Current(void) {
        return Capacitor_Current_;
}

float Feed_Back::Get_Chassis_Voltage(void) {
        return Chassis_Voltage_;
}

float Feed_Back::Get_Output_Current(void) {
        return Output_Current_;
}

float Feed_Back::Get_Capacitor_Voltage(void) {
        return Capacitor_Voltage_;
}

