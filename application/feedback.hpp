/**
 * @file feedback.hpp
 * @author LiQun (liqunyan1014@gmail.com)
 * @brief 
 * @version 0.1
 * @date 2026-12-01
 * 
 * @copyright Copyright (c) 2026
 * 
 */
#pragma once

#include "dvc_adc.hpp"
#include "dvc_gpio.hpp"

class Calibration {
        public:
                float calibration(float bias, float gain, float data);
        private:
                float bias_ = 0;

                float gain_  = 0;

                float data_  = 0;

                float calibration_ = 0;
};

class Feed_Back {
        public:
                void Process_Raw_Data(void);

                float Get_Chassis_Current(void);

                float Get_Output_Voltage(void);

                float Get_Capacitor_Current(void);

                float Get_Chassis_Voltage(void);

                float Get_Output_Current(void);

                float Get_Capacitor_Voltage(void);
        private:

                float Chassis_Current_   = 0.0f;

                float Output_Voltage_    = 0.0f;

                float Capacitor_Current_ = 0.0f;

                float Chassis_Voltage_   = 0.0f;

                float Output_Current_    = 0.0f;

                float Capacitor_Voltage_ = 0.0f;
};
