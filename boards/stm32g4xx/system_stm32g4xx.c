#include "stm32g4xx.hpp"

#if !defined  (HSE_VALUE)
        #define HSE_VALUE     24000000U /*!< Value of the External oscillator in Hz */
#endif /* HSE_VALUE */

#if !defined  (HSI_VALUE)
        #define HSI_VALUE    16000000U /*!< Value of the Internal oscillator in Hz*/
#endif /* HSI_VALUE */

#if defined(USER_VECT_TAB_ADDRESS)

#if defined(VECT_TAB_SRAM)
#define VECT_TAB_BASE_ADDRESS   SRAM_BASE       /*!< Vector Table base address field.
                                                     This value must be a multiple of 0x200. */
#else
#define VECT_TAB_BASE_ADDRESS   FLASH_BASE      /*!< Vector Table base address field.
                                                     This value must be a multiple of 0x200. */
#endif /* VECT_TAB_SRAM */

#if !defined(VECT_TAB_OFFSET)
#define VECT_TAB_OFFSET         0x00000000U     /*!< Vector Table offset field.
                                                     This value must be a multiple of 0x200. */
#endif /* VECT_TAB_OFFSET */

#endif /* USER_VECT_TAB_ADDRESS */

        uint32_t SystemCoreClock = HSI_VALUE;

        const uint8_t AHBPrescTable[16] = {0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 1u, 2u, 3u, 4u, 6u, 7u, 8u, 9u};
        const uint8_t APBPrescTable[8] =  {0u, 0u, 0u, 0u, 1u, 2u, 3u, 4u};


void SystemInit(void)
{
        #if (__FPU_PRESENT == 1) && (__FPU_USED == 1)
                SCB->CPACR |= ((3UL << (10*2))|(3UL << (11*2)));  /* set CP10 and CP11 Full Access */
        #endif

        #if defined(USER_VECT_TAB_ADDRESS)
                SCB->VTOR = VECT_TAB_BASE_ADDRESS | VECT_TAB_OFFSET; /* Vector Table Relocation in Internal SRAM */
        #endif /* USER_VECT_TAB_ADDRESS */
}

void SystemCoreClockUpdate(void)
{
        uint32_t tmp, pllvco, pllr, pllsource, pllm;

        switch (RCC->CFGR & RCC_CFGR_SWS) {
                case 0x04:
                        SystemCoreClock = HSI_VALUE;
                        break;

                case 0x08:
                        SystemCoreClock = HSE_VALUE;
                        break;

                case 0x0C:
                        pllsource = (RCC->PLLCFGR & RCC_PLLCFGR_PLLSRC);
                        pllm = ((RCC->PLLCFGR & RCC_PLLCFGR_PLLM) >> 4) + 1U ;
                        if (pllsource == 0x02UL) {
                                pllvco = (HSI_VALUE / pllm);
                        } else {
                                pllvco = (HSE_VALUE / pllm);
                        }
                        pllvco = pllvco * ((RCC->PLLCFGR & RCC_PLLCFGR_PLLN) >> 8);
                        pllr = (((RCC->PLLCFGR & RCC_PLLCFGR_PLLR) >> 25) + 1U) * 2U;
                        SystemCoreClock = pllvco/pllr;
                        break;

                default:
                        break;
        }
        tmp = AHBPrescTable[((RCC->CFGR & RCC_CFGR_HPRE) >> 4)];
        SystemCoreClock >>= tmp;
}
