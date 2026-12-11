/**
 * @file voltage.hpp
 * @author LiQun (liqunyan1014@gmail.com)
 * @brief 
 * @version 0.1
 * @date 2026-12-01
 * 
 * @copyright Copyright (c) 2026
 * 
 */
#pragma once

#include "algo_pid.hpp"
#include "dvc_pwm.hpp"
#include "feedback.hpp"

class Voltage{
        public:
                void Init(void);
                
                void Set_Target_Voltage(float target_voltage);

                float Output(Feed_Back& feedback);
        private:
                IncrementalPID voltage_loop_;


                float target_voltage_ = 0.0f;

                float compare_output_ = 0.0f;

                float feed_forward_   = 0.0f;
};

