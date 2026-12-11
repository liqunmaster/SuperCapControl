/**
 * @file dvc_adc.cpp
 * @author LiQun (liqunyan1014@gmail.com)
 * @brief 
 * @version 0.1
 * @date 2026-12-01
 * 
 * @copyright Copyright (c) 2026
 * 
 */
#include "dvc_adc.hpp"
struct ADC_Data {
        volatile uint16_t adc1[2][2];
        volatile uint16_t adc2[2][4];
        ADC_Handler handler;
        uint8_t ready[2];
        unsigned completed_half;
};

static ADC_Data& ADC_State() {
        static ADC_Data state{};
        return state;
}

void enable_regulator(ADC_TypeDef& ADC) {
        ADC.CR &= ~ADC_CR_DEEPPWD;
        ADC.CR |= ADC_CR_ADVREGEN;
}

void arm_adc(ADC_TypeDef& ADC) {
        ADC.CR |= ADC_CR_ADCAL;
        while ((ADC.CR & ADC_CR_ADCAL) != 0u) {
        }

        for (uint32_t cycles = 0u; cycles < 16u; ++cycles) {
                __NOP();
        }

        ADC.ISR = ADC_ISR_ADRDY;
        ADC.CR |= ADC_CR_ADEN;
        while ((ADC.ISR & ADC_ISR_ADRDY) == 0u) {
        }

        ADC.CR |= ADC_CR_ADSTART;
}

void configure_dma(DMA_Channel_TypeDef& channel, ADC_TypeDef& adc, volatile uint16_t* buffer, uint32_t count) {
        channel.CPAR  = reinterpret_cast<uintptr_t>(&adc.DR);
        channel.CMAR  = reinterpret_cast<uintptr_t>(buffer);
        channel.CNDTR = count;
        channel.CCR   = DMA_CCR_MINC | DMA_CCR_CIRC | DMA_CCR_PSIZE_0 | DMA_CCR_MSIZE_0 | DMA_CCR_HTIE | DMA_CCR_TCIE | DMA_CCR_PL_1 | DMA_CCR_EN;
}

static void report_samples(uint8_t source, uint32_t half_flag, uint32_t full_flag) {
        const uint32_t flags = DMA1->ISR & (half_flag | full_flag);
        DMA1->IFCR = flags;

        auto& state = ADC_State();
        if (flags == 0u) {
                return;
        }
        if (flags == (half_flag | full_flag)) {
                state.ready[0] = 0u;
                state.ready[1] = 0u;
                return;
        }

        const unsigned half = (flags == full_flag) ? 1u : 0u;
        state.ready[half ^ 1u] &= static_cast<uint8_t>(~source);
        state.ready[half] |= source;
        if (state.ready[half] != 3u) {
                return;
        }

        state.ready[half] = 0U;
        if (state.handler == nullptr) {
                return;
        }

        const auto is_readable = [half]() {
                const uint32_t remaining1 = DMA1_Channel1->CNDTR;
                const uint32_t remaining2 = DMA1_Channel4->CNDTR;
                const bool adc1_second = (remaining1 != 0u) && (remaining1 <= 2u);
                const bool adc2_second = (remaining2 != 0u) && (remaining2 <= 4u);
                return (adc1_second == (half == 0u)) && (adc2_second == (half == 0u));
        };
        if (!is_readable()) {
                return;
        }

        state.completed_half = half;
        state.handler(state.adc1[half], state.adc2[half]);
}

ADC_Frame ADC_Get_Frame(void) {
        const auto& state = ADC_State();
        return {
                state.adc1[state.completed_half],
                state.adc2[state.completed_half]
        };
}

void ADC_Config(ADC_Handler on_samples) {
        auto& state = ADC_State();
        state.handler = on_samples;
        state.ready[0] = 0U;
        state.ready[1] = 0U;

        RCC->AHB1ENR |= RCC_AHB1ENR_DMA1EN | RCC_AHB1ENR_DMAMUX1EN;
        (void)RCC->AHB1ENR;
        MODIFY_REG(RCC->CCIPR, RCC_CCIPR_ADC12SEL, RCC_CCIPR_ADC12SEL_1);
        RCC->AHB2ENR |= RCC_AHB2ENR_ADC12EN;
        (void)RCC->AHB2ENR;

        ADC12_COMMON->CCR = ADC_CCR_CKMODE_1 | ADC_CCR_CKMODE_0;
        enable_regulator(*ADC1);
        enable_regulator(*ADC2);

        for (uint32_t cycles = 0u; cycles < 3400u; ++cycles) {
                __NOP();
        }

        constexpr uint32_t sample_time = 4U;
        ADC1->SMPR2 = (sample_time << ADC_SMPR2_SMP15_Pos) | (sample_time << ADC_SMPR2_SMP12_Pos);
        ADC2->SMPR1 = (sample_time << ADC_SMPR1_SMP3_Pos)  | (sample_time << ADC_SMPR1_SMP4_Pos);
        ADC2->SMPR2 = (sample_time << ADC_SMPR2_SMP12_Pos) | (sample_time << ADC_SMPR2_SMP13_Pos);
        ADC1->SQR1  = (1u << ADC_SQR1_L_Pos) | (15u << ADC_SQR1_SQ1_Pos) | (12u << ADC_SQR1_SQ2_Pos);
        ADC2->SQR1  = (3u << ADC_SQR1_L_Pos) | (3u  << ADC_SQR1_SQ1_Pos) | (4u << ADC_SQR1_SQ2_Pos) | (12u << ADC_SQR1_SQ3_Pos) | (13u << ADC_SQR1_SQ4_Pos);

        constexpr uint32_t trigger_dma = ADC_CFGR_EXTEN_0 | ADC_CFGR_DMACFG | ADC_CFGR_DMAEN;
        ADC1->CFGR = trigger_dma | ADC_CFGR_EXTSEL_4 | ADC_CFGR_EXTSEL_2 | ADC_CFGR_EXTSEL_0;
        ADC2->CFGR = trigger_dma | ADC_CFGR_EXTSEL_4 | ADC_CFGR_EXTSEL_2 | ADC_CFGR_EXTSEL_1;

        DMAMUX1_Channel0->CCR = 5u;  // ADC1
        DMAMUX1_Channel3->CCR = 36u; // ADC2
        DMA1->IFCR = DMA_IFCR_CGIF1 | DMA_IFCR_CGIF4;
        configure_dma(*DMA1_Channel1, *ADC1, &state.adc1[0][0], 4U);
        configure_dma(*DMA1_Channel4, *ADC2, &state.adc2[0][0], 8U);

        NVIC_EnableIRQ(DMA1_Channel1_IRQn);
        NVIC_EnableIRQ(DMA1_Channel4_IRQn);
        arm_adc(*ADC1);
        arm_adc(*ADC2);
}

extern "C" void DMA1_Channel1_IRQHandler(void) {
        report_samples(1U, DMA_ISR_HTIF1, DMA_ISR_TCIF1);
}

extern "C" void DMA1_Channel4_IRQHandler(void) {
        report_samples(2U, DMA_ISR_HTIF4, DMA_ISR_TCIF4);
}
