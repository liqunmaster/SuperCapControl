/**
 * @file algo_pid.cpp
 * @author LiQun (liqunyan1014@gmail.com)
 * @brief 
 * @version 0.1
 * @date 2026-12-01
 * 
 * @copyright Copyright (c) 2026
 * 
 */
#include "algo_pid.hpp"

/**
 * @brief PID 控制器初始化
 * 
 * @param kp 比例系数
 * @param ki 积分系数
 * @param kd 微分系数
 * @param kf 前馈系数
 * @param dt 控制器周期 ms
 * @param deadzone 死区范围
 * @param output_max 输出最大值
 * @param output_min 输出最小值
 */
void PID::Init(float kp, float ki, float kd, float kf, float dt, float deadzone, float output_max, float output_min) {
        kp_ = kp;
        ki_ = ki;
        kd_ = kd;
        kf_ = kf;

        dt_ = dt / 1000.0f;

        deadzone_   = deadzone;
        output_max_ = output_max;
        output_min_ = output_min;
}

/**
 * @brief PID 设置目标值
 * 
 * @param target 目标值
 */
void PID::SetTarget(float target) {
        target_ = target;
}

/**
 * @brief PID 计算输出
 * 
 * @param feedback 反馈值
 */
float PID::Calculate(float feedback) {
        feedback_ = feedback;
        error_    = target_ - feedback_;

        if(fabs(error_) < deadzone_){
                output_ = 0.0f;
        } else {
                output_    = kp_ * error_ + ki_ * integral_ + kd_ * (error_ - perror_) / dt_ + kf_ * target_;
                output_    = constrain(output_, output_min_, output_max_);
                integral_ += error_ * dt_;
        }
        perror_ = error_;

        return output_;
}

/**
 * @brief PID 清除积分和误差
 * 
 */
void PID::Clear() {
        error_    = 0.0f;
        output_   = 0.0f;
        perror_   = 0.0f;
        integral_ = 0.0f;
}

/**
 * @brief 增量式 PID 控制器初始化
 * 
 * @param kp 比例系数
 * @param ki 积分系数
 * @param kd 微分系数
 * @param kf 前馈系数
 * @param dt 控制器周期 ms
 * @param deadzone 死区范围
 * @param output_max 输出最大值
 * @param output_min 输出最小值
 */
void IncrementalPID::Init(float kp, float ki, float kd, float kf, float dt, float deadzone, float output_max, float output_min) {
        kp_ = kp;
        ki_ = ki;
        kd_ = kd;
        kf_ = kf;

        dt_ = dt / 1000.0f;

        deadzone_   = deadzone;
        output_max_ = output_max;
        output_min_ = output_min;
}

/**
 * @brief 增量式 PID 设置目标值
 * 
 * @param target 目标值
 */
void IncrementalPID::SetTarget(float target) {
        target_ = target;
}

/**
 * @brief 增量式 PID 计算输出
 * 
 * @param feedback 反馈值
 */
float IncrementalPID::Calculate(float feedback) {
        feedback_ = feedback;
        error_    = target_ - feedback_;

        if(fabs(error_) < deadzone_){
                delta_output_ = 0.0f;
        } else {
                delta_output_ = kp_ * error_ + ki_ * integral_ + kd_ * (error_ - perror_) / dt_ + kf_ * target_;          
                integral_ += error_ * dt_;
        }

        output_ = constrain(output_ + delta_output_, output_min_, output_max_);
        perror_ = error_;

        return output_;
}

/**
 * @brief 增量式 PID 清除积分和误差
 * 
 */
void IncrementalPID::Clear() {
        error_    = 0.0f;
        output_   = 0.0f;
        perror_   = 0.0f;
        integral_ = 0.0f;
}