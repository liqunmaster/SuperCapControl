/**
 * @file power.hpp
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
#include "feedback.hpp"
#include "current.hpp"
#include "voltage.hpp"

class Power {
        public:
                void Init(void);

                void Set_Target_Power(float target_power);

                void Output(Feed_Back& feedback);
        private:
                Current current_;

                Voltage voltage_;


                float compare_a_     = 0.0f;
                
                float compare_b_     = 0.0f;

                float target_power_  = 0.0f;

                float limit_current_ = 0.0f;

                float limit_voltage_ = 17.0f;

                float compare_output_ = 0.0f;   
};