/**
 * @file boards.cpp
 * @author LiQun (liqunyan1014@gmail.com)
 * @brief 
 * @version 0.1
 * @date 2026-12-01
 * 
 * @copyright Copyright (c) 2026
 * 
 */
#include "boards.hpp"

/**
 * @brief ADC 引脚初始化
 * 
 */
void ADC_Configuration(void) {
        constexpr uint32_t INA = GPIO_MODER_MODE5 | GPIO_MODER_MODE6 | GPIO_MODER_MODE7;
        constexpr uint32_t INB = GPIO_MODER_MODE0 | GPIO_MODER_MODE1 | GPIO_MODER_MODE2;

        RCC->AHB2ENR |= RCC_AHB2ENR_GPIOAEN | RCC_AHB2ENR_GPIOBEN;
        (void)RCC->AHB2ENR;

        GPIOA->PUPDR &= ~INA;
        GPIOB->PUPDR &= ~INB;
        GPIOA->MODER |=  INA;
        GPIOB->MODER |=  INB;
}

/**
 * @brief CAN 引脚初始化
 * 
 */
void CAN_Configuration(void) {
        RCC->AHB2ENR |= RCC_AHB2ENR_GPIOBEN;
        (void)RCC->AHB2ENR;

        MODIFY_REG(GPIOB->AFR[0], (0xFFu << 12u), (0xBBu << 12u));
        MODIFY_REG(GPIOB->MODER, (GPIO_MODER_MODE3 | GPIO_MODER_MODE4), (GPIO_MODER_MODE3_1 | GPIO_MODER_MODE4_1));
}

/**
 * @brief GPIO 引脚初始化
 * 
 */
void GPIO_Configuration(void) {
        constexpr uint32_t GPIO_Pins = 0xF000u;
        constexpr uint32_t GPIO_Mode   = GPIO_MODER_MODE12   | GPIO_MODER_MODE13   | GPIO_MODER_MODE14   | GPIO_MODER_MODE15;
        constexpr uint32_t GPIO_Output = GPIO_MODER_MODE12_0 | GPIO_MODER_MODE13_0 | GPIO_MODER_MODE14_0 | GPIO_MODER_MODE15_0;

        RCC->AHB2ENR |= RCC_AHB2ENR_GPIOBEN;
        (void)RCC->AHB2ENR;

        GPIOB->OTYPER &= ~GPIO_Pins;
        MODIFY_REG(GPIOB->MODER, GPIO_Mode, GPIO_Output);
}

/**
 * @brief RCC 初始化
 * 
 */
void RCC_Configuration(void) {
        RCC->CR &= ~RCC_CR_HSEBYP;
        RCC->CR |=  RCC_CR_HSEON;
        while ((RCC->CR & RCC_CR_HSERDY) == 0u) {
        }

        RCC->APB1ENR1 |= RCC_APB1ENR1_PWREN;
        (void)RCC->APB1ENR1;
        MODIFY_REG(PWR->CR1, PWR_CR1_VOS, PWR_CR1_VOS_0);
        while ((PWR->SR2 & PWR_SR2_VOSF) != 0u) {
        }

        MODIFY_REG(RCC->CFGR, RCC_CFGR_HPRE, RCC_CFGR_HPRE_DIV2);
        PWR->CR5 &= ~PWR_CR5_R1MODE;

        MODIFY_REG(FLASH->ACR, FLASH_ACR_LATENCY, FLASH_ACR_LATENCY_4WS);
        while ((FLASH->ACR & FLASH_ACR_LATENCY) != FLASH_ACR_LATENCY_4WS) {
        }

        RCC->PLLCFGR = RCC_PLLCFGR_PLLSRC_HSE | (5u << RCC_PLLCFGR_PLLM_Pos) | (85u << RCC_PLLCFGR_PLLN_Pos) | RCC_PLLCFGR_PLLREN;

        RCC->CR |= RCC_CR_PLLON;
        while ((RCC->CR & RCC_CR_PLLRDY) == 0u) {
        }

        MODIFY_REG(RCC->CFGR, RCC_CFGR_PPRE1, RCC_CFGR_PPRE1_DIV1);
        MODIFY_REG(RCC->CFGR, RCC_CFGR_PPRE2, RCC_CFGR_PPRE2_DIV2);
        MODIFY_REG(RCC->CFGR, RCC_CFGR_SW, RCC_CFGR_SW_PLL);
        while ((RCC->CFGR & RCC_CFGR_SWS) != RCC_CFGR_SWS_PLL) {
        }

        for (uint32_t cycle = 0u; cycle < 128u; ++cycle) {
                __NOP();
        }

        MODIFY_REG(RCC->CFGR, RCC_CFGR_HPRE, RCC_CFGR_HPRE_DIV1);
        SystemCoreClock = 170000000u;
}

/**
 * @brief HRTIM 引脚初始化
 * 
 */
void HRTIM_Configuration(void) {
        constexpr uint32_t Mode      = GPIO_MODER_MODE8   | GPIO_MODER_MODE9   | GPIO_MODER_MODE10   | GPIO_MODER_MODE11;
        constexpr uint32_t Alternate = GPIO_MODER_MODE8_1 | GPIO_MODER_MODE9_1 | GPIO_MODER_MODE10_1 | GPIO_MODER_MODE11_1;

        RCC->AHB2ENR |= RCC_AHB2ENR_GPIOAEN;
        (void)RCC->AHB2ENR;

        MODIFY_REG(GPIOA->AFR[1], 0xFFFFu, 0xDDDDu);
        MODIFY_REG(GPIOA->MODER, Mode, Alternate);
}

/**
 * @brief UART 引脚初始化
 * 
 */
void UART_Configuration(void) {
        RCC->AHB2ENR |= RCC_AHB2ENR_GPIOBEN;
        (void)RCC->AHB2ENR;

        MODIFY_REG(GPIOB->AFR[1], (0xFFu << 8u), (0x77u << 8u));
        MODIFY_REG(GPIOB->MODER, (GPIO_MODER_MODE10 | GPIO_MODER_MODE11), (GPIO_MODER_MODE10_1 | GPIO_MODER_MODE11_1));
}

/**
 * @brief 引脚初始化
 * 
 */
void System_Configuration(void) {
        RCC_Configuration();
        HRTIM_Configuration();
        ADC_Configuration();
        CAN_Configuration();
        UART_Configuration();
        GPIO_Configuration();
}