/**
 * @file high_pass_filter.hpp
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

// 高通滤波器
class HighPassFilter{
        public:
                /**
                 * @brief 高通滤波更新
                 * 
                 * @param input 输入信号
                 * @param fc 截至频率 ms
                 * @param dt 采样周期 Hz
                 * @return float 滤波结果
                 */
                float update(float input, float fc, float dt) {
                        dt_ = dt / 1000.0f;

                        if(!initialized_) {
                                input_  = input;
                                output_ = 0.0f;
                                initialized_ = true;
                                return output_;
                        }

                        const float rc   = 1.0f / (2.0f * PI * fc);
                        const float beta = rc / (dt_ + rc);

                        output_ = beta * (output_ + input - input_);
                        input_  = input;

                        return output_;
                }
        private:
                float dt_     = 0.0f;

                float input_  = 0.0f;

                float output_ = 0.0f;

                bool  initialized_ = false;
};
