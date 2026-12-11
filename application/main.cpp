/**
 * @file main.cpp
 * @author LiQun (liqunyan1014@gmail.com)
 * @brief 
 * @version 0.1
 * @date 2026-12-01
 * 
 * @copyright Copyright (c) 2026
 * 
 */
#include <stdio.h>
#include <cmath>
#include <cstring>
#include "boards.hpp"
#include "dvc_adc.hpp"
#include "dvc_can.hpp"
#include "dvc_gpio.hpp"
#include "dvc_pwm.hpp"
#include "dvc_uart.hpp"
#include "feedback.hpp"
#include "power.hpp"
#include "voltage.hpp"

int main(void) {
        System_Configuration();

        static uint8_t rx[sizeof(float)] = {};
        static volatile bool rx_ready = false;

        UART_Config([](UART_Event event) {
                if (event == UART_Event::Receive_Complete) {
                        rx_ready = true;
                }
        });

        PWM_Config();

        static Feed_Back adc_feedback;
        static Power power;
        ADC_Config([](const volatile uint16_t*, const volatile uint16_t*) {
                adc_feedback.Process_Raw_Data();
        });
        PWM_Start_Counters();

        setvbuf(stdout, nullptr, _IOLBF, 0);
        SysTick->LOAD = SystemCoreClock / 20u - 1u;
        SysTick->VAL  = 0u;
        SysTick->CTRL = SysTick_CTRL_CLKSOURCE_Msk | SysTick_CTRL_ENABLE_Msk;

        power.Init();
        UART_Receive_DMA(rx, sizeof(rx));

        PWM_Set_Outputs(true);

        float target_power = 0.0f;

        while (1) {
                if (rx_ready) {
                        
                        std::memcpy(&target_power, rx, sizeof(target_power));
                        rx_ready = false;
                        UART_Receive_DMA(rx, sizeof(rx));

                        if (std::isfinite(target_power)) {
                                power.Set_Target_Power(target_power);
                        }
                }

                const uint32_t primask = __get_PRIMASK();
                __disable_irq();
                Feed_Back feedback = adc_feedback;
                __set_PRIMASK(primask);

                if ((SysTick->CTRL & SysTick_CTRL_COUNTFLAG_Msk) != 0u) {
                        printf("%.2f,%.2f,%.2f,%.2f,%.2f,%.2f,%.2f\n",
                                feedback.Get_Chassis_Current(),
                                feedback.Get_Output_Voltage(),
                                feedback.Get_Capacitor_Current(),
                                feedback.Get_Chassis_Voltage(),
                                feedback.Get_Output_Current(),
                                feedback.Get_Capacitor_Voltage(),
                                target_power);
                }

                // power.Output(feedback);
                PWM_Set_Duty(0.1987f, 0.95f);
        }
}
