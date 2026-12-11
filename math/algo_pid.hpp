/**
 * @file algo_pid.hpp
 * @author LiQun (liqunyan1014@gmail.com)
 * @brief 
 * @version 0.1
 * @date 2026-12-01
 * 
 * @copyright Copyright (c) 2026
 * 
 */
#pragma once

#include "algo_define.hpp"

// PID 控制器
class PID {
        public:
                void Init(float kp, float ki, float kd, float kf, float dt, float deadzone, float output_max, float output_min);

                void SetTarget(float target);

                float Calculate(float feedback);

                void Clear();
        private:
                float kp_ = 0.0f;
                float ki_ = 0.0f;
                float kd_ = 0.0f;
                float kf_ = 0.0f;

                float dt_ = 0.0F;

                float error_    = 0.0f;
                float output_   = 0.0f;
                float target_   = 0.0f;
                float perror_   = 0.0f;
                float integral_ = 0.0f;
                float feedback_ = 0.0f;
                
                float deadzone_   = 0.0f;
                float output_max_ = 0.0f;
                float output_min_ = 0.0f;
};

// 增量式 PID 控制器
class IncrementalPID {
        public:
                void Init(float kp, float ki, float kd, float kf, float dt, float deadzone, float output_max, float output_min);

                void SetTarget(float target);

                float Calculate(float feedback);

                void Clear();
        private:
                float kp_ = 0.0f;
                float ki_ = 0.0f;
                float kd_ = 0.0f;
                float kf_ = 0.0f;

                float dt_ = 0.0F;

                float error_    = 0.0f;
                float output_   = 0.0f;
                float target_   = 0.0f;
                float perror_   = 0.0f;
                float integral_ = 0.0f;
                float feedback_ = 0.0f;
                
                float deadzone_   = 0.0f;
                float output_max_ = 0.0f;
                float output_min_ = 0.0f;
                float delta_output_  = 0.0f;
};