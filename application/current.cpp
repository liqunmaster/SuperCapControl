/**
 * @file current.cpp
 * @author LiQun (liqunyan1014@gmail.com)
 * @brief 
 * @version 0.1
 * @date 2026-12-01
 * 
 * @copyright Copyright (c) 2026
 * 
 */
 #include "current.hpp"

 /**
  * @brief 电流环初始化
  * 
  */
 void Current::Init(void) {
        current_loop_.Init(0.25f, 0.0f, 0.0f, 0.0f, 0.064f, 0.0f, 95u, 0u);
}

/**
 * @brief 电流环设置目标电流
 * 
 * @param target_current 目标电流
 */
 void Current::Set_Target_Current(float target_current) {
        target_current_ = target_current;
        current_loop_.SetTarget(target_current_);
 }

 /**
  * @brief 电流环输出
  * 
  * @return float 目标占空比
  */
float Current::Output(Feed_Back& feedback) {
        feed_forward_   = feedback.Get_Capacitor_Voltage() / feedback.Get_Chassis_Voltage();
        compare_output_ = current_loop_.Calculate(feedback.Get_Capacitor_Current()) +feed_forward_;

        return compare_output_;
}