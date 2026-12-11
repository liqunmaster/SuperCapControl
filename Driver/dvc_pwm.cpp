/**
 * @file dvc_pwm.cpp
 * @author LiQun (liqunyan1014@gmail.com)
 * @brief 
 * @version 0.1
 * @date 2026-12-01
 * 
 * @copyright Copyright (c) 2026
 * 
 */
#include "dvc_pwm.hpp"

constexpr uint32_t outputs_a = HRTIM_OENR_TA1OEN | HRTIM_OENR_TA2OEN;
constexpr uint32_t outputs_b = HRTIM_OENR_TB1OEN | HRTIM_OENR_TB2OEN;

struct pwm_compare_values {
        volatile uint32_t timer_a;
        volatile uint32_t timer_b;
        uint32_t active_bridges;
        bool outputs_enabled;
};

pwm_compare_values& pwm_compare() {
        static pwm_compare_values values {
                pwm_period_ticks / 2u,
                pwm_period_ticks / 2u,
                0U,
                false
        };
        return values;
}

void configure_timer(HRTIM_Timerx_TypeDef& timer) {
        timer.TIMxCR  = HRTIM_TIMCR_PREEN | HRTIM_TIMCR_TREPU | HRTIM_TIMCR_CONT;
        timer.TIMxCR2 = HRTIM_TIMCR2_UDM | HRTIM_TIMCR2_ROM_0 | HRTIM_TIMCR2_ADROM_1;
        timer.PERxR   = pwm_period_ticks;
        timer.REPxR   = 0u;
        timer.CMP1xR  = pwm_period_ticks / 2u;

        constexpr uint32_t dead_time = 272u;
        timer.SETx1R = HRTIM_SET1R_CMP1;
        timer.DTxR   = (dead_time << HRTIM_DTR_DTR_Pos) | (dead_time << HRTIM_DTR_DTF_Pos);
        timer.OUTxR  = HRTIM_OUTR_DTEN;
}

void configure_compare_dma(DMA_Channel_TypeDef& channel, HRTIM_Timerx_TypeDef& timer, const volatile uint32_t& compare) {
        channel.CPAR  = reinterpret_cast<uintptr_t>(&timer.CMP1xR);
        channel.CMAR  = reinterpret_cast<uintptr_t>(&compare);
        channel.CNDTR = 1u;
        channel.CCR   = DMA_CCR_DIR | DMA_CCR_CIRC | DMA_CCR_PSIZE_1 | DMA_CCR_MSIZE_1 | DMA_CCR_EN;
        timer.TIMxDIER = HRTIM_TIMDIER_UPDDE;
}

void PWM_Config(void) {
        RCC->AHB1ENR |= RCC_AHB1ENR_DMA1EN | RCC_AHB1ENR_DMAMUX1EN;
        RCC->APB2ENR |= RCC_APB2ENR_HRTIM1EN;
        (void)RCC->APB2ENR;

        auto& common  = HRTIM1->sCommonRegs;
        auto& timer_a = HRTIM1->sTimerxRegs[0];
        auto& timer_b = HRTIM1->sTimerxRegs[1];
        common.ODISR = HRTIM_ODISR_TA1ODIS | HRTIM_ODISR_TA2ODIS | HRTIM_ODISR_TB1ODIS | HRTIM_ODISR_TB2ODIS;
        pwm_compare().active_bridges = 0u;
        pwm_compare().outputs_enabled = false;

        common.DLLCR = HRTIM_DLLCR_CALEN | HRTIM_DLLCR_CALRTE | HRTIM_DLLCR_CAL;
        while ((common.ISR & HRTIM_ISR_DLLRDY) == 0u) {
        }

        configure_timer(timer_a);
        configure_timer(timer_b);

        common.ADC1R   =   HRTIM_ADC1R_AD1TAPER;
        common.ADC3R   =   HRTIM_ADC3R_AD3TBPER;
        common.ADCPS1 &= ~(HRTIM_ADCPS1_AD1PSC | HRTIM_ADCPS1_AD3PSC);
        common.CR2 = HRTIM_CR2_TASWU | HRTIM_CR2_TBSWU;

        DMAMUX1_Channel4->CCR = 96u; // HRTIM1 A
        DMAMUX1_Channel5->CCR = 97u; // HRTIM1 B
        DMA1->IFCR = DMA_IFCR_CGIF5 | DMA_IFCR_CGIF6;
        configure_compare_dma(*DMA1_Channel5, timer_a, pwm_compare().timer_a);
        configure_compare_dma(*DMA1_Channel6, timer_b, pwm_compare().timer_b);
}

void PWM_Start_Counters(void) {
        HRTIM1->sMasterRegs.MCR |= HRTIM_MCR_TACEN | HRTIM_MCR_TBCEN;
}

void PWM_Set_Duty(float duty_a, float duty_b) {
        constexpr uint16_t compare_margin = 384u;
        constexpr float min_duty = static_cast<float>(compare_margin) / pwm_period_ticks;
        constexpr float max_duty = 1.0f - min_duty;
        auto& values = pwm_compare();
        uint32_t active_bridges = 0u;
        if (std::isfinite(duty_a) && std::isfinite(duty_b) && (duty_a >= 0.0f) && (duty_b >= 0.0f)) {
                active_bridges = (duty_a > 0.0f ? outputs_a : 0U) | (duty_b > 0.0f ? outputs_b : 0U);
                duty_a = duty_a < min_duty ? min_duty : (duty_a > max_duty ? max_duty : duty_a);
                duty_b = duty_b < min_duty ? min_duty : (duty_b > max_duty ? max_duty : duty_b);
                values.timer_a = static_cast<uint16_t>((1.0f - duty_a) * pwm_period_ticks + 0.5f);
                values.timer_b = static_cast<uint16_t>(duty_b * pwm_period_ticks + 0.5f);
        }

        if (values.outputs_enabled && (active_bridges != values.active_bridges)) {
                auto& common = HRTIM1->sCommonRegs;
                common.ODISR = values.active_bridges & ~active_bridges;
                common.OENR  = active_bridges & ~values.active_bridges;
        }
        values.active_bridges = active_bridges;
}

void PWM_Set_Outputs(bool enable) {
        auto& values = pwm_compare();
        auto& common = HRTIM1->sCommonRegs;
        values.outputs_enabled = enable;
        if (enable) {
                common.OENR  = values.active_bridges;
        } else {
                common.ODISR = outputs_a | outputs_b;
        }
}
