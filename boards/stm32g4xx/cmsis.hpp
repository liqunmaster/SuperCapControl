#pragma once

#if   defined ( __ICCARM__ )
        #pragma system_include         /* treat file as system include file for MISRA check */
#elif defined (__clang__)
        #pragma clang system_header   /* treat file as system include file */
#endif

#ifndef __CORE_CM4_H_GENERIC
#define __CORE_CM4_H_GENERIC

#include <stdint.h>

#ifdef __cplusplus
 extern "C" {
#endif

/*******************************************************************************
 *                 CMSIS definitions
 ******************************************************************************/

/**************************************************************************/

/*
 * Copyright (c) 2009-2019 ARM Limited. All rights reserved.
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Licensed under the Apache License, Version 2.0 (the License); you may
 * not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an AS IS BASIS, WITHOUT
 * WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#if   defined ( __ICCARM__ )
        #pragma system_include         /* treat file as system include file for MISRA check */
#elif defined (__clang__)
        #pragma clang system_header   /* treat file as system include file */
#endif

#ifndef __CMSIS_VERSION_H
#define __CMSIS_VERSION_H

/*  CMSIS Version definitions */
#define __CM_CMSIS_VERSION_MAIN  ( 5U)    /* [31:16] CMSIS Core(M) main version */
#define __CM_CMSIS_VERSION_SUB   ( 3U)    /* [15:0]  CMSIS Core(M) sub version */
#define __CM_CMSIS_VERSION       ((__CM_CMSIS_VERSION_MAIN << 16U) | \
                                   __CM_CMSIS_VERSION_SUB           )    /* CMSIS Core(M) version number */
#endif

/* CMSIS CM4 definitions */
#define __CM4_CMSIS_VERSION_MAIN  (__CM_CMSIS_VERSION_MAIN)    /* \deprecated [31:16] CMSIS HAL main version */
#define __CM4_CMSIS_VERSION_SUB   (__CM_CMSIS_VERSION_SUB)    /* \deprecated [15:0]  CMSIS HAL sub version */
#define __CM4_CMSIS_VERSION       ((__CM4_CMSIS_VERSION_MAIN << 16U) | \
                                    __CM4_CMSIS_VERSION_SUB           )    /* \deprecated CMSIS HAL version number */

#define __CORTEX_M                (4U)    /* Cortex-M Core */

#if defined ( __CC_ARM )
        #if defined __TARGET_FPU_VFP
                #if defined (__FPU_PRESENT) && (__FPU_PRESENT == 1U)
                        #define __FPU_USED       1U
                #else
                        #error "Compiler generates FPU instructions for a device without an FPU (check __FPU_PRESENT)"
                        #define __FPU_USED       0U
                #endif
        #else
                #define __FPU_USED         0U
        #endif

#elif defined (__ARMCC_VERSION) && (__ARMCC_VERSION >= 6010050)
        #if defined __ARM_FP
                #if defined (__FPU_PRESENT) && (__FPU_PRESENT == 1U)
                        #define __FPU_USED       1U
                #else
                        #warning "Compiler generates FPU instructions for a device without an FPU (check __FPU_PRESENT)"
                        #define __FPU_USED       0U
                #endif
        #else
                #define __FPU_USED         0U
        #endif

#elif defined ( __GNUC__ )
        #if defined (__VFP_FP__) && !defined(__SOFTFP__)
                #if defined (__FPU_PRESENT) && (__FPU_PRESENT == 1U)
                        #define __FPU_USED       1U
                #else
                        #error "Compiler generates FPU instructions for a device without an FPU (check __FPU_PRESENT)"
                        #define __FPU_USED       0U
                #endif
        #else
                #define __FPU_USED         0U
        #endif

#elif defined ( __ICCARM__ )
        #if defined __ARMVFP__
                #if defined (__FPU_PRESENT) && (__FPU_PRESENT == 1U)
                        #define __FPU_USED       1U
                #else
                        #error "Compiler generates FPU instructions for a device without an FPU (check __FPU_PRESENT)"
                        #define __FPU_USED       0U
                #endif
        #else
                #define __FPU_USED         0U
        #endif

#elif defined ( __TI_ARM__ )
        #if defined __TI_VFP_SUPPORT__
                #if defined (__FPU_PRESENT) && (__FPU_PRESENT == 1U)
                        #define __FPU_USED       1U
                #else
                        #error "Compiler generates FPU instructions for a device without an FPU (check __FPU_PRESENT)"
                        #define __FPU_USED       0U
                #endif
        #else
                #define __FPU_USED         0U
        #endif

#elif defined ( __TASKING__ )
        #if defined __FPU_VFP__
                #if defined (__FPU_PRESENT) && (__FPU_PRESENT == 1U)
                        #define __FPU_USED       1U
                #else
                        #error "Compiler generates FPU instructions for a device without an FPU (check __FPU_PRESENT)"
                        #define __FPU_USED       0U
                #endif
        #else
                #define __FPU_USED         0U
        #endif

#elif defined ( __CSMC__ )
        #if ( __CSMC__ & 0x400U)
                #if defined (__FPU_PRESENT) && (__FPU_PRESENT == 1U)
                        #define __FPU_USED       1U
                #else
                        #error "Compiler generates FPU instructions for a device without an FPU (check __FPU_PRESENT)"
                        #define __FPU_USED       0U
                #endif
        #else
                #define __FPU_USED         0U
        #endif

#endif

/**************************************************************************/

/*
 * Copyright (c) 2009-2018 Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Licensed under the Apache License, Version 2.0 (the License); you may
 * not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an AS IS BASIS, WITHOUT
 * WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#ifndef __CMSIS_COMPILER_H
#define __CMSIS_COMPILER_H

#include <stdint.h>

/*
 * Arm Compiler 4/5
 */
#if   defined ( __CC_ARM )
/**************************************************************************/

/*
 * Copyright (c) 2009-2019 Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Licensed under the Apache License, Version 2.0 (the License); you may
 * not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an AS IS BASIS, WITHOUT
 * WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#ifndef __CMSIS_ARMCC_H
#define __CMSIS_ARMCC_H

#if defined(__ARMCC_VERSION) && (__ARMCC_VERSION < 400677)
        #error "Please use Arm Compiler Toolchain V4.0.677 or later!"
#endif

/* CMSIS compiler control architecture macros */
#if ((defined (__TARGET_ARCH_6_M  ) && (__TARGET_ARCH_6_M   == 1)) || \
     (defined (__TARGET_ARCH_6S_M ) && (__TARGET_ARCH_6S_M  == 1))   )
        #define __ARM_ARCH_6M__           1
#endif

#if (defined (__TARGET_ARCH_7_M ) && (__TARGET_ARCH_7_M  == 1))
        #define __ARM_ARCH_7M__           1
#endif

#if (defined (__TARGET_ARCH_7E_M) && (__TARGET_ARCH_7E_M == 1))
        #define __ARM_ARCH_7EM__          1
#endif

  /* __ARM_ARCH_8M_BASE__  not applicable */
  /* __ARM_ARCH_8M_MAIN__  not applicable */

/* CMSIS compiler control DSP macros */
#if ((defined (__ARM_ARCH_7EM__) && (__ARM_ARCH_7EM__ == 1))     )
        #define __ARM_FEATURE_DSP         1
#endif

/* CMSIS compiler specific defines */
#ifndef   __ASM
        #define __ASM                                  __asm
#endif
#ifndef   __INLINE
        #define __INLINE                               __inline
#endif
#ifndef   __STATIC_INLINE
        #define __STATIC_INLINE                        static __inline
#endif
#ifndef   __STATIC_FORCEINLINE
        #define __STATIC_FORCEINLINE                   static __forceinline
#endif
#ifndef   __NO_RETURN
        #define __NO_RETURN                            __declspec(noreturn)
#endif
#ifndef   __USED
        #define __USED                                 __attribute__((used))
#endif
#ifndef   __WEAK
        #define __WEAK                                 __attribute__((weak))
#endif
#ifndef   __PACKED
        #define __PACKED                               __attribute__((packed))
#endif
#ifndef   __PACKED_STRUCT
        #define __PACKED_STRUCT                        __packed struct
#endif
#ifndef   __PACKED_UNION
        #define __PACKED_UNION                         __packed union
#endif
#ifndef   __UNALIGNED_UINT32        /* deprecated */
        #define __UNALIGNED_UINT32(x)                  (*((__packed uint32_t *)(x)))
#endif
#ifndef   __UNALIGNED_UINT16_WRITE
        #define __UNALIGNED_UINT16_WRITE(addr, val)    ((*((__packed uint16_t *)(addr))) = (val))
#endif
#ifndef   __UNALIGNED_UINT16_READ
        #define __UNALIGNED_UINT16_READ(addr)          (*((const __packed uint16_t *)(addr)))
#endif
#ifndef   __UNALIGNED_UINT32_WRITE
        #define __UNALIGNED_UINT32_WRITE(addr, val)    ((*((__packed uint32_t *)(addr))) = (val))
#endif
#ifndef   __UNALIGNED_UINT32_READ
        #define __UNALIGNED_UINT32_READ(addr)          (*((const __packed uint32_t *)(addr)))
#endif
#ifndef   __ALIGNED
        #define __ALIGNED(x)                           __attribute__((aligned(x)))
#endif
#ifndef   __RESTRICT
        #define __RESTRICT                             __restrict
#endif
#ifndef   __COMPILER_BARRIER
        #define __COMPILER_BARRIER()                   __memory_changed()
#endif

/* #########################  Startup and Lowlevel Init  ######################## */

#ifndef __PROGRAM_START
#define __PROGRAM_START           __main
#endif

#ifndef __INITIAL_SP
#define __INITIAL_SP              Image$$ARM_LIB_STACK$$ZI$$Limit
#endif

#ifndef __STACK_LIMIT
#define __STACK_LIMIT             Image$$ARM_LIB_STACK$$ZI$$Base
#endif

#ifndef __VECTOR_TABLE
#define __VECTOR_TABLE            __Vectors
#endif

#ifndef __VECTOR_TABLE_ATTRIBUTE
#define __VECTOR_TABLE_ATTRIBUTE  __attribute((used, section("RESET")))
#endif

/* ###########################  Core Function Access  ########################### */

/* intrinsic void __enable_irq();     */

/* intrinsic void __disable_irq();    */

__STATIC_INLINE uint32_t __get_CONTROL(void)
{
  register uint32_t __regControl         __ASM("control");
        return(__regControl);
}

__STATIC_INLINE void __set_CONTROL(uint32_t control)
{
  register uint32_t __regControl         __ASM("control");
        __regControl = control;
}

__STATIC_INLINE uint32_t __get_IPSR(void)
{
  register uint32_t __regIPSR          __ASM("ipsr");
        return(__regIPSR);
}

__STATIC_INLINE uint32_t __get_APSR(void)
{
  register uint32_t __regAPSR          __ASM("apsr");
        return(__regAPSR);
}

__STATIC_INLINE uint32_t __get_xPSR(void)
{
  register uint32_t __regXPSR          __ASM("xpsr");
        return(__regXPSR);
}

__STATIC_INLINE uint32_t __get_PSP(void)
{
  register uint32_t __regProcessStackPointer  __ASM("psp");
        return(__regProcessStackPointer);
}

__STATIC_INLINE void __set_PSP(uint32_t topOfProcStack)
{
  register uint32_t __regProcessStackPointer  __ASM("psp");
        __regProcessStackPointer = topOfProcStack;
}

__STATIC_INLINE uint32_t __get_MSP(void)
{
  register uint32_t __regMainStackPointer     __ASM("msp");
        return(__regMainStackPointer);
}

__STATIC_INLINE void __set_MSP(uint32_t topOfMainStack)
{
  register uint32_t __regMainStackPointer     __ASM("msp");
        __regMainStackPointer = topOfMainStack;
}

__STATIC_INLINE uint32_t __get_PRIMASK(void)
{
  register uint32_t __regPriMask         __ASM("primask");
        return(__regPriMask);
}

__STATIC_INLINE void __set_PRIMASK(uint32_t priMask)
{
  register uint32_t __regPriMask         __ASM("primask");
        __regPriMask = (priMask);
}

#if ((defined (__ARM_ARCH_7M__ ) && (__ARM_ARCH_7M__  == 1)) || \
     (defined (__ARM_ARCH_7EM__) && (__ARM_ARCH_7EM__ == 1))     )

#define __enable_fault_irq                __enable_fiq

#define __disable_fault_irq               __disable_fiq

__STATIC_INLINE uint32_t  __get_BASEPRI(void)
{
  register uint32_t __regBasePri         __ASM("basepri");
        return(__regBasePri);
}

__STATIC_INLINE void __set_BASEPRI(uint32_t basePri)
{
  register uint32_t __regBasePri         __ASM("basepri");
        __regBasePri = (basePri & 0xFFU);
}

__STATIC_INLINE void __set_BASEPRI_MAX(uint32_t basePri)
{
  register uint32_t __regBasePriMax      __ASM("basepri_max");
        __regBasePriMax = (basePri & 0xFFU);
}

__STATIC_INLINE uint32_t __get_FAULTMASK(void)
{
  register uint32_t __regFaultMask       __ASM("faultmask");
        return(__regFaultMask);
}

__STATIC_INLINE void __set_FAULTMASK(uint32_t faultMask)
{
  register uint32_t __regFaultMask       __ASM("faultmask");
        __regFaultMask = (faultMask & (uint32_t)1U);
}

#endif /* ((defined (__ARM_ARCH_7M__ ) && (__ARM_ARCH_7M__  == 1)) || \
           (defined (__ARM_ARCH_7EM__) && (__ARM_ARCH_7EM__ == 1))     ) */

__STATIC_INLINE uint32_t __get_FPSCR(void)
{
#if ((defined (__FPU_PRESENT) && (__FPU_PRESENT == 1U)) && \
     (defined (__FPU_USED   ) && (__FPU_USED    == 1U))     )
  register uint32_t __regfpscr         __ASM("fpscr");
        return(__regfpscr);
#else
   return(0U);
#endif
}

__STATIC_INLINE void __set_FPSCR(uint32_t fpscr)
{
#if ((defined (__FPU_PRESENT) && (__FPU_PRESENT == 1U)) && \
     (defined (__FPU_USED   ) && (__FPU_USED    == 1U))     )
  register uint32_t __regfpscr         __ASM("fpscr");
        __regfpscr = (fpscr);
#else
  (void)fpscr;
#endif
}

/* ##########################  Core Instruction Access  ######################### */

#define __NOP                             __nop

#define __WFI                             __wfi

#define __WFE                             __wfe

#define __SEV                             __sev

#define __ISB() do {\
                   __schedule_barrier();\
                   __isb(0xF);\
                   __schedule_barrier();\
                } while (0U)

#define __DSB() do {\
                   __schedule_barrier();\
                   __dsb(0xF);\
                   __schedule_barrier();\
                } while (0U)

#define __DMB() do {\
                   __schedule_barrier();\
                   __dmb(0xF);\
                   __schedule_barrier();\
                } while (0U)

#define __REV                             __rev

#ifndef __NO_EMBEDDED_ASM
__attribute__((section(".rev16_text"))) __STATIC_INLINE __ASM uint32_t __REV16(uint32_t value)
{
  rev16 r0, r0
  bx lr
}
#endif

#ifndef __NO_EMBEDDED_ASM
__attribute__((section(".revsh_text"))) __STATIC_INLINE __ASM int16_t __REVSH(int16_t value)
{
  revsh r0, r0
  bx lr
}
#endif

#define __ROR                             __ror

#define __BKPT(value)                       __breakpoint(value)

#if ((defined (__ARM_ARCH_7M__ ) && (__ARM_ARCH_7M__  == 1)) || \
     (defined (__ARM_ARCH_7EM__) && (__ARM_ARCH_7EM__ == 1))     )
        #define __RBIT                          __rbit
#else
__attribute__((always_inline)) __STATIC_INLINE uint32_t __RBIT(uint32_t value)
{
        uint32_t result;
        uint32_t s = (4U /*sizeof(v)*/ * 8U) - 1U; /* extra shift needed at end */

        result = value;                      /* r will be reversed bits of v; first get LSB of v */
        for (value >>= 1U; value != 0U; value >>= 1U)
        {
    result <<= 1U;
                result |= value & 1U;
    s--;
        }
  result <<= s;                        /* shift when v's highest bits are zero */
        return result;
}
#endif

#define __CLZ                             __clz

#if ((defined (__ARM_ARCH_7M__ ) && (__ARM_ARCH_7M__  == 1)) || \
     (defined (__ARM_ARCH_7EM__) && (__ARM_ARCH_7EM__ == 1))     )

#if defined(__ARMCC_VERSION) && (__ARMCC_VERSION < 5060020)
        #define __LDREXB(ptr)                                                        ((uint8_t ) __ldrex(ptr))
#else
        #define __LDREXB(ptr)          _Pragma("push") _Pragma("diag_suppress 3731") ((uint8_t ) __ldrex(ptr))  _Pragma("pop")
#endif

#if defined(__ARMCC_VERSION) && (__ARMCC_VERSION < 5060020)
        #define __LDREXH(ptr)                                                        ((uint16_t) __ldrex(ptr))
#else
        #define __LDREXH(ptr)          _Pragma("push") _Pragma("diag_suppress 3731") ((uint16_t) __ldrex(ptr))  _Pragma("pop")
#endif

#if defined(__ARMCC_VERSION) && (__ARMCC_VERSION < 5060020)
        #define __LDREXW(ptr)                                                        ((uint32_t ) __ldrex(ptr))
#else
        #define __LDREXW(ptr)          _Pragma("push") _Pragma("diag_suppress 3731") ((uint32_t ) __ldrex(ptr))  _Pragma("pop")
#endif

#if defined(__ARMCC_VERSION) && (__ARMCC_VERSION < 5060020)
        #define __STREXB(value, ptr)                                                 __strex(value, ptr)
#else
        #define __STREXB(value, ptr)   _Pragma("push") _Pragma("diag_suppress 3731") __strex(value, ptr)        _Pragma("pop")
#endif

#if defined(__ARMCC_VERSION) && (__ARMCC_VERSION < 5060020)
        #define __STREXH(value, ptr)                                                 __strex(value, ptr)
#else
        #define __STREXH(value, ptr)   _Pragma("push") _Pragma("diag_suppress 3731") __strex(value, ptr)        _Pragma("pop")
#endif

#if defined(__ARMCC_VERSION) && (__ARMCC_VERSION < 5060020)
        #define __STREXW(value, ptr)                                                 __strex(value, ptr)
#else
        #define __STREXW(value, ptr)   _Pragma("push") _Pragma("diag_suppress 3731") __strex(value, ptr)        _Pragma("pop")
#endif

#define __CLREX                           __clrex

#define __SSAT                            __ssat

#define __USAT                            __usat

#ifndef __NO_EMBEDDED_ASM
__attribute__((section(".rrx_text"))) __STATIC_INLINE __ASM uint32_t __RRX(uint32_t value)
{
  rrx r0, r0
  bx lr
}
#endif

#define __LDRBT(ptr)                      ((uint8_t )  __ldrt(ptr))

#define __LDRHT(ptr)                      ((uint16_t)  __ldrt(ptr))

#define __LDRT(ptr)                       ((uint32_t ) __ldrt(ptr))

#define __STRBT(value, ptr)               __strt(value, ptr)

#define __STRHT(value, ptr)               __strt(value, ptr)

#define __STRT(value, ptr)                __strt(value, ptr)

#else  /* ((defined (__ARM_ARCH_7M__ ) && (__ARM_ARCH_7M__  == 1)) || \
           (defined (__ARM_ARCH_7EM__) && (__ARM_ARCH_7EM__ == 1))     ) */

__attribute__((always_inline)) __STATIC_INLINE int32_t __SSAT(int32_t val, uint32_t sat)
{
        if ((sat >= 1U) && (sat <= 32U))
        {
                const int32_t max = (int32_t)((1U << (sat - 1U)) - 1U);
                const int32_t min = -1 - max ;
                if (val > max)
                {
                        return max;
                }
                else if (val < min)
                {
                        return min;
                }
        }
        return val;
}

__attribute__((always_inline)) __STATIC_INLINE uint32_t __USAT(int32_t val, uint32_t sat)
{
        if (sat <= 31U)
        {
                const uint32_t max = ((1U << sat) - 1U);
                if (val > (int32_t)max)
                {
                        return max;
                }
                else if (val < 0)
                {
                        return 0U;
                }
        }
        return (uint32_t)val;
}

#endif /* ((defined (__ARM_ARCH_7M__ ) && (__ARM_ARCH_7M__  == 1)) || \
           (defined (__ARM_ARCH_7EM__) && (__ARM_ARCH_7EM__ == 1))     ) */

  /* end of group CMSIS_Core_InstructionInterface */

/* ###################  Compiler specific Intrinsics  ########################### */

#if ((defined (__ARM_ARCH_7EM__) && (__ARM_ARCH_7EM__ == 1))     )

#define __SADD8                           __sadd8
#define __QADD8                           __qadd8
#define __SHADD8                          __shadd8
#define __UADD8                           __uadd8
#define __UQADD8                          __uqadd8
#define __UHADD8                          __uhadd8
#define __SSUB8                           __ssub8
#define __QSUB8                           __qsub8
#define __SHSUB8                          __shsub8
#define __USUB8                           __usub8
#define __UQSUB8                          __uqsub8
#define __UHSUB8                          __uhsub8
#define __SADD16                          __sadd16
#define __QADD16                          __qadd16
#define __SHADD16                         __shadd16
#define __UADD16                          __uadd16
#define __UQADD16                         __uqadd16
#define __UHADD16                         __uhadd16
#define __SSUB16                          __ssub16
#define __QSUB16                          __qsub16
#define __SHSUB16                         __shsub16
#define __USUB16                          __usub16
#define __UQSUB16                         __uqsub16
#define __UHSUB16                         __uhsub16
#define __SASX                            __sasx
#define __QASX                            __qasx
#define __SHASX                           __shasx
#define __UASX                            __uasx
#define __UQASX                           __uqasx
#define __UHASX                           __uhasx
#define __SSAX                            __ssax
#define __QSAX                            __qsax
#define __SHSAX                           __shsax
#define __USAX                            __usax
#define __UQSAX                           __uqsax
#define __UHSAX                           __uhsax
#define __USAD8                           __usad8
#define __USADA8                          __usada8
#define __SSAT16                          __ssat16
#define __USAT16                          __usat16
#define __UXTB16                          __uxtb16
#define __UXTAB16                         __uxtab16
#define __SXTB16                          __sxtb16
#define __SXTAB16                         __sxtab16
#define __SMUAD                           __smuad
#define __SMUADX                          __smuadx
#define __SMLAD                           __smlad
#define __SMLADX                          __smladx
#define __SMLALD                          __smlald
#define __SMLALDX                         __smlaldx
#define __SMUSD                           __smusd
#define __SMUSDX                          __smusdx
#define __SMLSD                           __smlsd
#define __SMLSDX                          __smlsdx
#define __SMLSLD                          __smlsld
#define __SMLSLDX                         __smlsldx
#define __SEL                             __sel
#define __QADD                            __qadd
#define __QSUB                            __qsub

#define __PKHBT(ARG1,ARG2,ARG3)          ( ((((uint32_t)(ARG1))          ) & 0x0000FFFFUL) |  \
                                           ((((uint32_t)(ARG2)) << (ARG3)) & 0xFFFF0000UL)  )

#define __PKHTB(ARG1,ARG2,ARG3)          ( ((((uint32_t)(ARG1))          ) & 0xFFFF0000UL) |  \
                                           ((((uint32_t)(ARG2)) >> (ARG3)) & 0x0000FFFFUL)  )

#define __SMMLA(ARG1,ARG2,ARG3)          ( (int32_t)((((int64_t)(ARG1) * (ARG2)) + \
                                                      ((int64_t)(ARG3) << 32U)     ) >> 32U))

#endif /* ((defined (__ARM_ARCH_7EM__) && (__ARM_ARCH_7EM__ == 1))     ) */

#endif /* __CMSIS_ARMCC_H */

/*
 * Arm Compiler 6.6 LTM (armclang)
 */
#elif defined (__ARMCC_VERSION) && (__ARMCC_VERSION >= 6010050) && (__ARMCC_VERSION < 6100100)
/**************************************************************************/

/*
 * Copyright (c) 2018-2019 Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Licensed under the Apache License, Version 2.0 (the License); you may
 * not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an AS IS BASIS, WITHOUT
 * WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

/*lint -esym(9058, IRQn)*/ /* disable MISRA 2012 Rule 2.4 for IRQn */

#ifndef __CMSIS_ARMCLANG_H
#define __CMSIS_ARMCLANG_H

#pragma clang system_header   /* treat file as system include file */

#ifndef __ARM_COMPAT_H
#include <arm_compat.h>    /* Compatibility header for Arm Compiler 5 intrinsics */
#endif

/* CMSIS compiler specific defines */
#ifndef   __ASM
        #define __ASM                                  __asm
#endif
#ifndef   __INLINE
        #define __INLINE                               __inline
#endif
#ifndef   __STATIC_INLINE
        #define __STATIC_INLINE                        static __inline
#endif
#ifndef   __STATIC_FORCEINLINE
        #define __STATIC_FORCEINLINE                   __attribute__((always_inline)) static __inline
#endif
#ifndef   __NO_RETURN
        #define __NO_RETURN                            __attribute__((__noreturn__))
#endif
#ifndef   __USED
        #define __USED                                 __attribute__((used))
#endif
#ifndef   __WEAK
        #define __WEAK                                 __attribute__((weak))
#endif
#ifndef   __PACKED
        #define __PACKED                               __attribute__((packed, aligned(1)))
#endif
#ifndef   __PACKED_STRUCT
        #define __PACKED_STRUCT                        struct __attribute__((packed, aligned(1)))
#endif
#ifndef   __PACKED_UNION
        #define __PACKED_UNION                         union __attribute__((packed, aligned(1)))
#endif
#ifndef   __UNALIGNED_UINT32        /* deprecated */
        #pragma clang diagnostic push
        #pragma clang diagnostic ignored "-Wpacked"
/*lint -esym(9058, T_UINT32)*/ /* disable MISRA 2012 Rule 2.4 for T_UINT32 */
        struct __attribute__((packed)) T_UINT32 { uint32_t v; };
        #pragma clang diagnostic pop
        #define __UNALIGNED_UINT32(x)                  (((struct T_UINT32 *)(x))->v)
#endif
#ifndef   __UNALIGNED_UINT16_WRITE
        #pragma clang diagnostic push
        #pragma clang diagnostic ignored "-Wpacked"
/*lint -esym(9058, T_UINT16_WRITE)*/ /* disable MISRA 2012 Rule 2.4 for T_UINT16_WRITE */
        __PACKED_STRUCT T_UINT16_WRITE { uint16_t v; };
        #pragma clang diagnostic pop
        #define __UNALIGNED_UINT16_WRITE(addr, val)    (void)((((struct T_UINT16_WRITE *)(void *)(addr))->v) = (val))
#endif
#ifndef   __UNALIGNED_UINT16_READ
        #pragma clang diagnostic push
        #pragma clang diagnostic ignored "-Wpacked"
/*lint -esym(9058, T_UINT16_READ)*/ /* disable MISRA 2012 Rule 2.4 for T_UINT16_READ */
        __PACKED_STRUCT T_UINT16_READ { uint16_t v; };
        #pragma clang diagnostic pop
        #define __UNALIGNED_UINT16_READ(addr)          (((const struct T_UINT16_READ *)(const void *)(addr))->v)
#endif
#ifndef   __UNALIGNED_UINT32_WRITE
        #pragma clang diagnostic push
        #pragma clang diagnostic ignored "-Wpacked"
/*lint -esym(9058, T_UINT32_WRITE)*/ /* disable MISRA 2012 Rule 2.4 for T_UINT32_WRITE */
        __PACKED_STRUCT T_UINT32_WRITE { uint32_t v; };
        #pragma clang diagnostic pop
        #define __UNALIGNED_UINT32_WRITE(addr, val)    (void)((((struct T_UINT32_WRITE *)(void *)(addr))->v) = (val))
#endif
#ifndef   __UNALIGNED_UINT32_READ
        #pragma clang diagnostic push
        #pragma clang diagnostic ignored "-Wpacked"
/*lint -esym(9058, T_UINT32_READ)*/ /* disable MISRA 2012 Rule 2.4 for T_UINT32_READ */
        __PACKED_STRUCT T_UINT32_READ { uint32_t v; };
        #pragma clang diagnostic pop
        #define __UNALIGNED_UINT32_READ(addr)          (((const struct T_UINT32_READ *)(const void *)(addr))->v)
#endif
#ifndef   __ALIGNED
        #define __ALIGNED(x)                           __attribute__((aligned(x)))
#endif
#ifndef   __RESTRICT
        #define __RESTRICT                             __restrict
#endif
#ifndef   __COMPILER_BARRIER
        #define __COMPILER_BARRIER()                   __ASM volatile("":::"memory")
#endif

/* #########################  Startup and Lowlevel Init  ######################## */

#ifndef __PROGRAM_START
#define __PROGRAM_START           __main
#endif

#ifndef __INITIAL_SP
#define __INITIAL_SP              Image$$ARM_LIB_STACK$$ZI$$Limit
#endif

#ifndef __STACK_LIMIT
#define __STACK_LIMIT             Image$$ARM_LIB_STACK$$ZI$$Base
#endif

#ifndef __VECTOR_TABLE
#define __VECTOR_TABLE            __Vectors
#endif

#ifndef __VECTOR_TABLE_ATTRIBUTE
#define __VECTOR_TABLE_ATTRIBUTE  __attribute((used, section("RESET")))
#endif

/* ###########################  Core Function Access  ########################### */

/* intrinsic void __enable_irq();  see arm_compat.h */

/* intrinsic void __disable_irq();  see arm_compat.h */

__STATIC_FORCEINLINE uint32_t __get_CONTROL(void)
{
        uint32_t result;

        __ASM volatile ("MRS %0, control" : "=r" (result) );
        return(result);
}

#if (defined (__ARM_FEATURE_CMSE ) && (__ARM_FEATURE_CMSE == 3))

__STATIC_FORCEINLINE uint32_t __TZ_get_CONTROL_NS(void)
{
        uint32_t result;

        __ASM volatile ("MRS %0, control_ns" : "=r" (result) );
        return(result);
}
#endif

__STATIC_FORCEINLINE void __set_CONTROL(uint32_t control)
{
        __ASM volatile ("MSR control, %0" : : "r" (control) : "memory");
}

#if (defined (__ARM_FEATURE_CMSE ) && (__ARM_FEATURE_CMSE == 3))

__STATIC_FORCEINLINE void __TZ_set_CONTROL_NS(uint32_t control)
{
        __ASM volatile ("MSR control_ns, %0" : : "r" (control) : "memory");
}
#endif

__STATIC_FORCEINLINE uint32_t __get_IPSR(void)
{
        uint32_t result;

        __ASM volatile ("MRS %0, ipsr" : "=r" (result) );
        return(result);
}

__STATIC_FORCEINLINE uint32_t __get_APSR(void)
{
        uint32_t result;

        __ASM volatile ("MRS %0, apsr" : "=r" (result) );
        return(result);
}

__STATIC_FORCEINLINE uint32_t __get_xPSR(void)
{
        uint32_t result;

        __ASM volatile ("MRS %0, xpsr" : "=r" (result) );
        return(result);
}

__STATIC_FORCEINLINE uint32_t __get_PSP(void)
{
        uint32_t result;

        __ASM volatile ("MRS %0, psp"  : "=r" (result) );
        return(result);
}

#if (defined (__ARM_FEATURE_CMSE ) && (__ARM_FEATURE_CMSE == 3))

__STATIC_FORCEINLINE uint32_t __TZ_get_PSP_NS(void)
{
        uint32_t result;

        __ASM volatile ("MRS %0, psp_ns"  : "=r" (result) );
        return(result);
}
#endif

__STATIC_FORCEINLINE void __set_PSP(uint32_t topOfProcStack)
{
        __ASM volatile ("MSR psp, %0" : : "r" (topOfProcStack) : );
}

#if (defined (__ARM_FEATURE_CMSE ) && (__ARM_FEATURE_CMSE == 3))

__STATIC_FORCEINLINE void __TZ_set_PSP_NS(uint32_t topOfProcStack)
{
        __ASM volatile ("MSR psp_ns, %0" : : "r" (topOfProcStack) : );
}
#endif

__STATIC_FORCEINLINE uint32_t __get_MSP(void)
{
        uint32_t result;

        __ASM volatile ("MRS %0, msp" : "=r" (result) );
        return(result);
}

#if (defined (__ARM_FEATURE_CMSE ) && (__ARM_FEATURE_CMSE == 3))

__STATIC_FORCEINLINE uint32_t __TZ_get_MSP_NS(void)
{
        uint32_t result;

        __ASM volatile ("MRS %0, msp_ns" : "=r" (result) );
        return(result);
}
#endif

__STATIC_FORCEINLINE void __set_MSP(uint32_t topOfMainStack)
{
        __ASM volatile ("MSR msp, %0" : : "r" (topOfMainStack) : );
}

#if (defined (__ARM_FEATURE_CMSE ) && (__ARM_FEATURE_CMSE == 3))

__STATIC_FORCEINLINE void __TZ_set_MSP_NS(uint32_t topOfMainStack)
{
        __ASM volatile ("MSR msp_ns, %0" : : "r" (topOfMainStack) : );
}
#endif

#if (defined (__ARM_FEATURE_CMSE ) && (__ARM_FEATURE_CMSE == 3))

__STATIC_FORCEINLINE uint32_t __TZ_get_SP_NS(void)
{
        uint32_t result;

        __ASM volatile ("MRS %0, sp_ns" : "=r" (result) );
        return(result);
}

__STATIC_FORCEINLINE void __TZ_set_SP_NS(uint32_t topOfStack)
{
        __ASM volatile ("MSR sp_ns, %0" : : "r" (topOfStack) : );
}
#endif

__STATIC_FORCEINLINE uint32_t __get_PRIMASK(void)
{
        uint32_t result;

        __ASM volatile ("MRS %0, primask" : "=r" (result) );
        return(result);
}

#if (defined (__ARM_FEATURE_CMSE ) && (__ARM_FEATURE_CMSE == 3))

__STATIC_FORCEINLINE uint32_t __TZ_get_PRIMASK_NS(void)
{
        uint32_t result;

        __ASM volatile ("MRS %0, primask_ns" : "=r" (result) );
        return(result);
}
#endif

__STATIC_FORCEINLINE void __set_PRIMASK(uint32_t priMask)
{
        __ASM volatile ("MSR primask, %0" : : "r" (priMask) : "memory");
}

#if (defined (__ARM_FEATURE_CMSE ) && (__ARM_FEATURE_CMSE == 3))

__STATIC_FORCEINLINE void __TZ_set_PRIMASK_NS(uint32_t priMask)
{
        __ASM volatile ("MSR primask_ns, %0" : : "r" (priMask) : "memory");
}
#endif

#if ((defined (__ARM_ARCH_7M__      ) && (__ARM_ARCH_7M__      == 1)) || \
     (defined (__ARM_ARCH_7EM__     ) && (__ARM_ARCH_7EM__     == 1)) || \
     (defined (__ARM_ARCH_8M_MAIN__ ) && (__ARM_ARCH_8M_MAIN__ == 1))    )

#define __enable_fault_irq                __enable_fiq   /* see arm_compat.h */

#define __disable_fault_irq               __disable_fiq   /* see arm_compat.h */

__STATIC_FORCEINLINE uint32_t __get_BASEPRI(void)
{
        uint32_t result;

        __ASM volatile ("MRS %0, basepri" : "=r" (result) );
        return(result);
}

#if (defined (__ARM_FEATURE_CMSE ) && (__ARM_FEATURE_CMSE == 3))

__STATIC_FORCEINLINE uint32_t __TZ_get_BASEPRI_NS(void)
{
        uint32_t result;

        __ASM volatile ("MRS %0, basepri_ns" : "=r" (result) );
        return(result);
}
#endif

__STATIC_FORCEINLINE void __set_BASEPRI(uint32_t basePri)
{
        __ASM volatile ("MSR basepri, %0" : : "r" (basePri) : "memory");
}

#if (defined (__ARM_FEATURE_CMSE ) && (__ARM_FEATURE_CMSE == 3))

__STATIC_FORCEINLINE void __TZ_set_BASEPRI_NS(uint32_t basePri)
{
        __ASM volatile ("MSR basepri_ns, %0" : : "r" (basePri) : "memory");
}
#endif

__STATIC_FORCEINLINE void __set_BASEPRI_MAX(uint32_t basePri)
{
        __ASM volatile ("MSR basepri_max, %0" : : "r" (basePri) : "memory");
}

__STATIC_FORCEINLINE uint32_t __get_FAULTMASK(void)
{
        uint32_t result;

        __ASM volatile ("MRS %0, faultmask" : "=r" (result) );
        return(result);
}

#if (defined (__ARM_FEATURE_CMSE ) && (__ARM_FEATURE_CMSE == 3))

__STATIC_FORCEINLINE uint32_t __TZ_get_FAULTMASK_NS(void)
{
        uint32_t result;

        __ASM volatile ("MRS %0, faultmask_ns" : "=r" (result) );
        return(result);
}
#endif

__STATIC_FORCEINLINE void __set_FAULTMASK(uint32_t faultMask)
{
        __ASM volatile ("MSR faultmask, %0" : : "r" (faultMask) : "memory");
}

#if (defined (__ARM_FEATURE_CMSE ) && (__ARM_FEATURE_CMSE == 3))

__STATIC_FORCEINLINE void __TZ_set_FAULTMASK_NS(uint32_t faultMask)
{
        __ASM volatile ("MSR faultmask_ns, %0" : : "r" (faultMask) : "memory");
}
#endif

#endif /* ((defined (__ARM_ARCH_7M__      ) && (__ARM_ARCH_7M__      == 1)) || \
           (defined (__ARM_ARCH_7EM__     ) && (__ARM_ARCH_7EM__     == 1)) || \
           (defined (__ARM_ARCH_8M_MAIN__ ) && (__ARM_ARCH_8M_MAIN__ == 1))    ) */

#if ((defined (__ARM_ARCH_8M_MAIN__ ) && (__ARM_ARCH_8M_MAIN__ == 1)) || \
     (defined (__ARM_ARCH_8M_BASE__ ) && (__ARM_ARCH_8M_BASE__ == 1))    )

__STATIC_FORCEINLINE uint32_t __get_PSPLIM(void)
{
#if (!(defined (__ARM_ARCH_8M_MAIN__ ) && (__ARM_ARCH_8M_MAIN__ == 1)) && \
    (!defined (__ARM_FEATURE_CMSE) || (__ARM_FEATURE_CMSE < 3)))
    // without main extensions, the non-secure PSPLIM is RAZ/WI
        return 0U;
#else
        uint32_t result;
        __ASM volatile ("MRS %0, psplim"  : "=r" (result) );
        return result;
#endif
}

#if (defined (__ARM_FEATURE_CMSE) && (__ARM_FEATURE_CMSE == 3))

__STATIC_FORCEINLINE uint32_t __TZ_get_PSPLIM_NS(void)
{
#if (!(defined (__ARM_ARCH_8M_MAIN__ ) && (__ARM_ARCH_8M_MAIN__ == 1)))
  // without main extensions, the non-secure PSPLIM is RAZ/WI
        return 0U;
#else
        uint32_t result;
        __ASM volatile ("MRS %0, psplim_ns"  : "=r" (result) );
        return result;
#endif
}
#endif

__STATIC_FORCEINLINE void __set_PSPLIM(uint32_t ProcStackPtrLimit)
{
#if (!(defined (__ARM_ARCH_8M_MAIN__ ) && (__ARM_ARCH_8M_MAIN__ == 1)) && \
    (!defined (__ARM_FEATURE_CMSE) || (__ARM_FEATURE_CMSE < 3)))
  // without main extensions, the non-secure PSPLIM is RAZ/WI
  (void)ProcStackPtrLimit;
#else
        __ASM volatile ("MSR psplim, %0" : : "r" (ProcStackPtrLimit));
#endif
}

#if (defined (__ARM_FEATURE_CMSE  ) && (__ARM_FEATURE_CMSE   == 3))

__STATIC_FORCEINLINE void __TZ_set_PSPLIM_NS(uint32_t ProcStackPtrLimit)
{
#if (!(defined (__ARM_ARCH_8M_MAIN__ ) && (__ARM_ARCH_8M_MAIN__ == 1)))
  // without main extensions, the non-secure PSPLIM is RAZ/WI
  (void)ProcStackPtrLimit;
#else
        __ASM volatile ("MSR psplim_ns, %0\n" : : "r" (ProcStackPtrLimit));
#endif
}
#endif

__STATIC_FORCEINLINE uint32_t __get_MSPLIM(void)
{
#if (!(defined (__ARM_ARCH_8M_MAIN__ ) && (__ARM_ARCH_8M_MAIN__ == 1)) && \
    (!defined (__ARM_FEATURE_CMSE) || (__ARM_FEATURE_CMSE < 3)))
  // without main extensions, the non-secure MSPLIM is RAZ/WI
        return 0U;
#else
        uint32_t result;
        __ASM volatile ("MRS %0, msplim" : "=r" (result) );
        return result;
#endif
}

#if (defined (__ARM_FEATURE_CMSE  ) && (__ARM_FEATURE_CMSE   == 3))

__STATIC_FORCEINLINE uint32_t __TZ_get_MSPLIM_NS(void)
{
#if (!(defined (__ARM_ARCH_8M_MAIN__ ) && (__ARM_ARCH_8M_MAIN__ == 1)))
  // without main extensions, the non-secure MSPLIM is RAZ/WI
        return 0U;
#else
        uint32_t result;
        __ASM volatile ("MRS %0, msplim_ns" : "=r" (result) );
        return result;
#endif
}
#endif

__STATIC_FORCEINLINE void __set_MSPLIM(uint32_t MainStackPtrLimit)
{
#if (!(defined (__ARM_ARCH_8M_MAIN__ ) && (__ARM_ARCH_8M_MAIN__ == 1)) && \
    (!defined (__ARM_FEATURE_CMSE) || (__ARM_FEATURE_CMSE < 3)))
  // without main extensions, the non-secure MSPLIM is RAZ/WI
  (void)MainStackPtrLimit;
#else
        __ASM volatile ("MSR msplim, %0" : : "r" (MainStackPtrLimit));
#endif
}

#if (defined (__ARM_FEATURE_CMSE  ) && (__ARM_FEATURE_CMSE   == 3))

__STATIC_FORCEINLINE void __TZ_set_MSPLIM_NS(uint32_t MainStackPtrLimit)
{
#if (!(defined (__ARM_ARCH_8M_MAIN__ ) && (__ARM_ARCH_8M_MAIN__ == 1)))
  // without main extensions, the non-secure MSPLIM is RAZ/WI
  (void)MainStackPtrLimit;
#else
        __ASM volatile ("MSR msplim_ns, %0" : : "r" (MainStackPtrLimit));
#endif
}
#endif

#endif /* ((defined (__ARM_ARCH_8M_MAIN__ ) && (__ARM_ARCH_8M_MAIN__ == 1)) || \
           (defined (__ARM_ARCH_8M_BASE__ ) && (__ARM_ARCH_8M_BASE__ == 1))    ) */

#if ((defined (__FPU_PRESENT) && (__FPU_PRESENT == 1U)) && \
     (defined (__FPU_USED   ) && (__FPU_USED    == 1U))     )
#define __get_FPSCR      (uint32_t)__builtin_arm_get_fpscr
#else
#define __get_FPSCR()      ((uint32_t)0U)
#endif

#if ((defined (__FPU_PRESENT) && (__FPU_PRESENT == 1U)) && \
     (defined (__FPU_USED   ) && (__FPU_USED    == 1U))     )
#define __set_FPSCR      __builtin_arm_set_fpscr
#else
#define __set_FPSCR(x)      ((void)(x))
#endif

/* ##########################  Core Instruction Access  ######################### */

/* Define macros for porting to both thumb1 and thumb2.
 * For thumb1, use low register (r0-r7), specified by constraint "l"
 * Otherwise, use general registers, specified by constraint "r" */
#if defined (__thumb__) && !defined (__thumb2__)
#define __CMSIS_GCC_OUT_REG(r) "=l" (r)
#define __CMSIS_GCC_USE_REG(r) "l" (r)
#else
#define __CMSIS_GCC_OUT_REG(r) "=r" (r)
#define __CMSIS_GCC_USE_REG(r) "r" (r)
#endif

#define __NOP          __builtin_arm_nop

#define __WFI          __builtin_arm_wfi

#define __WFE          __builtin_arm_wfe

#define __SEV          __builtin_arm_sev

#define __ISB()        __builtin_arm_isb(0xF)

#define __DSB()        __builtin_arm_dsb(0xF)

#define __DMB()        __builtin_arm_dmb(0xF)

#define __REV(value)   __builtin_bswap32(value)

#define __REV16(value) __ROR(__REV(value), 16)

#define __REVSH(value) (int16_t)__builtin_bswap16(value)

__STATIC_FORCEINLINE uint32_t __ROR(uint32_t op1, uint32_t op2)
{
  op2 %= 32U;
        if (op2 == 0U)
        {
                return op1;
        }
        return (op1 >> op2) | (op1 << (32U - op2));
}

#define __BKPT(value)     __ASM volatile ("bkpt "#value)

#define __RBIT            __builtin_arm_rbit

__STATIC_FORCEINLINE uint8_t __CLZ(uint32_t value)
{
  /* Even though __builtin_clz produces a CLZ instruction on ARM, formally
     __builtin_clz(0) is undefined behaviour, so handle this case specially.
     This guarantees ARM-compatible results if happening to compile on a non-ARM
     target, and ensures the compiler doesn't decide to activate any
     optimisations using the logic "value was passed to __builtin_clz, so it
     is non-zero".
     ARM Compiler 6.10 and possibly earlier will optimise this test away, leaving a
     single CLZ instruction.
   */
        if (value == 0U)
        {
                return 32U;
        }
        return __builtin_clz(value);
}

#if ((defined (__ARM_ARCH_7M__      ) && (__ARM_ARCH_7M__      == 1)) || \
     (defined (__ARM_ARCH_7EM__     ) && (__ARM_ARCH_7EM__     == 1)) || \
     (defined (__ARM_ARCH_8M_MAIN__ ) && (__ARM_ARCH_8M_MAIN__ == 1)) || \
     (defined (__ARM_ARCH_8M_BASE__ ) && (__ARM_ARCH_8M_BASE__ == 1))    )

#define __LDREXB        (uint8_t)__builtin_arm_ldrex

#define __LDREXH        (uint16_t)__builtin_arm_ldrex

#define __LDREXW        (uint32_t)__builtin_arm_ldrex

#define __STREXB        (uint32_t)__builtin_arm_strex

#define __STREXH        (uint32_t)__builtin_arm_strex

#define __STREXW        (uint32_t)__builtin_arm_strex

#define __CLREX             __builtin_arm_clrex

#endif /* ((defined (__ARM_ARCH_7M__      ) && (__ARM_ARCH_7M__      == 1)) || \
           (defined (__ARM_ARCH_7EM__     ) && (__ARM_ARCH_7EM__     == 1)) || \
           (defined (__ARM_ARCH_8M_MAIN__ ) && (__ARM_ARCH_8M_MAIN__ == 1)) || \
           (defined (__ARM_ARCH_8M_BASE__ ) && (__ARM_ARCH_8M_BASE__ == 1))    ) */

#if ((defined (__ARM_ARCH_7M__      ) && (__ARM_ARCH_7M__      == 1)) || \
     (defined (__ARM_ARCH_7EM__     ) && (__ARM_ARCH_7EM__     == 1)) || \
     (defined (__ARM_ARCH_8M_MAIN__ ) && (__ARM_ARCH_8M_MAIN__ == 1))    )

#define __SSAT             __builtin_arm_ssat

#define __USAT             __builtin_arm_usat

__STATIC_FORCEINLINE uint32_t __RRX(uint32_t value)
{
        uint32_t result;

        __ASM volatile ("rrx %0, %1" : __CMSIS_GCC_OUT_REG (result) : __CMSIS_GCC_USE_REG (value) );
        return(result);
}

__STATIC_FORCEINLINE uint8_t __LDRBT(volatile uint8_t *ptr)
{
        uint32_t result;

        __ASM volatile ("ldrbt %0, %1" : "=r" (result) : "Q" (*ptr) );
        return ((uint8_t) result);    /* Add explicit type cast here */
}

__STATIC_FORCEINLINE uint16_t __LDRHT(volatile uint16_t *ptr)
{
        uint32_t result;

        __ASM volatile ("ldrht %0, %1" : "=r" (result) : "Q" (*ptr) );
        return ((uint16_t) result);    /* Add explicit type cast here */
}

__STATIC_FORCEINLINE uint32_t __LDRT(volatile uint32_t *ptr)
{
        uint32_t result;

        __ASM volatile ("ldrt %0, %1" : "=r" (result) : "Q" (*ptr) );
        return(result);
}

__STATIC_FORCEINLINE void __STRBT(uint8_t value, volatile uint8_t *ptr)
{
        __ASM volatile ("strbt %1, %0" : "=Q" (*ptr) : "r" ((uint32_t)value) );
}

__STATIC_FORCEINLINE void __STRHT(uint16_t value, volatile uint16_t *ptr)
{
        __ASM volatile ("strht %1, %0" : "=Q" (*ptr) : "r" ((uint32_t)value) );
}

__STATIC_FORCEINLINE void __STRT(uint32_t value, volatile uint32_t *ptr)
{
        __ASM volatile ("strt %1, %0" : "=Q" (*ptr) : "r" (value) );
}

#else  /* ((defined (__ARM_ARCH_7M__      ) && (__ARM_ARCH_7M__      == 1)) || \
           (defined (__ARM_ARCH_7EM__     ) && (__ARM_ARCH_7EM__     == 1)) || \
           (defined (__ARM_ARCH_8M_MAIN__ ) && (__ARM_ARCH_8M_MAIN__ == 1))    ) */

__STATIC_FORCEINLINE int32_t __SSAT(int32_t val, uint32_t sat)
{
        if ((sat >= 1U) && (sat <= 32U))
        {
                const int32_t max = (int32_t)((1U << (sat - 1U)) - 1U);
                const int32_t min = -1 - max ;
                if (val > max)
                {
                        return max;
                }
                else if (val < min)
                {
                        return min;
                }
        }
        return val;
}

__STATIC_FORCEINLINE uint32_t __USAT(int32_t val, uint32_t sat)
{
        if (sat <= 31U)
        {
                const uint32_t max = ((1U << sat) - 1U);
                if (val > (int32_t)max)
                {
                        return max;
                }
                else if (val < 0)
                {
                        return 0U;
                }
        }
        return (uint32_t)val;
}

#endif /* ((defined (__ARM_ARCH_7M__      ) && (__ARM_ARCH_7M__      == 1)) || \
           (defined (__ARM_ARCH_7EM__     ) && (__ARM_ARCH_7EM__     == 1)) || \
           (defined (__ARM_ARCH_8M_MAIN__ ) && (__ARM_ARCH_8M_MAIN__ == 1))    ) */

#if ((defined (__ARM_ARCH_8M_MAIN__ ) && (__ARM_ARCH_8M_MAIN__ == 1)) || \
     (defined (__ARM_ARCH_8M_BASE__ ) && (__ARM_ARCH_8M_BASE__ == 1))    )

__STATIC_FORCEINLINE uint8_t __LDAB(volatile uint8_t *ptr)
{
        uint32_t result;

        __ASM volatile ("ldab %0, %1" : "=r" (result) : "Q" (*ptr) );
        return ((uint8_t) result);
}

__STATIC_FORCEINLINE uint16_t __LDAH(volatile uint16_t *ptr)
{
        uint32_t result;

        __ASM volatile ("ldah %0, %1" : "=r" (result) : "Q" (*ptr) );
        return ((uint16_t) result);
}

__STATIC_FORCEINLINE uint32_t __LDA(volatile uint32_t *ptr)
{
        uint32_t result;

        __ASM volatile ("lda %0, %1" : "=r" (result) : "Q" (*ptr) );
        return(result);
}

__STATIC_FORCEINLINE void __STLB(uint8_t value, volatile uint8_t *ptr)
{
        __ASM volatile ("stlb %1, %0" : "=Q" (*ptr) : "r" ((uint32_t)value) );
}

__STATIC_FORCEINLINE void __STLH(uint16_t value, volatile uint16_t *ptr)
{
        __ASM volatile ("stlh %1, %0" : "=Q" (*ptr) : "r" ((uint32_t)value) );
}

__STATIC_FORCEINLINE void __STL(uint32_t value, volatile uint32_t *ptr)
{
        __ASM volatile ("stl %1, %0" : "=Q" (*ptr) : "r" ((uint32_t)value) );
}

#define     __LDAEXB                 (uint8_t)__builtin_arm_ldaex

#define     __LDAEXH                 (uint16_t)__builtin_arm_ldaex

#define     __LDAEX                  (uint32_t)__builtin_arm_ldaex

#define     __STLEXB                 (uint32_t)__builtin_arm_stlex

#define     __STLEXH                 (uint32_t)__builtin_arm_stlex

#define     __STLEX                  (uint32_t)__builtin_arm_stlex

#endif /* ((defined (__ARM_ARCH_8M_MAIN__ ) && (__ARM_ARCH_8M_MAIN__ == 1)) || \
           (defined (__ARM_ARCH_8M_BASE__ ) && (__ARM_ARCH_8M_BASE__ == 1))    ) */

  /* end of group CMSIS_Core_InstructionInterface */

/* ###################  Compiler specific Intrinsics  ########################### */

#if (defined (__ARM_FEATURE_DSP) && (__ARM_FEATURE_DSP == 1))

__STATIC_FORCEINLINE uint32_t __SADD8(uint32_t op1, uint32_t op2)
{
        uint32_t result;

        __ASM volatile ("sadd8 %0, %1, %2" : "=r" (result) : "r" (op1), "r" (op2) );
        return(result);
}

__STATIC_FORCEINLINE uint32_t __QADD8(uint32_t op1, uint32_t op2)
{
        uint32_t result;

        __ASM volatile ("qadd8 %0, %1, %2" : "=r" (result) : "r" (op1), "r" (op2) );
        return(result);
}

__STATIC_FORCEINLINE uint32_t __SHADD8(uint32_t op1, uint32_t op2)
{
        uint32_t result;

        __ASM volatile ("shadd8 %0, %1, %2" : "=r" (result) : "r" (op1), "r" (op2) );
        return(result);
}

__STATIC_FORCEINLINE uint32_t __UADD8(uint32_t op1, uint32_t op2)
{
        uint32_t result;

        __ASM volatile ("uadd8 %0, %1, %2" : "=r" (result) : "r" (op1), "r" (op2) );
        return(result);
}

__STATIC_FORCEINLINE uint32_t __UQADD8(uint32_t op1, uint32_t op2)
{
        uint32_t result;

        __ASM volatile ("uqadd8 %0, %1, %2" : "=r" (result) : "r" (op1), "r" (op2) );
        return(result);
}

__STATIC_FORCEINLINE uint32_t __UHADD8(uint32_t op1, uint32_t op2)
{
        uint32_t result;

        __ASM volatile ("uhadd8 %0, %1, %2" : "=r" (result) : "r" (op1), "r" (op2) );
        return(result);
}

__STATIC_FORCEINLINE uint32_t __SSUB8(uint32_t op1, uint32_t op2)
{
        uint32_t result;

        __ASM volatile ("ssub8 %0, %1, %2" : "=r" (result) : "r" (op1), "r" (op2) );
        return(result);
}

__STATIC_FORCEINLINE uint32_t __QSUB8(uint32_t op1, uint32_t op2)
{
        uint32_t result;

        __ASM volatile ("qsub8 %0, %1, %2" : "=r" (result) : "r" (op1), "r" (op2) );
        return(result);
}

__STATIC_FORCEINLINE uint32_t __SHSUB8(uint32_t op1, uint32_t op2)
{
        uint32_t result;

        __ASM volatile ("shsub8 %0, %1, %2" : "=r" (result) : "r" (op1), "r" (op2) );
        return(result);
}

__STATIC_FORCEINLINE uint32_t __USUB8(uint32_t op1, uint32_t op2)
{
        uint32_t result;

        __ASM volatile ("usub8 %0, %1, %2" : "=r" (result) : "r" (op1), "r" (op2) );
        return(result);
}

__STATIC_FORCEINLINE uint32_t __UQSUB8(uint32_t op1, uint32_t op2)
{
        uint32_t result;

        __ASM volatile ("uqsub8 %0, %1, %2" : "=r" (result) : "r" (op1), "r" (op2) );
        return(result);
}

__STATIC_FORCEINLINE uint32_t __UHSUB8(uint32_t op1, uint32_t op2)
{
        uint32_t result;

        __ASM volatile ("uhsub8 %0, %1, %2" : "=r" (result) : "r" (op1), "r" (op2) );
        return(result);
}

__STATIC_FORCEINLINE uint32_t __SADD16(uint32_t op1, uint32_t op2)
{
        uint32_t result;

        __ASM volatile ("sadd16 %0, %1, %2" : "=r" (result) : "r" (op1), "r" (op2) );
        return(result);
}

__STATIC_FORCEINLINE uint32_t __QADD16(uint32_t op1, uint32_t op2)
{
        uint32_t result;

        __ASM volatile ("qadd16 %0, %1, %2" : "=r" (result) : "r" (op1), "r" (op2) );
        return(result);
}

__STATIC_FORCEINLINE uint32_t __SHADD16(uint32_t op1, uint32_t op2)
{
        uint32_t result;

        __ASM volatile ("shadd16 %0, %1, %2" : "=r" (result) : "r" (op1), "r" (op2) );
        return(result);
}

__STATIC_FORCEINLINE uint32_t __UADD16(uint32_t op1, uint32_t op2)
{
        uint32_t result;

        __ASM volatile ("uadd16 %0, %1, %2" : "=r" (result) : "r" (op1), "r" (op2) );
        return(result);
}

__STATIC_FORCEINLINE uint32_t __UQADD16(uint32_t op1, uint32_t op2)
{
        uint32_t result;

        __ASM volatile ("uqadd16 %0, %1, %2" : "=r" (result) : "r" (op1), "r" (op2) );
        return(result);
}

__STATIC_FORCEINLINE uint32_t __UHADD16(uint32_t op1, uint32_t op2)
{
        uint32_t result;

        __ASM volatile ("uhadd16 %0, %1, %2" : "=r" (result) : "r" (op1), "r" (op2) );
        return(result);
}

__STATIC_FORCEINLINE uint32_t __SSUB16(uint32_t op1, uint32_t op2)
{
        uint32_t result;

        __ASM volatile ("ssub16 %0, %1, %2" : "=r" (result) : "r" (op1), "r" (op2) );
        return(result);
}

__STATIC_FORCEINLINE uint32_t __QSUB16(uint32_t op1, uint32_t op2)
{
        uint32_t result;

        __ASM volatile ("qsub16 %0, %1, %2" : "=r" (result) : "r" (op1), "r" (op2) );
        return(result);
}

__STATIC_FORCEINLINE uint32_t __SHSUB16(uint32_t op1, uint32_t op2)
{
        uint32_t result;

        __ASM volatile ("shsub16 %0, %1, %2" : "=r" (result) : "r" (op1), "r" (op2) );
        return(result);
}

__STATIC_FORCEINLINE uint32_t __USUB16(uint32_t op1, uint32_t op2)
{
        uint32_t result;

        __ASM volatile ("usub16 %0, %1, %2" : "=r" (result) : "r" (op1), "r" (op2) );
        return(result);
}

__STATIC_FORCEINLINE uint32_t __UQSUB16(uint32_t op1, uint32_t op2)
{
        uint32_t result;

        __ASM volatile ("uqsub16 %0, %1, %2" : "=r" (result) : "r" (op1), "r" (op2) );
        return(result);
}

__STATIC_FORCEINLINE uint32_t __UHSUB16(uint32_t op1, uint32_t op2)
{
        uint32_t result;

        __ASM volatile ("uhsub16 %0, %1, %2" : "=r" (result) : "r" (op1), "r" (op2) );
        return(result);
}

__STATIC_FORCEINLINE uint32_t __SASX(uint32_t op1, uint32_t op2)
{
        uint32_t result;

        __ASM volatile ("sasx %0, %1, %2" : "=r" (result) : "r" (op1), "r" (op2) );
        return(result);
}

__STATIC_FORCEINLINE uint32_t __QASX(uint32_t op1, uint32_t op2)
{
        uint32_t result;

        __ASM volatile ("qasx %0, %1, %2" : "=r" (result) : "r" (op1), "r" (op2) );
        return(result);
}

__STATIC_FORCEINLINE uint32_t __SHASX(uint32_t op1, uint32_t op2)
{
        uint32_t result;

        __ASM volatile ("shasx %0, %1, %2" : "=r" (result) : "r" (op1), "r" (op2) );
        return(result);
}

__STATIC_FORCEINLINE uint32_t __UASX(uint32_t op1, uint32_t op2)
{
        uint32_t result;

        __ASM volatile ("uasx %0, %1, %2" : "=r" (result) : "r" (op1), "r" (op2) );
        return(result);
}

__STATIC_FORCEINLINE uint32_t __UQASX(uint32_t op1, uint32_t op2)
{
        uint32_t result;

        __ASM volatile ("uqasx %0, %1, %2" : "=r" (result) : "r" (op1), "r" (op2) );
        return(result);
}

__STATIC_FORCEINLINE uint32_t __UHASX(uint32_t op1, uint32_t op2)
{
        uint32_t result;

        __ASM volatile ("uhasx %0, %1, %2" : "=r" (result) : "r" (op1), "r" (op2) );
        return(result);
}

__STATIC_FORCEINLINE uint32_t __SSAX(uint32_t op1, uint32_t op2)
{
        uint32_t result;

        __ASM volatile ("ssax %0, %1, %2" : "=r" (result) : "r" (op1), "r" (op2) );
        return(result);
}

__STATIC_FORCEINLINE uint32_t __QSAX(uint32_t op1, uint32_t op2)
{
        uint32_t result;

        __ASM volatile ("qsax %0, %1, %2" : "=r" (result) : "r" (op1), "r" (op2) );
        return(result);
}

__STATIC_FORCEINLINE uint32_t __SHSAX(uint32_t op1, uint32_t op2)
{
        uint32_t result;

        __ASM volatile ("shsax %0, %1, %2" : "=r" (result) : "r" (op1), "r" (op2) );
        return(result);
}

__STATIC_FORCEINLINE uint32_t __USAX(uint32_t op1, uint32_t op2)
{
        uint32_t result;

        __ASM volatile ("usax %0, %1, %2" : "=r" (result) : "r" (op1), "r" (op2) );
        return(result);
}

__STATIC_FORCEINLINE uint32_t __UQSAX(uint32_t op1, uint32_t op2)
{
        uint32_t result;

        __ASM volatile ("uqsax %0, %1, %2" : "=r" (result) : "r" (op1), "r" (op2) );
        return(result);
}

__STATIC_FORCEINLINE uint32_t __UHSAX(uint32_t op1, uint32_t op2)
{
        uint32_t result;

        __ASM volatile ("uhsax %0, %1, %2" : "=r" (result) : "r" (op1), "r" (op2) );
        return(result);
}

__STATIC_FORCEINLINE uint32_t __USAD8(uint32_t op1, uint32_t op2)
{
        uint32_t result;

        __ASM volatile ("usad8 %0, %1, %2" : "=r" (result) : "r" (op1), "r" (op2) );
        return(result);
}

__STATIC_FORCEINLINE uint32_t __USADA8(uint32_t op1, uint32_t op2, uint32_t op3)
{
        uint32_t result;

        __ASM volatile ("usada8 %0, %1, %2, %3" : "=r" (result) : "r" (op1), "r" (op2), "r" (op3) );
        return(result);
}

#define __SSAT16(ARG1,ARG2) \
({                          \
        int32_t __RES, __ARG1 = (ARG1); \
        __ASM ("ssat16 %0, %1, %2" : "=r" (__RES) :  "I" (ARG2), "r" (__ARG1) ); \
        __RES; \
 })

#define __USAT16(ARG1,ARG2) \
({                          \
        uint32_t __RES, __ARG1 = (ARG1); \
        __ASM ("usat16 %0, %1, %2" : "=r" (__RES) :  "I" (ARG2), "r" (__ARG1) ); \
        __RES; \
 })

__STATIC_FORCEINLINE uint32_t __UXTB16(uint32_t op1)
{
        uint32_t result;

        __ASM volatile ("uxtb16 %0, %1" : "=r" (result) : "r" (op1));
        return(result);
}

__STATIC_FORCEINLINE uint32_t __UXTAB16(uint32_t op1, uint32_t op2)
{
        uint32_t result;

        __ASM volatile ("uxtab16 %0, %1, %2" : "=r" (result) : "r" (op1), "r" (op2) );
        return(result);
}

__STATIC_FORCEINLINE uint32_t __SXTB16(uint32_t op1)
{
        uint32_t result;

        __ASM volatile ("sxtb16 %0, %1" : "=r" (result) : "r" (op1));
        return(result);
}

__STATIC_FORCEINLINE uint32_t __SXTAB16(uint32_t op1, uint32_t op2)
{
        uint32_t result;

        __ASM volatile ("sxtab16 %0, %1, %2" : "=r" (result) : "r" (op1), "r" (op2) );
        return(result);
}

__STATIC_FORCEINLINE uint32_t __SMUAD  (uint32_t op1, uint32_t op2)
{
        uint32_t result;

        __ASM volatile ("smuad %0, %1, %2" : "=r" (result) : "r" (op1), "r" (op2) );
        return(result);
}

__STATIC_FORCEINLINE uint32_t __SMUADX (uint32_t op1, uint32_t op2)
{
        uint32_t result;

        __ASM volatile ("smuadx %0, %1, %2" : "=r" (result) : "r" (op1), "r" (op2) );
        return(result);
}

__STATIC_FORCEINLINE uint32_t __SMLAD (uint32_t op1, uint32_t op2, uint32_t op3)
{
        uint32_t result;

        __ASM volatile ("smlad %0, %1, %2, %3" : "=r" (result) : "r" (op1), "r" (op2), "r" (op3) );
        return(result);
}

__STATIC_FORCEINLINE uint32_t __SMLADX (uint32_t op1, uint32_t op2, uint32_t op3)
{
        uint32_t result;

        __ASM volatile ("smladx %0, %1, %2, %3" : "=r" (result) : "r" (op1), "r" (op2), "r" (op3) );
        return(result);
}

__STATIC_FORCEINLINE uint64_t __SMLALD (uint32_t op1, uint32_t op2, uint64_t acc)
{
        union llreg_u{
                uint32_t w32[2];
                uint64_t w64;
        } llr;
  llr.w64 = acc;

#ifndef __ARMEB__   /* Little endian */
        __ASM volatile ("smlald %0, %1, %2, %3" : "=r" (llr.w32[0]), "=r" (llr.w32[1]): "r" (op1), "r" (op2) , "0" (llr.w32[0]), "1" (llr.w32[1]) );
#else               /* Big endian */
        __ASM volatile ("smlald %0, %1, %2, %3" : "=r" (llr.w32[1]), "=r" (llr.w32[0]): "r" (op1), "r" (op2) , "0" (llr.w32[1]), "1" (llr.w32[0]) );
#endif

        return(llr.w64);
}

__STATIC_FORCEINLINE uint64_t __SMLALDX (uint32_t op1, uint32_t op2, uint64_t acc)
{
        union llreg_u{
                uint32_t w32[2];
                uint64_t w64;
        } llr;
  llr.w64 = acc;

#ifndef __ARMEB__   /* Little endian */
        __ASM volatile ("smlaldx %0, %1, %2, %3" : "=r" (llr.w32[0]), "=r" (llr.w32[1]): "r" (op1), "r" (op2) , "0" (llr.w32[0]), "1" (llr.w32[1]) );
#else               /* Big endian */
        __ASM volatile ("smlaldx %0, %1, %2, %3" : "=r" (llr.w32[1]), "=r" (llr.w32[0]): "r" (op1), "r" (op2) , "0" (llr.w32[1]), "1" (llr.w32[0]) );
#endif

        return(llr.w64);
}

__STATIC_FORCEINLINE uint32_t __SMUSD  (uint32_t op1, uint32_t op2)
{
        uint32_t result;

        __ASM volatile ("smusd %0, %1, %2" : "=r" (result) : "r" (op1), "r" (op2) );
        return(result);
}

__STATIC_FORCEINLINE uint32_t __SMUSDX (uint32_t op1, uint32_t op2)
{
        uint32_t result;

        __ASM volatile ("smusdx %0, %1, %2" : "=r" (result) : "r" (op1), "r" (op2) );
        return(result);
}

__STATIC_FORCEINLINE uint32_t __SMLSD (uint32_t op1, uint32_t op2, uint32_t op3)
{
        uint32_t result;

        __ASM volatile ("smlsd %0, %1, %2, %3" : "=r" (result) : "r" (op1), "r" (op2), "r" (op3) );
        return(result);
}

__STATIC_FORCEINLINE uint32_t __SMLSDX (uint32_t op1, uint32_t op2, uint32_t op3)
{
        uint32_t result;

        __ASM volatile ("smlsdx %0, %1, %2, %3" : "=r" (result) : "r" (op1), "r" (op2), "r" (op3) );
        return(result);
}

__STATIC_FORCEINLINE uint64_t __SMLSLD (uint32_t op1, uint32_t op2, uint64_t acc)
{
        union llreg_u{
                uint32_t w32[2];
                uint64_t w64;
        } llr;
  llr.w64 = acc;

#ifndef __ARMEB__   /* Little endian */
        __ASM volatile ("smlsld %0, %1, %2, %3" : "=r" (llr.w32[0]), "=r" (llr.w32[1]): "r" (op1), "r" (op2) , "0" (llr.w32[0]), "1" (llr.w32[1]) );
#else               /* Big endian */
        __ASM volatile ("smlsld %0, %1, %2, %3" : "=r" (llr.w32[1]), "=r" (llr.w32[0]): "r" (op1), "r" (op2) , "0" (llr.w32[1]), "1" (llr.w32[0]) );
#endif

        return(llr.w64);
}

__STATIC_FORCEINLINE uint64_t __SMLSLDX (uint32_t op1, uint32_t op2, uint64_t acc)
{
        union llreg_u{
                uint32_t w32[2];
                uint64_t w64;
        } llr;
  llr.w64 = acc;

#ifndef __ARMEB__   /* Little endian */
        __ASM volatile ("smlsldx %0, %1, %2, %3" : "=r" (llr.w32[0]), "=r" (llr.w32[1]): "r" (op1), "r" (op2) , "0" (llr.w32[0]), "1" (llr.w32[1]) );
#else               /* Big endian */
        __ASM volatile ("smlsldx %0, %1, %2, %3" : "=r" (llr.w32[1]), "=r" (llr.w32[0]): "r" (op1), "r" (op2) , "0" (llr.w32[1]), "1" (llr.w32[0]) );
#endif

        return(llr.w64);
}

__STATIC_FORCEINLINE uint32_t __SEL  (uint32_t op1, uint32_t op2)
{
        uint32_t result;

        __ASM volatile ("sel %0, %1, %2" : "=r" (result) : "r" (op1), "r" (op2) );
        return(result);
}

__STATIC_FORCEINLINE  int32_t __QADD( int32_t op1,  int32_t op2)
{
        int32_t result;

        __ASM volatile ("qadd %0, %1, %2" : "=r" (result) : "r" (op1), "r" (op2) );
        return(result);
}

__STATIC_FORCEINLINE  int32_t __QSUB( int32_t op1,  int32_t op2)
{
        int32_t result;

        __ASM volatile ("qsub %0, %1, %2" : "=r" (result) : "r" (op1), "r" (op2) );
        return(result);
}

#define __PKHBT(ARG1,ARG2,ARG3)          ( ((((uint32_t)(ARG1))          ) & 0x0000FFFFUL) |  \
                                           ((((uint32_t)(ARG2)) << (ARG3)) & 0xFFFF0000UL)  )

#define __PKHTB(ARG1,ARG2,ARG3)          ( ((((uint32_t)(ARG1))          ) & 0xFFFF0000UL) |  \
                                           ((((uint32_t)(ARG2)) >> (ARG3)) & 0x0000FFFFUL)  )

__STATIC_FORCEINLINE int32_t __SMMLA (int32_t op1, int32_t op2, int32_t op3)
{
        int32_t result;

        __ASM volatile ("smmla %0, %1, %2, %3" : "=r" (result): "r"  (op1), "r" (op2), "r" (op3) );
        return(result);
}

#endif /* (__ARM_FEATURE_DSP == 1) */

#endif /* __CMSIS_ARMCLANG_H */

  /*
 * Arm Compiler above 6.10.1 (armclang)
 */
#elif defined (__ARMCC_VERSION) && (__ARMCC_VERSION >= 6100100)
/**************************************************************************/

/*
 * Copyright (c) 2009-2019 Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Licensed under the Apache License, Version 2.0 (the License); you may
 * not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an AS IS BASIS, WITHOUT
 * WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

/*lint -esym(9058, IRQn)*/ /* disable MISRA 2012 Rule 2.4 for IRQn */

#ifndef __CMSIS_ARMCLANG_H
#define __CMSIS_ARMCLANG_H

#pragma clang system_header   /* treat file as system include file */

#ifndef __ARM_COMPAT_H
#include <arm_compat.h>    /* Compatibility header for Arm Compiler 5 intrinsics */
#endif

/* CMSIS compiler specific defines */
#ifndef   __ASM
        #define __ASM                                  __asm
#endif
#ifndef   __INLINE
        #define __INLINE                               __inline
#endif
#ifndef   __STATIC_INLINE
        #define __STATIC_INLINE                        static __inline
#endif
#ifndef   __STATIC_FORCEINLINE
        #define __STATIC_FORCEINLINE                   __attribute__((always_inline)) static __inline
#endif
#ifndef   __NO_RETURN
        #define __NO_RETURN                            __attribute__((__noreturn__))
#endif
#ifndef   __USED
        #define __USED                                 __attribute__((used))
#endif
#ifndef   __WEAK
        #define __WEAK                                 __attribute__((weak))
#endif
#ifndef   __PACKED
        #define __PACKED                               __attribute__((packed, aligned(1)))
#endif
#ifndef   __PACKED_STRUCT
        #define __PACKED_STRUCT                        struct __attribute__((packed, aligned(1)))
#endif
#ifndef   __PACKED_UNION
        #define __PACKED_UNION                         union __attribute__((packed, aligned(1)))
#endif
#ifndef   __UNALIGNED_UINT32        /* deprecated */
        #pragma clang diagnostic push
        #pragma clang diagnostic ignored "-Wpacked"
/*lint -esym(9058, T_UINT32)*/ /* disable MISRA 2012 Rule 2.4 for T_UINT32 */
        struct __attribute__((packed)) T_UINT32 { uint32_t v; };
        #pragma clang diagnostic pop
        #define __UNALIGNED_UINT32(x)                  (((struct T_UINT32 *)(x))->v)
#endif
#ifndef   __UNALIGNED_UINT16_WRITE
        #pragma clang diagnostic push
        #pragma clang diagnostic ignored "-Wpacked"
/*lint -esym(9058, T_UINT16_WRITE)*/ /* disable MISRA 2012 Rule 2.4 for T_UINT16_WRITE */
        __PACKED_STRUCT T_UINT16_WRITE { uint16_t v; };
        #pragma clang diagnostic pop
        #define __UNALIGNED_UINT16_WRITE(addr, val)    (void)((((struct T_UINT16_WRITE *)(void *)(addr))->v) = (val))
#endif
#ifndef   __UNALIGNED_UINT16_READ
        #pragma clang diagnostic push
        #pragma clang diagnostic ignored "-Wpacked"
/*lint -esym(9058, T_UINT16_READ)*/ /* disable MISRA 2012 Rule 2.4 for T_UINT16_READ */
        __PACKED_STRUCT T_UINT16_READ { uint16_t v; };
        #pragma clang diagnostic pop
        #define __UNALIGNED_UINT16_READ(addr)          (((const struct T_UINT16_READ *)(const void *)(addr))->v)
#endif
#ifndef   __UNALIGNED_UINT32_WRITE
        #pragma clang diagnostic push
        #pragma clang diagnostic ignored "-Wpacked"
/*lint -esym(9058, T_UINT32_WRITE)*/ /* disable MISRA 2012 Rule 2.4 for T_UINT32_WRITE */
        __PACKED_STRUCT T_UINT32_WRITE { uint32_t v; };
        #pragma clang diagnostic pop
        #define __UNALIGNED_UINT32_WRITE(addr, val)    (void)((((struct T_UINT32_WRITE *)(void *)(addr))->v) = (val))
#endif
#ifndef   __UNALIGNED_UINT32_READ
        #pragma clang diagnostic push
        #pragma clang diagnostic ignored "-Wpacked"
/*lint -esym(9058, T_UINT32_READ)*/ /* disable MISRA 2012 Rule 2.4 for T_UINT32_READ */
        __PACKED_STRUCT T_UINT32_READ { uint32_t v; };
        #pragma clang diagnostic pop
        #define __UNALIGNED_UINT32_READ(addr)          (((const struct T_UINT32_READ *)(const void *)(addr))->v)
#endif
#ifndef   __ALIGNED
        #define __ALIGNED(x)                           __attribute__((aligned(x)))
#endif
#ifndef   __RESTRICT
        #define __RESTRICT                             __restrict
#endif
#ifndef   __COMPILER_BARRIER
        #define __COMPILER_BARRIER()                   __ASM volatile("":::"memory")
#endif

/* #########################  Startup and Lowlevel Init  ######################## */

#ifndef __PROGRAM_START
#define __PROGRAM_START           __main
#endif

#ifndef __INITIAL_SP
#define __INITIAL_SP              Image$$ARM_LIB_STACK$$ZI$$Limit
#endif

#ifndef __STACK_LIMIT
#define __STACK_LIMIT             Image$$ARM_LIB_STACK$$ZI$$Base
#endif

#ifndef __VECTOR_TABLE
#define __VECTOR_TABLE            __Vectors
#endif

#ifndef __VECTOR_TABLE_ATTRIBUTE
#define __VECTOR_TABLE_ATTRIBUTE  __attribute((used, section("RESET")))
#endif

/* ###########################  Core Function Access  ########################### */

/* intrinsic void __enable_irq();  see arm_compat.h */

/* intrinsic void __disable_irq();  see arm_compat.h */

__STATIC_FORCEINLINE uint32_t __get_CONTROL(void)
{
        uint32_t result;

        __ASM volatile ("MRS %0, control" : "=r" (result) );
        return(result);
}

#if (defined (__ARM_FEATURE_CMSE ) && (__ARM_FEATURE_CMSE == 3))

__STATIC_FORCEINLINE uint32_t __TZ_get_CONTROL_NS(void)
{
        uint32_t result;

        __ASM volatile ("MRS %0, control_ns" : "=r" (result) );
        return(result);
}
#endif

__STATIC_FORCEINLINE void __set_CONTROL(uint32_t control)
{
        __ASM volatile ("MSR control, %0" : : "r" (control) : "memory");
}

#if (defined (__ARM_FEATURE_CMSE ) && (__ARM_FEATURE_CMSE == 3))

__STATIC_FORCEINLINE void __TZ_set_CONTROL_NS(uint32_t control)
{
        __ASM volatile ("MSR control_ns, %0" : : "r" (control) : "memory");
}
#endif

__STATIC_FORCEINLINE uint32_t __get_IPSR(void)
{
        uint32_t result;

        __ASM volatile ("MRS %0, ipsr" : "=r" (result) );
        return(result);
}

__STATIC_FORCEINLINE uint32_t __get_APSR(void)
{
        uint32_t result;

        __ASM volatile ("MRS %0, apsr" : "=r" (result) );
        return(result);
}

__STATIC_FORCEINLINE uint32_t __get_xPSR(void)
{
        uint32_t result;

        __ASM volatile ("MRS %0, xpsr" : "=r" (result) );
        return(result);
}

__STATIC_FORCEINLINE uint32_t __get_PSP(void)
{
        uint32_t result;

        __ASM volatile ("MRS %0, psp"  : "=r" (result) );
        return(result);
}

#if (defined (__ARM_FEATURE_CMSE ) && (__ARM_FEATURE_CMSE == 3))

__STATIC_FORCEINLINE uint32_t __TZ_get_PSP_NS(void)
{
        uint32_t result;

        __ASM volatile ("MRS %0, psp_ns"  : "=r" (result) );
        return(result);
}
#endif

__STATIC_FORCEINLINE void __set_PSP(uint32_t topOfProcStack)
{
        __ASM volatile ("MSR psp, %0" : : "r" (topOfProcStack) : );
}

#if (defined (__ARM_FEATURE_CMSE ) && (__ARM_FEATURE_CMSE == 3))

__STATIC_FORCEINLINE void __TZ_set_PSP_NS(uint32_t topOfProcStack)
{
        __ASM volatile ("MSR psp_ns, %0" : : "r" (topOfProcStack) : );
}
#endif

__STATIC_FORCEINLINE uint32_t __get_MSP(void)
{
        uint32_t result;

        __ASM volatile ("MRS %0, msp" : "=r" (result) );
        return(result);
}

#if (defined (__ARM_FEATURE_CMSE ) && (__ARM_FEATURE_CMSE == 3))

__STATIC_FORCEINLINE uint32_t __TZ_get_MSP_NS(void)
{
        uint32_t result;

        __ASM volatile ("MRS %0, msp_ns" : "=r" (result) );
        return(result);
}
#endif

__STATIC_FORCEINLINE void __set_MSP(uint32_t topOfMainStack)
{
        __ASM volatile ("MSR msp, %0" : : "r" (topOfMainStack) : );
}

#if (defined (__ARM_FEATURE_CMSE ) && (__ARM_FEATURE_CMSE == 3))

__STATIC_FORCEINLINE void __TZ_set_MSP_NS(uint32_t topOfMainStack)
{
        __ASM volatile ("MSR msp_ns, %0" : : "r" (topOfMainStack) : );
}
#endif

#if (defined (__ARM_FEATURE_CMSE ) && (__ARM_FEATURE_CMSE == 3))

__STATIC_FORCEINLINE uint32_t __TZ_get_SP_NS(void)
{
        uint32_t result;

        __ASM volatile ("MRS %0, sp_ns" : "=r" (result) );
        return(result);
}

__STATIC_FORCEINLINE void __TZ_set_SP_NS(uint32_t topOfStack)
{
        __ASM volatile ("MSR sp_ns, %0" : : "r" (topOfStack) : );
}
#endif

__STATIC_FORCEINLINE uint32_t __get_PRIMASK(void)
{
        uint32_t result;

        __ASM volatile ("MRS %0, primask" : "=r" (result) );
        return(result);
}

#if (defined (__ARM_FEATURE_CMSE ) && (__ARM_FEATURE_CMSE == 3))

__STATIC_FORCEINLINE uint32_t __TZ_get_PRIMASK_NS(void)
{
        uint32_t result;

        __ASM volatile ("MRS %0, primask_ns" : "=r" (result) );
        return(result);
}
#endif

__STATIC_FORCEINLINE void __set_PRIMASK(uint32_t priMask)
{
        __ASM volatile ("MSR primask, %0" : : "r" (priMask) : "memory");
}

#if (defined (__ARM_FEATURE_CMSE ) && (__ARM_FEATURE_CMSE == 3))

__STATIC_FORCEINLINE void __TZ_set_PRIMASK_NS(uint32_t priMask)
{
        __ASM volatile ("MSR primask_ns, %0" : : "r" (priMask) : "memory");
}
#endif

#if ((defined (__ARM_ARCH_7M__      ) && (__ARM_ARCH_7M__      == 1)) || \
     (defined (__ARM_ARCH_7EM__     ) && (__ARM_ARCH_7EM__     == 1)) || \
     (defined (__ARM_ARCH_8M_MAIN__ ) && (__ARM_ARCH_8M_MAIN__ == 1))    )

#define __enable_fault_irq                __enable_fiq   /* see arm_compat.h */

#define __disable_fault_irq               __disable_fiq   /* see arm_compat.h */

__STATIC_FORCEINLINE uint32_t __get_BASEPRI(void)
{
        uint32_t result;

        __ASM volatile ("MRS %0, basepri" : "=r" (result) );
        return(result);
}

#if (defined (__ARM_FEATURE_CMSE ) && (__ARM_FEATURE_CMSE == 3))

__STATIC_FORCEINLINE uint32_t __TZ_get_BASEPRI_NS(void)
{
        uint32_t result;

        __ASM volatile ("MRS %0, basepri_ns" : "=r" (result) );
        return(result);
}
#endif

__STATIC_FORCEINLINE void __set_BASEPRI(uint32_t basePri)
{
        __ASM volatile ("MSR basepri, %0" : : "r" (basePri) : "memory");
}

#if (defined (__ARM_FEATURE_CMSE ) && (__ARM_FEATURE_CMSE == 3))

__STATIC_FORCEINLINE void __TZ_set_BASEPRI_NS(uint32_t basePri)
{
        __ASM volatile ("MSR basepri_ns, %0" : : "r" (basePri) : "memory");
}
#endif

__STATIC_FORCEINLINE void __set_BASEPRI_MAX(uint32_t basePri)
{
        __ASM volatile ("MSR basepri_max, %0" : : "r" (basePri) : "memory");
}

__STATIC_FORCEINLINE uint32_t __get_FAULTMASK(void)
{
        uint32_t result;

        __ASM volatile ("MRS %0, faultmask" : "=r" (result) );
        return(result);
}

#if (defined (__ARM_FEATURE_CMSE ) && (__ARM_FEATURE_CMSE == 3))

__STATIC_FORCEINLINE uint32_t __TZ_get_FAULTMASK_NS(void)
{
        uint32_t result;

        __ASM volatile ("MRS %0, faultmask_ns" : "=r" (result) );
        return(result);
}
#endif

__STATIC_FORCEINLINE void __set_FAULTMASK(uint32_t faultMask)
{
        __ASM volatile ("MSR faultmask, %0" : : "r" (faultMask) : "memory");
}

#if (defined (__ARM_FEATURE_CMSE ) && (__ARM_FEATURE_CMSE == 3))

__STATIC_FORCEINLINE void __TZ_set_FAULTMASK_NS(uint32_t faultMask)
{
        __ASM volatile ("MSR faultmask_ns, %0" : : "r" (faultMask) : "memory");
}
#endif

#endif /* ((defined (__ARM_ARCH_7M__      ) && (__ARM_ARCH_7M__      == 1)) || \
           (defined (__ARM_ARCH_7EM__     ) && (__ARM_ARCH_7EM__     == 1)) || \
           (defined (__ARM_ARCH_8M_MAIN__ ) && (__ARM_ARCH_8M_MAIN__ == 1))    ) */

#if ((defined (__ARM_ARCH_8M_MAIN__ ) && (__ARM_ARCH_8M_MAIN__ == 1)) || \
     (defined (__ARM_ARCH_8M_BASE__ ) && (__ARM_ARCH_8M_BASE__ == 1))    )

__STATIC_FORCEINLINE uint32_t __get_PSPLIM(void)
{
#if (!(defined (__ARM_ARCH_8M_MAIN__ ) && (__ARM_ARCH_8M_MAIN__ == 1)) && \
    (!defined (__ARM_FEATURE_CMSE) || (__ARM_FEATURE_CMSE < 3)))
    // without main extensions, the non-secure PSPLIM is RAZ/WI
        return 0U;
#else
        uint32_t result;
        __ASM volatile ("MRS %0, psplim"  : "=r" (result) );
        return result;
#endif
}

#if (defined (__ARM_FEATURE_CMSE) && (__ARM_FEATURE_CMSE == 3))

__STATIC_FORCEINLINE uint32_t __TZ_get_PSPLIM_NS(void)
{
#if (!(defined (__ARM_ARCH_8M_MAIN__ ) && (__ARM_ARCH_8M_MAIN__ == 1)))
  // without main extensions, the non-secure PSPLIM is RAZ/WI
        return 0U;
#else
        uint32_t result;
        __ASM volatile ("MRS %0, psplim_ns"  : "=r" (result) );
        return result;
#endif
}
#endif

__STATIC_FORCEINLINE void __set_PSPLIM(uint32_t ProcStackPtrLimit)
{
#if (!(defined (__ARM_ARCH_8M_MAIN__ ) && (__ARM_ARCH_8M_MAIN__ == 1)) && \
    (!defined (__ARM_FEATURE_CMSE) || (__ARM_FEATURE_CMSE < 3)))
  // without main extensions, the non-secure PSPLIM is RAZ/WI
  (void)ProcStackPtrLimit;
#else
        __ASM volatile ("MSR psplim, %0" : : "r" (ProcStackPtrLimit));
#endif
}

#if (defined (__ARM_FEATURE_CMSE  ) && (__ARM_FEATURE_CMSE   == 3))

__STATIC_FORCEINLINE void __TZ_set_PSPLIM_NS(uint32_t ProcStackPtrLimit)
{
#if (!(defined (__ARM_ARCH_8M_MAIN__ ) && (__ARM_ARCH_8M_MAIN__ == 1)))
  // without main extensions, the non-secure PSPLIM is RAZ/WI
  (void)ProcStackPtrLimit;
#else
        __ASM volatile ("MSR psplim_ns, %0\n" : : "r" (ProcStackPtrLimit));
#endif
}
#endif

__STATIC_FORCEINLINE uint32_t __get_MSPLIM(void)
{
#if (!(defined (__ARM_ARCH_8M_MAIN__ ) && (__ARM_ARCH_8M_MAIN__ == 1)) && \
    (!defined (__ARM_FEATURE_CMSE) || (__ARM_FEATURE_CMSE < 3)))
  // without main extensions, the non-secure MSPLIM is RAZ/WI
        return 0U;
#else
        uint32_t result;
        __ASM volatile ("MRS %0, msplim" : "=r" (result) );
        return result;
#endif
}

#if (defined (__ARM_FEATURE_CMSE  ) && (__ARM_FEATURE_CMSE   == 3))

__STATIC_FORCEINLINE uint32_t __TZ_get_MSPLIM_NS(void)
{
#if (!(defined (__ARM_ARCH_8M_MAIN__ ) && (__ARM_ARCH_8M_MAIN__ == 1)))
  // without main extensions, the non-secure MSPLIM is RAZ/WI
        return 0U;
#else
        uint32_t result;
        __ASM volatile ("MRS %0, msplim_ns" : "=r" (result) );
        return result;
#endif
}
#endif

__STATIC_FORCEINLINE void __set_MSPLIM(uint32_t MainStackPtrLimit)
{
#if (!(defined (__ARM_ARCH_8M_MAIN__ ) && (__ARM_ARCH_8M_MAIN__ == 1)) && \
    (!defined (__ARM_FEATURE_CMSE) || (__ARM_FEATURE_CMSE < 3)))
  // without main extensions, the non-secure MSPLIM is RAZ/WI
  (void)MainStackPtrLimit;
#else
        __ASM volatile ("MSR msplim, %0" : : "r" (MainStackPtrLimit));
#endif
}

#if (defined (__ARM_FEATURE_CMSE  ) && (__ARM_FEATURE_CMSE   == 3))

__STATIC_FORCEINLINE void __TZ_set_MSPLIM_NS(uint32_t MainStackPtrLimit)
{
#if (!(defined (__ARM_ARCH_8M_MAIN__ ) && (__ARM_ARCH_8M_MAIN__ == 1)))
  // without main extensions, the non-secure MSPLIM is RAZ/WI
  (void)MainStackPtrLimit;
#else
        __ASM volatile ("MSR msplim_ns, %0" : : "r" (MainStackPtrLimit));
#endif
}
#endif

#endif /* ((defined (__ARM_ARCH_8M_MAIN__ ) && (__ARM_ARCH_8M_MAIN__ == 1)) || \
           (defined (__ARM_ARCH_8M_BASE__ ) && (__ARM_ARCH_8M_BASE__ == 1))    ) */

#if ((defined (__FPU_PRESENT) && (__FPU_PRESENT == 1U)) && \
     (defined (__FPU_USED   ) && (__FPU_USED    == 1U))     )
#define __get_FPSCR      (uint32_t)__builtin_arm_get_fpscr
#else
#define __get_FPSCR()      ((uint32_t)0U)
#endif

#if ((defined (__FPU_PRESENT) && (__FPU_PRESENT == 1U)) && \
     (defined (__FPU_USED   ) && (__FPU_USED    == 1U))     )
#define __set_FPSCR      __builtin_arm_set_fpscr
#else
#define __set_FPSCR(x)      ((void)(x))
#endif

/* ##########################  Core Instruction Access  ######################### */

/* Define macros for porting to both thumb1 and thumb2.
 * For thumb1, use low register (r0-r7), specified by constraint "l"
 * Otherwise, use general registers, specified by constraint "r" */
#if defined (__thumb__) && !defined (__thumb2__)
#define __CMSIS_GCC_OUT_REG(r) "=l" (r)
#define __CMSIS_GCC_RW_REG(r) "+l" (r)
#define __CMSIS_GCC_USE_REG(r) "l" (r)
#else
#define __CMSIS_GCC_OUT_REG(r) "=r" (r)
#define __CMSIS_GCC_RW_REG(r) "+r" (r)
#define __CMSIS_GCC_USE_REG(r) "r" (r)
#endif

#define __NOP          __builtin_arm_nop

#define __WFI          __builtin_arm_wfi

#define __WFE          __builtin_arm_wfe

#define __SEV          __builtin_arm_sev

#define __ISB()        __builtin_arm_isb(0xF)

#define __DSB()        __builtin_arm_dsb(0xF)

#define __DMB()        __builtin_arm_dmb(0xF)

#define __REV(value)   __builtin_bswap32(value)

#define __REV16(value) __ROR(__REV(value), 16)

#define __REVSH(value) (int16_t)__builtin_bswap16(value)

__STATIC_FORCEINLINE uint32_t __ROR(uint32_t op1, uint32_t op2)
{
  op2 %= 32U;
        if (op2 == 0U)
        {
                return op1;
        }
        return (op1 >> op2) | (op1 << (32U - op2));
}

#define __BKPT(value)     __ASM volatile ("bkpt "#value)

#define __RBIT            __builtin_arm_rbit

__STATIC_FORCEINLINE uint8_t __CLZ(uint32_t value)
{
  /* Even though __builtin_clz produces a CLZ instruction on ARM, formally
     __builtin_clz(0) is undefined behaviour, so handle this case specially.
     This guarantees ARM-compatible results if happening to compile on a non-ARM
     target, and ensures the compiler doesn't decide to activate any
     optimisations using the logic "value was passed to __builtin_clz, so it
     is non-zero".
     ARM Compiler 6.10 and possibly earlier will optimise this test away, leaving a
     single CLZ instruction.
   */
        if (value == 0U)
        {
                return 32U;
        }
        return __builtin_clz(value);
}

#if ((defined (__ARM_ARCH_7M__      ) && (__ARM_ARCH_7M__      == 1)) || \
     (defined (__ARM_ARCH_7EM__     ) && (__ARM_ARCH_7EM__     == 1)) || \
     (defined (__ARM_ARCH_8M_MAIN__ ) && (__ARM_ARCH_8M_MAIN__ == 1)) || \
     (defined (__ARM_ARCH_8M_BASE__ ) && (__ARM_ARCH_8M_BASE__ == 1))    )

#define __LDREXB        (uint8_t)__builtin_arm_ldrex

#define __LDREXH        (uint16_t)__builtin_arm_ldrex

#define __LDREXW        (uint32_t)__builtin_arm_ldrex

#define __STREXB        (uint32_t)__builtin_arm_strex

#define __STREXH        (uint32_t)__builtin_arm_strex

#define __STREXW        (uint32_t)__builtin_arm_strex

#define __CLREX             __builtin_arm_clrex

#endif /* ((defined (__ARM_ARCH_7M__      ) && (__ARM_ARCH_7M__      == 1)) || \
           (defined (__ARM_ARCH_7EM__     ) && (__ARM_ARCH_7EM__     == 1)) || \
           (defined (__ARM_ARCH_8M_MAIN__ ) && (__ARM_ARCH_8M_MAIN__ == 1)) || \
           (defined (__ARM_ARCH_8M_BASE__ ) && (__ARM_ARCH_8M_BASE__ == 1))    ) */

#if ((defined (__ARM_ARCH_7M__      ) && (__ARM_ARCH_7M__      == 1)) || \
     (defined (__ARM_ARCH_7EM__     ) && (__ARM_ARCH_7EM__     == 1)) || \
     (defined (__ARM_ARCH_8M_MAIN__ ) && (__ARM_ARCH_8M_MAIN__ == 1))    )

#define __SSAT             __builtin_arm_ssat

#define __USAT             __builtin_arm_usat

__STATIC_FORCEINLINE uint32_t __RRX(uint32_t value)
{
        uint32_t result;

        __ASM volatile ("rrx %0, %1" : __CMSIS_GCC_OUT_REG (result) : __CMSIS_GCC_USE_REG (value) );
        return(result);
}

__STATIC_FORCEINLINE uint8_t __LDRBT(volatile uint8_t *ptr)
{
        uint32_t result;

        __ASM volatile ("ldrbt %0, %1" : "=r" (result) : "Q" (*ptr) );
        return ((uint8_t) result);    /* Add explicit type cast here */
}

__STATIC_FORCEINLINE uint16_t __LDRHT(volatile uint16_t *ptr)
{
        uint32_t result;

        __ASM volatile ("ldrht %0, %1" : "=r" (result) : "Q" (*ptr) );
        return ((uint16_t) result);    /* Add explicit type cast here */
}

__STATIC_FORCEINLINE uint32_t __LDRT(volatile uint32_t *ptr)
{
        uint32_t result;

        __ASM volatile ("ldrt %0, %1" : "=r" (result) : "Q" (*ptr) );
        return(result);
}

__STATIC_FORCEINLINE void __STRBT(uint8_t value, volatile uint8_t *ptr)
{
        __ASM volatile ("strbt %1, %0" : "=Q" (*ptr) : "r" ((uint32_t)value) );
}

__STATIC_FORCEINLINE void __STRHT(uint16_t value, volatile uint16_t *ptr)
{
        __ASM volatile ("strht %1, %0" : "=Q" (*ptr) : "r" ((uint32_t)value) );
}

__STATIC_FORCEINLINE void __STRT(uint32_t value, volatile uint32_t *ptr)
{
        __ASM volatile ("strt %1, %0" : "=Q" (*ptr) : "r" (value) );
}

#else  /* ((defined (__ARM_ARCH_7M__      ) && (__ARM_ARCH_7M__      == 1)) || \
           (defined (__ARM_ARCH_7EM__     ) && (__ARM_ARCH_7EM__     == 1)) || \
           (defined (__ARM_ARCH_8M_MAIN__ ) && (__ARM_ARCH_8M_MAIN__ == 1))    ) */

__STATIC_FORCEINLINE int32_t __SSAT(int32_t val, uint32_t sat)
{
        if ((sat >= 1U) && (sat <= 32U))
        {
                const int32_t max = (int32_t)((1U << (sat - 1U)) - 1U);
                const int32_t min = -1 - max ;
                if (val > max)
                {
                        return max;
                }
                else if (val < min)
                {
                        return min;
                }
        }
        return val;
}

__STATIC_FORCEINLINE uint32_t __USAT(int32_t val, uint32_t sat)
{
        if (sat <= 31U)
        {
                const uint32_t max = ((1U << sat) - 1U);
                if (val > (int32_t)max)
                {
                        return max;
                }
                else if (val < 0)
                {
                        return 0U;
                }
        }
        return (uint32_t)val;
}

#endif /* ((defined (__ARM_ARCH_7M__      ) && (__ARM_ARCH_7M__      == 1)) || \
           (defined (__ARM_ARCH_7EM__     ) && (__ARM_ARCH_7EM__     == 1)) || \
           (defined (__ARM_ARCH_8M_MAIN__ ) && (__ARM_ARCH_8M_MAIN__ == 1))    ) */

#if ((defined (__ARM_ARCH_8M_MAIN__ ) && (__ARM_ARCH_8M_MAIN__ == 1)) || \
     (defined (__ARM_ARCH_8M_BASE__ ) && (__ARM_ARCH_8M_BASE__ == 1))    )

__STATIC_FORCEINLINE uint8_t __LDAB(volatile uint8_t *ptr)
{
        uint32_t result;

        __ASM volatile ("ldab %0, %1" : "=r" (result) : "Q" (*ptr) );
        return ((uint8_t) result);
}

__STATIC_FORCEINLINE uint16_t __LDAH(volatile uint16_t *ptr)
{
        uint32_t result;

        __ASM volatile ("ldah %0, %1" : "=r" (result) : "Q" (*ptr) );
        return ((uint16_t) result);
}

__STATIC_FORCEINLINE uint32_t __LDA(volatile uint32_t *ptr)
{
        uint32_t result;

        __ASM volatile ("lda %0, %1" : "=r" (result) : "Q" (*ptr) );
        return(result);
}

__STATIC_FORCEINLINE void __STLB(uint8_t value, volatile uint8_t *ptr)
{
        __ASM volatile ("stlb %1, %0" : "=Q" (*ptr) : "r" ((uint32_t)value) );
}

__STATIC_FORCEINLINE void __STLH(uint16_t value, volatile uint16_t *ptr)
{
        __ASM volatile ("stlh %1, %0" : "=Q" (*ptr) : "r" ((uint32_t)value) );
}

__STATIC_FORCEINLINE void __STL(uint32_t value, volatile uint32_t *ptr)
{
        __ASM volatile ("stl %1, %0" : "=Q" (*ptr) : "r" ((uint32_t)value) );
}

#define     __LDAEXB                 (uint8_t)__builtin_arm_ldaex

#define     __LDAEXH                 (uint16_t)__builtin_arm_ldaex

#define     __LDAEX                  (uint32_t)__builtin_arm_ldaex

#define     __STLEXB                 (uint32_t)__builtin_arm_stlex

#define     __STLEXH                 (uint32_t)__builtin_arm_stlex

#define     __STLEX                  (uint32_t)__builtin_arm_stlex

#endif /* ((defined (__ARM_ARCH_8M_MAIN__ ) && (__ARM_ARCH_8M_MAIN__ == 1)) || \
           (defined (__ARM_ARCH_8M_BASE__ ) && (__ARM_ARCH_8M_BASE__ == 1))    ) */

  /* end of group CMSIS_Core_InstructionInterface */

/* ###################  Compiler specific Intrinsics  ########################### */

#if (defined (__ARM_FEATURE_DSP) && (__ARM_FEATURE_DSP == 1))

#define     __SADD8                 __builtin_arm_sadd8
#define     __QADD8                 __builtin_arm_qadd8
#define     __SHADD8                __builtin_arm_shadd8
#define     __UADD8                 __builtin_arm_uadd8
#define     __UQADD8                __builtin_arm_uqadd8
#define     __UHADD8                __builtin_arm_uhadd8
#define     __SSUB8                 __builtin_arm_ssub8
#define     __QSUB8                 __builtin_arm_qsub8
#define     __SHSUB8                __builtin_arm_shsub8
#define     __USUB8                 __builtin_arm_usub8
#define     __UQSUB8                __builtin_arm_uqsub8
#define     __UHSUB8                __builtin_arm_uhsub8
#define     __SADD16                __builtin_arm_sadd16
#define     __QADD16                __builtin_arm_qadd16
#define     __SHADD16               __builtin_arm_shadd16
#define     __UADD16                __builtin_arm_uadd16
#define     __UQADD16               __builtin_arm_uqadd16
#define     __UHADD16               __builtin_arm_uhadd16
#define     __SSUB16                __builtin_arm_ssub16
#define     __QSUB16                __builtin_arm_qsub16
#define     __SHSUB16               __builtin_arm_shsub16
#define     __USUB16                __builtin_arm_usub16
#define     __UQSUB16               __builtin_arm_uqsub16
#define     __UHSUB16               __builtin_arm_uhsub16
#define     __SASX                  __builtin_arm_sasx
#define     __QASX                  __builtin_arm_qasx
#define     __SHASX                 __builtin_arm_shasx
#define     __UASX                  __builtin_arm_uasx
#define     __UQASX                 __builtin_arm_uqasx
#define     __UHASX                 __builtin_arm_uhasx
#define     __SSAX                  __builtin_arm_ssax
#define     __QSAX                  __builtin_arm_qsax
#define     __SHSAX                 __builtin_arm_shsax
#define     __USAX                  __builtin_arm_usax
#define     __UQSAX                 __builtin_arm_uqsax
#define     __UHSAX                 __builtin_arm_uhsax
#define     __USAD8                 __builtin_arm_usad8
#define     __USADA8                __builtin_arm_usada8
#define     __SSAT16                __builtin_arm_ssat16
#define     __USAT16                __builtin_arm_usat16
#define     __UXTB16                __builtin_arm_uxtb16
#define     __UXTAB16               __builtin_arm_uxtab16
#define     __SXTB16                __builtin_arm_sxtb16
#define     __SXTAB16               __builtin_arm_sxtab16
#define     __SMUAD                 __builtin_arm_smuad
#define     __SMUADX                __builtin_arm_smuadx
#define     __SMLAD                 __builtin_arm_smlad
#define     __SMLADX                __builtin_arm_smladx
#define     __SMLALD                __builtin_arm_smlald
#define     __SMLALDX               __builtin_arm_smlaldx
#define     __SMUSD                 __builtin_arm_smusd
#define     __SMUSDX                __builtin_arm_smusdx
#define     __SMLSD                 __builtin_arm_smlsd
#define     __SMLSDX                __builtin_arm_smlsdx
#define     __SMLSLD                __builtin_arm_smlsld
#define     __SMLSLDX               __builtin_arm_smlsldx
#define     __SEL                   __builtin_arm_sel
#define     __QADD                  __builtin_arm_qadd
#define     __QSUB                  __builtin_arm_qsub

#define __PKHBT(ARG1,ARG2,ARG3)          ( ((((uint32_t)(ARG1))          ) & 0x0000FFFFUL) |  \
                                           ((((uint32_t)(ARG2)) << (ARG3)) & 0xFFFF0000UL)  )

#define __PKHTB(ARG1,ARG2,ARG3)          ( ((((uint32_t)(ARG1))          ) & 0xFFFF0000UL) |  \
                                           ((((uint32_t)(ARG2)) >> (ARG3)) & 0x0000FFFFUL)  )

__STATIC_FORCEINLINE int32_t __SMMLA (int32_t op1, int32_t op2, int32_t op3)
{
        int32_t result;

        __ASM volatile ("smmla %0, %1, %2, %3" : "=r" (result): "r"  (op1), "r" (op2), "r" (op3) );
        return(result);
}

#endif /* (__ARM_FEATURE_DSP == 1) */

#endif /* __CMSIS_ARMCLANG_H */

/*
 * GNU Compiler
 */
#elif defined ( __GNUC__ )
/**************************************************************************/

/*
 * Copyright (c) 2009-2019 Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Licensed under the Apache License, Version 2.0 (the License); you may
 * not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an AS IS BASIS, WITHOUT
 * WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#ifndef __CMSIS_GCC_H
#define __CMSIS_GCC_H

/* ignore some GCC warnings */
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wsign-conversion"
#pragma GCC diagnostic ignored "-Wconversion"
#pragma GCC diagnostic ignored "-Wunused-parameter"

/* Fallback for __has_builtin */
#ifndef __has_builtin
        #define __has_builtin(x) (0)
#endif

/* CMSIS compiler specific defines */
#ifndef   __ASM
        #define __ASM                                  __asm
#endif
#ifndef   __INLINE
        #define __INLINE                               inline
#endif
#ifndef   __STATIC_INLINE
        #define __STATIC_INLINE                        static inline
#endif
#ifndef   __STATIC_FORCEINLINE
        #define __STATIC_FORCEINLINE                   __attribute__((always_inline)) static inline
#endif
#ifndef   __NO_RETURN
        #define __NO_RETURN                            __attribute__((__noreturn__))
#endif
#ifndef   __USED
        #define __USED                                 __attribute__((used))
#endif
#ifndef   __WEAK
        #define __WEAK                                 __attribute__((weak))
#endif
#ifndef   __PACKED
        #define __PACKED                               __attribute__((packed, aligned(1)))
#endif
#ifndef   __PACKED_STRUCT
        #define __PACKED_STRUCT                        struct __attribute__((packed, aligned(1)))
#endif
#ifndef   __PACKED_UNION
        #define __PACKED_UNION                         union __attribute__((packed, aligned(1)))
#endif
#ifndef   __UNALIGNED_UINT32        /* deprecated */
        #pragma GCC diagnostic push
        #pragma GCC diagnostic ignored "-Wpacked"
        #pragma GCC diagnostic ignored "-Wattributes"
        struct __attribute__((packed)) T_UINT32 { uint32_t v; };
        #pragma GCC diagnostic pop
        #define __UNALIGNED_UINT32(x)                  (((struct T_UINT32 *)(x))->v)
#endif
#ifndef   __UNALIGNED_UINT16_WRITE
        #pragma GCC diagnostic push
        #pragma GCC diagnostic ignored "-Wpacked"
        #pragma GCC diagnostic ignored "-Wattributes"
        __PACKED_STRUCT T_UINT16_WRITE { uint16_t v; };
        #pragma GCC diagnostic pop
        #define __UNALIGNED_UINT16_WRITE(addr, val)    (void)((((struct T_UINT16_WRITE *)(void *)(addr))->v) = (val))
#endif
#ifndef   __UNALIGNED_UINT16_READ
        #pragma GCC diagnostic push
        #pragma GCC diagnostic ignored "-Wpacked"
        #pragma GCC diagnostic ignored "-Wattributes"
        __PACKED_STRUCT T_UINT16_READ { uint16_t v; };
        #pragma GCC diagnostic pop
        #define __UNALIGNED_UINT16_READ(addr)          (((const struct T_UINT16_READ *)(const void *)(addr))->v)
#endif
#ifndef   __UNALIGNED_UINT32_WRITE
        #pragma GCC diagnostic push
        #pragma GCC diagnostic ignored "-Wpacked"
        #pragma GCC diagnostic ignored "-Wattributes"
        __PACKED_STRUCT T_UINT32_WRITE { uint32_t v; };
        #pragma GCC diagnostic pop
        #define __UNALIGNED_UINT32_WRITE(addr, val)    (void)((((struct T_UINT32_WRITE *)(void *)(addr))->v) = (val))
#endif
#ifndef   __UNALIGNED_UINT32_READ
        #pragma GCC diagnostic push
        #pragma GCC diagnostic ignored "-Wpacked"
        #pragma GCC diagnostic ignored "-Wattributes"
        __PACKED_STRUCT T_UINT32_READ { uint32_t v; };
        #pragma GCC diagnostic pop
        #define __UNALIGNED_UINT32_READ(addr)          (((const struct T_UINT32_READ *)(const void *)(addr))->v)
#endif
#ifndef   __ALIGNED
        #define __ALIGNED(x)                           __attribute__((aligned(x)))
#endif
#ifndef   __RESTRICT
        #define __RESTRICT                             __restrict
#endif
#ifndef   __COMPILER_BARRIER
        #define __COMPILER_BARRIER()                   __ASM volatile("":::"memory")
#endif

/* #########################  Startup and Lowlevel Init  ######################## */

#ifndef __PROGRAM_START

__STATIC_FORCEINLINE __NO_RETURN void __cmsis_start(void)
{
  extern void _start(void) __NO_RETURN;

        typedef struct {
                uint32_t const* src;
                uint32_t* dest;
                uint32_t  wlen;
        } __copy_table_t;

        typedef struct {
                uint32_t* dest;
                uint32_t  wlen;
        } __zero_table_t;

  extern const __copy_table_t __copy_table_start__;
  extern const __copy_table_t __copy_table_end__;
  extern const __zero_table_t __zero_table_start__;
  extern const __zero_table_t __zero_table_end__;

        for (__copy_table_t const* pTable = &__copy_table_start__; pTable < &__copy_table_end__; ++pTable) {
                for(uint32_t i=0u; i<pTable->wlen; ++i) {
      pTable->dest[i] = pTable->src[i];
                }
        }

        for (__zero_table_t const* pTable = &__zero_table_start__; pTable < &__zero_table_end__; ++pTable) {
                for(uint32_t i=0u; i<pTable->wlen; ++i) {
      pTable->dest[i] = 0u;
                }
        }

        _start();
}

#define __PROGRAM_START           __cmsis_start
#endif

#ifndef __INITIAL_SP
#define __INITIAL_SP              __StackTop
#endif

#ifndef __STACK_LIMIT
#define __STACK_LIMIT             __StackLimit
#endif

#ifndef __VECTOR_TABLE
#define __VECTOR_TABLE            __Vectors
#endif

#ifndef __VECTOR_TABLE_ATTRIBUTE
#define __VECTOR_TABLE_ATTRIBUTE  __attribute((used, section(".vectors")))
#endif

/* ###########################  Core Function Access  ########################### */

__STATIC_FORCEINLINE void __enable_irq(void)
{
        __ASM volatile ("cpsie i" : : : "memory");
}

__STATIC_FORCEINLINE void __disable_irq(void)
{
        __ASM volatile ("cpsid i" : : : "memory");
}

__STATIC_FORCEINLINE uint32_t __get_CONTROL(void)
{
        uint32_t result;

        __ASM volatile ("MRS %0, control" : "=r" (result) );
        return(result);
}

#if (defined (__ARM_FEATURE_CMSE ) && (__ARM_FEATURE_CMSE == 3))

__STATIC_FORCEINLINE uint32_t __TZ_get_CONTROL_NS(void)
{
        uint32_t result;

        __ASM volatile ("MRS %0, control_ns" : "=r" (result) );
        return(result);
}
#endif

__STATIC_FORCEINLINE void __set_CONTROL(uint32_t control)
{
        __ASM volatile ("MSR control, %0" : : "r" (control) : "memory");
}

#if (defined (__ARM_FEATURE_CMSE ) && (__ARM_FEATURE_CMSE == 3))

__STATIC_FORCEINLINE void __TZ_set_CONTROL_NS(uint32_t control)
{
        __ASM volatile ("MSR control_ns, %0" : : "r" (control) : "memory");
}
#endif

__STATIC_FORCEINLINE uint32_t __get_IPSR(void)
{
        uint32_t result;

        __ASM volatile ("MRS %0, ipsr" : "=r" (result) );
        return(result);
}

__STATIC_FORCEINLINE uint32_t __get_APSR(void)
{
        uint32_t result;

        __ASM volatile ("MRS %0, apsr" : "=r" (result) );
        return(result);
}

__STATIC_FORCEINLINE uint32_t __get_xPSR(void)
{
        uint32_t result;

        __ASM volatile ("MRS %0, xpsr" : "=r" (result) );
        return(result);
}

__STATIC_FORCEINLINE uint32_t __get_PSP(void)
{
        uint32_t result;

        __ASM volatile ("MRS %0, psp"  : "=r" (result) );
        return(result);
}

#if (defined (__ARM_FEATURE_CMSE ) && (__ARM_FEATURE_CMSE == 3))

__STATIC_FORCEINLINE uint32_t __TZ_get_PSP_NS(void)
{
        uint32_t result;

        __ASM volatile ("MRS %0, psp_ns"  : "=r" (result) );
        return(result);
}
#endif

__STATIC_FORCEINLINE void __set_PSP(uint32_t topOfProcStack)
{
        __ASM volatile ("MSR psp, %0" : : "r" (topOfProcStack) : );
}

#if (defined (__ARM_FEATURE_CMSE ) && (__ARM_FEATURE_CMSE == 3))

__STATIC_FORCEINLINE void __TZ_set_PSP_NS(uint32_t topOfProcStack)
{
        __ASM volatile ("MSR psp_ns, %0" : : "r" (topOfProcStack) : );
}
#endif

__STATIC_FORCEINLINE uint32_t __get_MSP(void)
{
        uint32_t result;

        __ASM volatile ("MRS %0, msp" : "=r" (result) );
        return(result);
}

#if (defined (__ARM_FEATURE_CMSE ) && (__ARM_FEATURE_CMSE == 3))

__STATIC_FORCEINLINE uint32_t __TZ_get_MSP_NS(void)
{
        uint32_t result;

        __ASM volatile ("MRS %0, msp_ns" : "=r" (result) );
        return(result);
}
#endif

__STATIC_FORCEINLINE void __set_MSP(uint32_t topOfMainStack)
{
        __ASM volatile ("MSR msp, %0" : : "r" (topOfMainStack) : );
}

#if (defined (__ARM_FEATURE_CMSE ) && (__ARM_FEATURE_CMSE == 3))

__STATIC_FORCEINLINE void __TZ_set_MSP_NS(uint32_t topOfMainStack)
{
        __ASM volatile ("MSR msp_ns, %0" : : "r" (topOfMainStack) : );
}
#endif

#if (defined (__ARM_FEATURE_CMSE ) && (__ARM_FEATURE_CMSE == 3))

__STATIC_FORCEINLINE uint32_t __TZ_get_SP_NS(void)
{
        uint32_t result;

        __ASM volatile ("MRS %0, sp_ns" : "=r" (result) );
        return(result);
}

__STATIC_FORCEINLINE void __TZ_set_SP_NS(uint32_t topOfStack)
{
        __ASM volatile ("MSR sp_ns, %0" : : "r" (topOfStack) : );
}
#endif

__STATIC_FORCEINLINE uint32_t __get_PRIMASK(void)
{
        uint32_t result;

        __ASM volatile ("MRS %0, primask" : "=r" (result) :: "memory");
        return(result);
}

#if (defined (__ARM_FEATURE_CMSE ) && (__ARM_FEATURE_CMSE == 3))

__STATIC_FORCEINLINE uint32_t __TZ_get_PRIMASK_NS(void)
{
        uint32_t result;

        __ASM volatile ("MRS %0, primask_ns" : "=r" (result) :: "memory");
        return(result);
}
#endif

__STATIC_FORCEINLINE void __set_PRIMASK(uint32_t priMask)
{
        __ASM volatile ("MSR primask, %0" : : "r" (priMask) : "memory");
}

#if (defined (__ARM_FEATURE_CMSE ) && (__ARM_FEATURE_CMSE == 3))

__STATIC_FORCEINLINE void __TZ_set_PRIMASK_NS(uint32_t priMask)
{
        __ASM volatile ("MSR primask_ns, %0" : : "r" (priMask) : "memory");
}
#endif

#if ((defined (__ARM_ARCH_7M__      ) && (__ARM_ARCH_7M__      == 1)) || \
     (defined (__ARM_ARCH_7EM__     ) && (__ARM_ARCH_7EM__     == 1)) || \
     (defined (__ARM_ARCH_8M_MAIN__ ) && (__ARM_ARCH_8M_MAIN__ == 1))    )

__STATIC_FORCEINLINE void __enable_fault_irq(void)
{
        __ASM volatile ("cpsie f" : : : "memory");
}

__STATIC_FORCEINLINE void __disable_fault_irq(void)
{
        __ASM volatile ("cpsid f" : : : "memory");
}

__STATIC_FORCEINLINE uint32_t __get_BASEPRI(void)
{
        uint32_t result;

        __ASM volatile ("MRS %0, basepri" : "=r" (result) );
        return(result);
}

#if (defined (__ARM_FEATURE_CMSE ) && (__ARM_FEATURE_CMSE == 3))

__STATIC_FORCEINLINE uint32_t __TZ_get_BASEPRI_NS(void)
{
        uint32_t result;

        __ASM volatile ("MRS %0, basepri_ns" : "=r" (result) );
        return(result);
}
#endif

__STATIC_FORCEINLINE void __set_BASEPRI(uint32_t basePri)
{
        __ASM volatile ("MSR basepri, %0" : : "r" (basePri) : "memory");
}

#if (defined (__ARM_FEATURE_CMSE ) && (__ARM_FEATURE_CMSE == 3))

__STATIC_FORCEINLINE void __TZ_set_BASEPRI_NS(uint32_t basePri)
{
        __ASM volatile ("MSR basepri_ns, %0" : : "r" (basePri) : "memory");
}
#endif

__STATIC_FORCEINLINE void __set_BASEPRI_MAX(uint32_t basePri)
{
        __ASM volatile ("MSR basepri_max, %0" : : "r" (basePri) : "memory");
}

__STATIC_FORCEINLINE uint32_t __get_FAULTMASK(void)
{
        uint32_t result;

        __ASM volatile ("MRS %0, faultmask" : "=r" (result) );
        return(result);
}

#if (defined (__ARM_FEATURE_CMSE ) && (__ARM_FEATURE_CMSE == 3))

__STATIC_FORCEINLINE uint32_t __TZ_get_FAULTMASK_NS(void)
{
        uint32_t result;

        __ASM volatile ("MRS %0, faultmask_ns" : "=r" (result) );
        return(result);
}
#endif

__STATIC_FORCEINLINE void __set_FAULTMASK(uint32_t faultMask)
{
        __ASM volatile ("MSR faultmask, %0" : : "r" (faultMask) : "memory");
}

#if (defined (__ARM_FEATURE_CMSE ) && (__ARM_FEATURE_CMSE == 3))

__STATIC_FORCEINLINE void __TZ_set_FAULTMASK_NS(uint32_t faultMask)
{
        __ASM volatile ("MSR faultmask_ns, %0" : : "r" (faultMask) : "memory");
}
#endif

#endif /* ((defined (__ARM_ARCH_7M__      ) && (__ARM_ARCH_7M__      == 1)) || \
           (defined (__ARM_ARCH_7EM__     ) && (__ARM_ARCH_7EM__     == 1)) || \
           (defined (__ARM_ARCH_8M_MAIN__ ) && (__ARM_ARCH_8M_MAIN__ == 1))    ) */

#if ((defined (__ARM_ARCH_8M_MAIN__ ) && (__ARM_ARCH_8M_MAIN__ == 1)) || \
     (defined (__ARM_ARCH_8M_BASE__ ) && (__ARM_ARCH_8M_BASE__ == 1))    )

__STATIC_FORCEINLINE uint32_t __get_PSPLIM(void)
{
#if (!(defined (__ARM_ARCH_8M_MAIN__ ) && (__ARM_ARCH_8M_MAIN__ == 1)) && \
    (!defined (__ARM_FEATURE_CMSE) || (__ARM_FEATURE_CMSE < 3)))
    // without main extensions, the non-secure PSPLIM is RAZ/WI
        return 0U;
#else
        uint32_t result;
        __ASM volatile ("MRS %0, psplim"  : "=r" (result) );
        return result;
#endif
}

#if (defined (__ARM_FEATURE_CMSE) && (__ARM_FEATURE_CMSE == 3))

__STATIC_FORCEINLINE uint32_t __TZ_get_PSPLIM_NS(void)
{
#if (!(defined (__ARM_ARCH_8M_MAIN__ ) && (__ARM_ARCH_8M_MAIN__ == 1)))
  // without main extensions, the non-secure PSPLIM is RAZ/WI
        return 0U;
#else
        uint32_t result;
        __ASM volatile ("MRS %0, psplim_ns"  : "=r" (result) );
        return result;
#endif
}
#endif

__STATIC_FORCEINLINE void __set_PSPLIM(uint32_t ProcStackPtrLimit)
{
#if (!(defined (__ARM_ARCH_8M_MAIN__ ) && (__ARM_ARCH_8M_MAIN__ == 1)) && \
    (!defined (__ARM_FEATURE_CMSE) || (__ARM_FEATURE_CMSE < 3)))
  // without main extensions, the non-secure PSPLIM is RAZ/WI
  (void)ProcStackPtrLimit;
#else
        __ASM volatile ("MSR psplim, %0" : : "r" (ProcStackPtrLimit));
#endif
}

#if (defined (__ARM_FEATURE_CMSE  ) && (__ARM_FEATURE_CMSE   == 3))

__STATIC_FORCEINLINE void __TZ_set_PSPLIM_NS(uint32_t ProcStackPtrLimit)
{
#if (!(defined (__ARM_ARCH_8M_MAIN__ ) && (__ARM_ARCH_8M_MAIN__ == 1)))
  // without main extensions, the non-secure PSPLIM is RAZ/WI
  (void)ProcStackPtrLimit;
#else
        __ASM volatile ("MSR psplim_ns, %0\n" : : "r" (ProcStackPtrLimit));
#endif
}
#endif

__STATIC_FORCEINLINE uint32_t __get_MSPLIM(void)
{
#if (!(defined (__ARM_ARCH_8M_MAIN__ ) && (__ARM_ARCH_8M_MAIN__ == 1)) && \
    (!defined (__ARM_FEATURE_CMSE) || (__ARM_FEATURE_CMSE < 3)))
  // without main extensions, the non-secure MSPLIM is RAZ/WI
        return 0U;
#else
        uint32_t result;
        __ASM volatile ("MRS %0, msplim" : "=r" (result) );
        return result;
#endif
}

#if (defined (__ARM_FEATURE_CMSE  ) && (__ARM_FEATURE_CMSE   == 3))

__STATIC_FORCEINLINE uint32_t __TZ_get_MSPLIM_NS(void)
{
#if (!(defined (__ARM_ARCH_8M_MAIN__ ) && (__ARM_ARCH_8M_MAIN__ == 1)))
  // without main extensions, the non-secure MSPLIM is RAZ/WI
        return 0U;
#else
        uint32_t result;
        __ASM volatile ("MRS %0, msplim_ns" : "=r" (result) );
        return result;
#endif
}
#endif

__STATIC_FORCEINLINE void __set_MSPLIM(uint32_t MainStackPtrLimit)
{
#if (!(defined (__ARM_ARCH_8M_MAIN__ ) && (__ARM_ARCH_8M_MAIN__ == 1)) && \
    (!defined (__ARM_FEATURE_CMSE) || (__ARM_FEATURE_CMSE < 3)))
  // without main extensions, the non-secure MSPLIM is RAZ/WI
  (void)MainStackPtrLimit;
#else
        __ASM volatile ("MSR msplim, %0" : : "r" (MainStackPtrLimit));
#endif
}

#if (defined (__ARM_FEATURE_CMSE  ) && (__ARM_FEATURE_CMSE   == 3))

__STATIC_FORCEINLINE void __TZ_set_MSPLIM_NS(uint32_t MainStackPtrLimit)
{
#if (!(defined (__ARM_ARCH_8M_MAIN__ ) && (__ARM_ARCH_8M_MAIN__ == 1)))
  // without main extensions, the non-secure MSPLIM is RAZ/WI
  (void)MainStackPtrLimit;
#else
        __ASM volatile ("MSR msplim_ns, %0" : : "r" (MainStackPtrLimit));
#endif
}
#endif

#endif /* ((defined (__ARM_ARCH_8M_MAIN__ ) && (__ARM_ARCH_8M_MAIN__ == 1)) || \
           (defined (__ARM_ARCH_8M_BASE__ ) && (__ARM_ARCH_8M_BASE__ == 1))    ) */

__STATIC_FORCEINLINE uint32_t __get_FPSCR(void)
{
#if ((defined (__FPU_PRESENT) && (__FPU_PRESENT == 1U)) && \
     (defined (__FPU_USED   ) && (__FPU_USED    == 1U))     )
#if __has_builtin(__builtin_arm_get_fpscr)
// Re-enable using built-in when GCC has been fixed
// || (__GNUC__ > 7) || (__GNUC__ == 7 && __GNUC_MINOR__ >= 2)
  /* see https://gcc.gnu.org/ml/gcc-patches/2017-04/msg00443.html */
        return __builtin_arm_get_fpscr();
#else
        uint32_t result;

        __ASM volatile ("VMRS %0, fpscr" : "=r" (result) );
        return(result);
#endif
#else
        return(0U);
#endif
}

__STATIC_FORCEINLINE void __set_FPSCR(uint32_t fpscr)
{
#if ((defined (__FPU_PRESENT) && (__FPU_PRESENT == 1U)) && \
     (defined (__FPU_USED   ) && (__FPU_USED    == 1U))     )
#if __has_builtin(__builtin_arm_set_fpscr)
// Re-enable using built-in when GCC has been fixed
// || (__GNUC__ > 7) || (__GNUC__ == 7 && __GNUC_MINOR__ >= 2)
  /* see https://gcc.gnu.org/ml/gcc-patches/2017-04/msg00443.html */
        __builtin_arm_set_fpscr(fpscr);
#else
        __ASM volatile ("VMSR fpscr, %0" : : "r" (fpscr) : "vfpcc", "memory");
#endif
#else
  (void)fpscr;
#endif
}

/* ##########################  Core Instruction Access  ######################### */

/* Define macros for porting to both thumb1 and thumb2.
 * For thumb1, use low register (r0-r7), specified by constraint "l"
 * Otherwise, use general registers, specified by constraint "r" */
#if defined (__thumb__) && !defined (__thumb2__)
#define __CMSIS_GCC_OUT_REG(r) "=l" (r)
#define __CMSIS_GCC_RW_REG(r) "+l" (r)
#define __CMSIS_GCC_USE_REG(r) "l" (r)
#else
#define __CMSIS_GCC_OUT_REG(r) "=r" (r)
#define __CMSIS_GCC_RW_REG(r) "+r" (r)
#define __CMSIS_GCC_USE_REG(r) "r" (r)
#endif

#define __NOP()                             __ASM volatile ("nop")

#define __WFI()                             __ASM volatile ("wfi")

#define __WFE()                             __ASM volatile ("wfe")

#define __SEV()                             __ASM volatile ("sev")

__STATIC_FORCEINLINE void __ISB(void)
{
        __ASM volatile ("isb 0xF":::"memory");
}

__STATIC_FORCEINLINE void __DSB(void)
{
        __ASM volatile ("dsb 0xF":::"memory");
}

__STATIC_FORCEINLINE void __DMB(void)
{
        __ASM volatile ("dmb 0xF":::"memory");
}

__STATIC_FORCEINLINE uint32_t __REV(uint32_t value)
{
#if (__GNUC__ > 4) || (__GNUC__ == 4 && __GNUC_MINOR__ >= 5)
        return __builtin_bswap32(value);
#else
        uint32_t result;

        __ASM volatile ("rev %0, %1" : __CMSIS_GCC_OUT_REG (result) : __CMSIS_GCC_USE_REG (value) );
        return result;
#endif
}

__STATIC_FORCEINLINE uint32_t __REV16(uint32_t value)
{
        uint32_t result;

        __ASM volatile ("rev16 %0, %1" : __CMSIS_GCC_OUT_REG (result) : __CMSIS_GCC_USE_REG (value) );
        return result;
}

__STATIC_FORCEINLINE int16_t __REVSH(int16_t value)
{
#if (__GNUC__ > 4) || (__GNUC__ == 4 && __GNUC_MINOR__ >= 8)
        return (int16_t)__builtin_bswap16(value);
#else
        int16_t result;

        __ASM volatile ("revsh %0, %1" : __CMSIS_GCC_OUT_REG (result) : __CMSIS_GCC_USE_REG (value) );
        return result;
#endif
}

__STATIC_FORCEINLINE uint32_t __ROR(uint32_t op1, uint32_t op2)
{
  op2 %= 32U;
        if (op2 == 0U)
        {
                return op1;
        }
        return (op1 >> op2) | (op1 << (32U - op2));
}

#define __BKPT(value)                       __ASM volatile ("bkpt "#value)

__STATIC_FORCEINLINE uint32_t __RBIT(uint32_t value)
{
        uint32_t result;

#if ((defined (__ARM_ARCH_7M__      ) && (__ARM_ARCH_7M__      == 1)) || \
     (defined (__ARM_ARCH_7EM__     ) && (__ARM_ARCH_7EM__     == 1)) || \
     (defined (__ARM_ARCH_8M_MAIN__ ) && (__ARM_ARCH_8M_MAIN__ == 1))    )
   __ASM volatile ("rbit %0, %1" : "=r" (result) : "r" (value) );
#else
        uint32_t s = (4U /*sizeof(v)*/ * 8U) - 1U; /* extra shift needed at end */

        result = value;                      /* r will be reversed bits of v; first get LSB of v */
        for (value >>= 1U; value != 0U; value >>= 1U)
        {
    result <<= 1U;
                result |= value & 1U;
    s--;
        }
  result <<= s;                        /* shift when v's highest bits are zero */
#endif
        return result;
}

__STATIC_FORCEINLINE uint8_t __CLZ(uint32_t value)
{
  /* Even though __builtin_clz produces a CLZ instruction on ARM, formally
     __builtin_clz(0) is undefined behaviour, so handle this case specially.
     This guarantees ARM-compatible results if happening to compile on a non-ARM
     target, and ensures the compiler doesn't decide to activate any
     optimisations using the logic "value was passed to __builtin_clz, so it
     is non-zero".
     ARM GCC 7.3 and possibly earlier will optimise this test away, leaving a
     single CLZ instruction.
   */
        if (value == 0U)
        {
                return 32U;
        }
        return __builtin_clz(value);
}

#if ((defined (__ARM_ARCH_7M__      ) && (__ARM_ARCH_7M__      == 1)) || \
     (defined (__ARM_ARCH_7EM__     ) && (__ARM_ARCH_7EM__     == 1)) || \
     (defined (__ARM_ARCH_8M_MAIN__ ) && (__ARM_ARCH_8M_MAIN__ == 1)) || \
     (defined (__ARM_ARCH_8M_BASE__ ) && (__ARM_ARCH_8M_BASE__ == 1))    )

__STATIC_FORCEINLINE uint8_t __LDREXB(volatile uint8_t *addr)
{
                uint32_t result;

#if (__GNUC__ > 4) || (__GNUC__ == 4 && __GNUC_MINOR__ >= 8)
   __ASM volatile ("ldrexb %0, %1" : "=r" (result) : "Q" (*addr) );
#else
    /* Prior to GCC 4.8, "Q" will be expanded to [rx, #0] which is not
       accepted by assembler. So has to use following less efficient pattern.
    */
   __ASM volatile ("ldrexb %0, [%1]" : "=r" (result) : "r" (addr) : "memory" );
#endif
   return ((uint8_t) result);    /* Add explicit type cast here */
}

__STATIC_FORCEINLINE uint16_t __LDREXH(volatile uint16_t *addr)
{
                uint32_t result;

#if (__GNUC__ > 4) || (__GNUC__ == 4 && __GNUC_MINOR__ >= 8)
   __ASM volatile ("ldrexh %0, %1" : "=r" (result) : "Q" (*addr) );
#else
    /* Prior to GCC 4.8, "Q" will be expanded to [rx, #0] which is not
       accepted by assembler. So has to use following less efficient pattern.
    */
   __ASM volatile ("ldrexh %0, [%1]" : "=r" (result) : "r" (addr) : "memory" );
#endif
   return ((uint16_t) result);    /* Add explicit type cast here */
}

__STATIC_FORCEINLINE uint32_t __LDREXW(volatile uint32_t *addr)
{
                uint32_t result;

   __ASM volatile ("ldrex %0, %1" : "=r" (result) : "Q" (*addr) );
   return(result);
}

__STATIC_FORCEINLINE uint32_t __STREXB(uint8_t value, volatile uint8_t *addr)
{
   uint32_t result;

   __ASM volatile ("strexb %0, %2, %1" : "=&r" (result), "=Q" (*addr) : "r" ((uint32_t)value) );
   return(result);
}

__STATIC_FORCEINLINE uint32_t __STREXH(uint16_t value, volatile uint16_t *addr)
{
   uint32_t result;

   __ASM volatile ("strexh %0, %2, %1" : "=&r" (result), "=Q" (*addr) : "r" ((uint32_t)value) );
   return(result);
}

__STATIC_FORCEINLINE uint32_t __STREXW(uint32_t value, volatile uint32_t *addr)
{
   uint32_t result;

   __ASM volatile ("strex %0, %2, %1" : "=&r" (result), "=Q" (*addr) : "r" (value) );
   return(result);
}

__STATIC_FORCEINLINE void __CLREX(void)
{
        __ASM volatile ("clrex" ::: "memory");
}

#endif /* ((defined (__ARM_ARCH_7M__      ) && (__ARM_ARCH_7M__      == 1)) || \
           (defined (__ARM_ARCH_7EM__     ) && (__ARM_ARCH_7EM__     == 1)) || \
           (defined (__ARM_ARCH_8M_MAIN__ ) && (__ARM_ARCH_8M_MAIN__ == 1)) || \
           (defined (__ARM_ARCH_8M_BASE__ ) && (__ARM_ARCH_8M_BASE__ == 1))    ) */

#if ((defined (__ARM_ARCH_7M__      ) && (__ARM_ARCH_7M__      == 1)) || \
     (defined (__ARM_ARCH_7EM__     ) && (__ARM_ARCH_7EM__     == 1)) || \
     (defined (__ARM_ARCH_8M_MAIN__ ) && (__ARM_ARCH_8M_MAIN__ == 1))    )

#define __SSAT(ARG1,ARG2) \
__extension__ \
({                          \
        int32_t __RES, __ARG1 = (ARG1); \
        __ASM ("ssat %0, %1, %2" : "=r" (__RES) :  "I" (ARG2), "r" (__ARG1) ); \
        __RES; \
 })

#define __USAT(ARG1,ARG2) \
 __extension__ \
({                          \
        uint32_t __RES, __ARG1 = (ARG1); \
        __ASM ("usat %0, %1, %2" : "=r" (__RES) :  "I" (ARG2), "r" (__ARG1) ); \
        __RES; \
 })

__STATIC_FORCEINLINE uint32_t __RRX(uint32_t value)
{
        uint32_t result;

        __ASM volatile ("rrx %0, %1" : __CMSIS_GCC_OUT_REG (result) : __CMSIS_GCC_USE_REG (value) );
        return(result);
}

__STATIC_FORCEINLINE uint8_t __LDRBT(volatile uint8_t *ptr)
{
                uint32_t result;

#if (__GNUC__ > 4) || (__GNUC__ == 4 && __GNUC_MINOR__ >= 8)
   __ASM volatile ("ldrbt %0, %1" : "=r" (result) : "Q" (*ptr) );
#else
    /* Prior to GCC 4.8, "Q" will be expanded to [rx, #0] which is not
       accepted by assembler. So has to use following less efficient pattern.
    */
   __ASM volatile ("ldrbt %0, [%1]" : "=r" (result) : "r" (ptr) : "memory" );
#endif
   return ((uint8_t) result);    /* Add explicit type cast here */
}

__STATIC_FORCEINLINE uint16_t __LDRHT(volatile uint16_t *ptr)
{
                uint32_t result;

#if (__GNUC__ > 4) || (__GNUC__ == 4 && __GNUC_MINOR__ >= 8)
   __ASM volatile ("ldrht %0, %1" : "=r" (result) : "Q" (*ptr) );
#else
    /* Prior to GCC 4.8, "Q" will be expanded to [rx, #0] which is not
       accepted by assembler. So has to use following less efficient pattern.
    */
   __ASM volatile ("ldrht %0, [%1]" : "=r" (result) : "r" (ptr) : "memory" );
#endif
   return ((uint16_t) result);    /* Add explicit type cast here */
}

__STATIC_FORCEINLINE uint32_t __LDRT(volatile uint32_t *ptr)
{
                uint32_t result;

   __ASM volatile ("ldrt %0, %1" : "=r" (result) : "Q" (*ptr) );
   return(result);
}

__STATIC_FORCEINLINE void __STRBT(uint8_t value, volatile uint8_t *ptr)
{
   __ASM volatile ("strbt %1, %0" : "=Q" (*ptr) : "r" ((uint32_t)value) );
}

__STATIC_FORCEINLINE void __STRHT(uint16_t value, volatile uint16_t *ptr)
{
   __ASM volatile ("strht %1, %0" : "=Q" (*ptr) : "r" ((uint32_t)value) );
}

__STATIC_FORCEINLINE void __STRT(uint32_t value, volatile uint32_t *ptr)
{
   __ASM volatile ("strt %1, %0" : "=Q" (*ptr) : "r" (value) );
}

#else  /* ((defined (__ARM_ARCH_7M__      ) && (__ARM_ARCH_7M__      == 1)) || \
           (defined (__ARM_ARCH_7EM__     ) && (__ARM_ARCH_7EM__     == 1)) || \
           (defined (__ARM_ARCH_8M_MAIN__ ) && (__ARM_ARCH_8M_MAIN__ == 1))    ) */

__STATIC_FORCEINLINE int32_t __SSAT(int32_t val, uint32_t sat)
{
        if ((sat >= 1U) && (sat <= 32U))
        {
                const int32_t max = (int32_t)((1U << (sat - 1U)) - 1U);
                const int32_t min = -1 - max ;
                if (val > max)
                {
                        return max;
                }
                else if (val < min)
                {
                        return min;
                }
        }
        return val;
}

__STATIC_FORCEINLINE uint32_t __USAT(int32_t val, uint32_t sat)
{
        if (sat <= 31U)
        {
                const uint32_t max = ((1U << sat) - 1U);
                if (val > (int32_t)max)
                {
                        return max;
                }
                else if (val < 0)
                {
                        return 0U;
                }
        }
        return (uint32_t)val;
}

#endif /* ((defined (__ARM_ARCH_7M__      ) && (__ARM_ARCH_7M__      == 1)) || \
           (defined (__ARM_ARCH_7EM__     ) && (__ARM_ARCH_7EM__     == 1)) || \
           (defined (__ARM_ARCH_8M_MAIN__ ) && (__ARM_ARCH_8M_MAIN__ == 1))    ) */

#if ((defined (__ARM_ARCH_8M_MAIN__ ) && (__ARM_ARCH_8M_MAIN__ == 1)) || \
     (defined (__ARM_ARCH_8M_BASE__ ) && (__ARM_ARCH_8M_BASE__ == 1))    )

__STATIC_FORCEINLINE uint8_t __LDAB(volatile uint8_t *ptr)
{
                uint32_t result;

   __ASM volatile ("ldab %0, %1" : "=r" (result) : "Q" (*ptr) );
   return ((uint8_t) result);
}

__STATIC_FORCEINLINE uint16_t __LDAH(volatile uint16_t *ptr)
{
                uint32_t result;

   __ASM volatile ("ldah %0, %1" : "=r" (result) : "Q" (*ptr) );
   return ((uint16_t) result);
}

__STATIC_FORCEINLINE uint32_t __LDA(volatile uint32_t *ptr)
{
                uint32_t result;

   __ASM volatile ("lda %0, %1" : "=r" (result) : "Q" (*ptr) );
   return(result);
}

__STATIC_FORCEINLINE void __STLB(uint8_t value, volatile uint8_t *ptr)
{
   __ASM volatile ("stlb %1, %0" : "=Q" (*ptr) : "r" ((uint32_t)value) );
}

__STATIC_FORCEINLINE void __STLH(uint16_t value, volatile uint16_t *ptr)
{
   __ASM volatile ("stlh %1, %0" : "=Q" (*ptr) : "r" ((uint32_t)value) );
}

__STATIC_FORCEINLINE void __STL(uint32_t value, volatile uint32_t *ptr)
{
   __ASM volatile ("stl %1, %0" : "=Q" (*ptr) : "r" ((uint32_t)value) );
}

__STATIC_FORCEINLINE uint8_t __LDAEXB(volatile uint8_t *ptr)
{
                uint32_t result;

   __ASM volatile ("ldaexb %0, %1" : "=r" (result) : "Q" (*ptr) );
   return ((uint8_t) result);
}

__STATIC_FORCEINLINE uint16_t __LDAEXH(volatile uint16_t *ptr)
{
                uint32_t result;

   __ASM volatile ("ldaexh %0, %1" : "=r" (result) : "Q" (*ptr) );
   return ((uint16_t) result);
}

__STATIC_FORCEINLINE uint32_t __LDAEX(volatile uint32_t *ptr)
{
                uint32_t result;

   __ASM volatile ("ldaex %0, %1" : "=r" (result) : "Q" (*ptr) );
   return(result);
}

__STATIC_FORCEINLINE uint32_t __STLEXB(uint8_t value, volatile uint8_t *ptr)
{
   uint32_t result;

   __ASM volatile ("stlexb %0, %2, %1" : "=&r" (result), "=Q" (*ptr) : "r" ((uint32_t)value) );
   return(result);
}

__STATIC_FORCEINLINE uint32_t __STLEXH(uint16_t value, volatile uint16_t *ptr)
{
   uint32_t result;

   __ASM volatile ("stlexh %0, %2, %1" : "=&r" (result), "=Q" (*ptr) : "r" ((uint32_t)value) );
   return(result);
}

__STATIC_FORCEINLINE uint32_t __STLEX(uint32_t value, volatile uint32_t *ptr)
{
   uint32_t result;

   __ASM volatile ("stlex %0, %2, %1" : "=&r" (result), "=Q" (*ptr) : "r" ((uint32_t)value) );
   return(result);
}

#endif /* ((defined (__ARM_ARCH_8M_MAIN__ ) && (__ARM_ARCH_8M_MAIN__ == 1)) || \
           (defined (__ARM_ARCH_8M_BASE__ ) && (__ARM_ARCH_8M_BASE__ == 1))    ) */

  /* end of group CMSIS_Core_InstructionInterface */

/* ###################  Compiler specific Intrinsics  ########################### */

#if (defined (__ARM_FEATURE_DSP) && (__ARM_FEATURE_DSP == 1))

__STATIC_FORCEINLINE uint32_t __SADD8(uint32_t op1, uint32_t op2)
{
        uint32_t result;

        __ASM volatile ("sadd8 %0, %1, %2" : "=r" (result) : "r" (op1), "r" (op2) );
        return(result);
}

__STATIC_FORCEINLINE uint32_t __QADD8(uint32_t op1, uint32_t op2)
{
        uint32_t result;

        __ASM volatile ("qadd8 %0, %1, %2" : "=r" (result) : "r" (op1), "r" (op2) );
        return(result);
}

__STATIC_FORCEINLINE uint32_t __SHADD8(uint32_t op1, uint32_t op2)
{
        uint32_t result;

        __ASM volatile ("shadd8 %0, %1, %2" : "=r" (result) : "r" (op1), "r" (op2) );
        return(result);
}

__STATIC_FORCEINLINE uint32_t __UADD8(uint32_t op1, uint32_t op2)
{
        uint32_t result;

        __ASM volatile ("uadd8 %0, %1, %2" : "=r" (result) : "r" (op1), "r" (op2) );
        return(result);
}

__STATIC_FORCEINLINE uint32_t __UQADD8(uint32_t op1, uint32_t op2)
{
        uint32_t result;

        __ASM volatile ("uqadd8 %0, %1, %2" : "=r" (result) : "r" (op1), "r" (op2) );
        return(result);
}

__STATIC_FORCEINLINE uint32_t __UHADD8(uint32_t op1, uint32_t op2)
{
        uint32_t result;

        __ASM volatile ("uhadd8 %0, %1, %2" : "=r" (result) : "r" (op1), "r" (op2) );
        return(result);
}

__STATIC_FORCEINLINE uint32_t __SSUB8(uint32_t op1, uint32_t op2)
{
        uint32_t result;

        __ASM volatile ("ssub8 %0, %1, %2" : "=r" (result) : "r" (op1), "r" (op2) );
        return(result);
}

__STATIC_FORCEINLINE uint32_t __QSUB8(uint32_t op1, uint32_t op2)
{
        uint32_t result;

        __ASM volatile ("qsub8 %0, %1, %2" : "=r" (result) : "r" (op1), "r" (op2) );
        return(result);
}

__STATIC_FORCEINLINE uint32_t __SHSUB8(uint32_t op1, uint32_t op2)
{
        uint32_t result;

        __ASM volatile ("shsub8 %0, %1, %2" : "=r" (result) : "r" (op1), "r" (op2) );
        return(result);
}

__STATIC_FORCEINLINE uint32_t __USUB8(uint32_t op1, uint32_t op2)
{
        uint32_t result;

        __ASM volatile ("usub8 %0, %1, %2" : "=r" (result) : "r" (op1), "r" (op2) );
        return(result);
}

__STATIC_FORCEINLINE uint32_t __UQSUB8(uint32_t op1, uint32_t op2)
{
        uint32_t result;

        __ASM volatile ("uqsub8 %0, %1, %2" : "=r" (result) : "r" (op1), "r" (op2) );
        return(result);
}

__STATIC_FORCEINLINE uint32_t __UHSUB8(uint32_t op1, uint32_t op2)
{
        uint32_t result;

        __ASM volatile ("uhsub8 %0, %1, %2" : "=r" (result) : "r" (op1), "r" (op2) );
        return(result);
}

__STATIC_FORCEINLINE uint32_t __SADD16(uint32_t op1, uint32_t op2)
{
        uint32_t result;

        __ASM volatile ("sadd16 %0, %1, %2" : "=r" (result) : "r" (op1), "r" (op2) );
        return(result);
}

__STATIC_FORCEINLINE uint32_t __QADD16(uint32_t op1, uint32_t op2)
{
        uint32_t result;

        __ASM volatile ("qadd16 %0, %1, %2" : "=r" (result) : "r" (op1), "r" (op2) );
        return(result);
}

__STATIC_FORCEINLINE uint32_t __SHADD16(uint32_t op1, uint32_t op2)
{
        uint32_t result;

        __ASM volatile ("shadd16 %0, %1, %2" : "=r" (result) : "r" (op1), "r" (op2) );
        return(result);
}

__STATIC_FORCEINLINE uint32_t __UADD16(uint32_t op1, uint32_t op2)
{
        uint32_t result;

        __ASM volatile ("uadd16 %0, %1, %2" : "=r" (result) : "r" (op1), "r" (op2) );
        return(result);
}

__STATIC_FORCEINLINE uint32_t __UQADD16(uint32_t op1, uint32_t op2)
{
        uint32_t result;

        __ASM volatile ("uqadd16 %0, %1, %2" : "=r" (result) : "r" (op1), "r" (op2) );
        return(result);
}

__STATIC_FORCEINLINE uint32_t __UHADD16(uint32_t op1, uint32_t op2)
{
        uint32_t result;

        __ASM volatile ("uhadd16 %0, %1, %2" : "=r" (result) : "r" (op1), "r" (op2) );
        return(result);
}

__STATIC_FORCEINLINE uint32_t __SSUB16(uint32_t op1, uint32_t op2)
{
        uint32_t result;

        __ASM volatile ("ssub16 %0, %1, %2" : "=r" (result) : "r" (op1), "r" (op2) );
        return(result);
}

__STATIC_FORCEINLINE uint32_t __QSUB16(uint32_t op1, uint32_t op2)
{
        uint32_t result;

        __ASM volatile ("qsub16 %0, %1, %2" : "=r" (result) : "r" (op1), "r" (op2) );
        return(result);
}

__STATIC_FORCEINLINE uint32_t __SHSUB16(uint32_t op1, uint32_t op2)
{
        uint32_t result;

        __ASM volatile ("shsub16 %0, %1, %2" : "=r" (result) : "r" (op1), "r" (op2) );
        return(result);
}

__STATIC_FORCEINLINE uint32_t __USUB16(uint32_t op1, uint32_t op2)
{
        uint32_t result;

        __ASM volatile ("usub16 %0, %1, %2" : "=r" (result) : "r" (op1), "r" (op2) );
        return(result);
}

__STATIC_FORCEINLINE uint32_t __UQSUB16(uint32_t op1, uint32_t op2)
{
        uint32_t result;

        __ASM volatile ("uqsub16 %0, %1, %2" : "=r" (result) : "r" (op1), "r" (op2) );
        return(result);
}

__STATIC_FORCEINLINE uint32_t __UHSUB16(uint32_t op1, uint32_t op2)
{
        uint32_t result;

        __ASM volatile ("uhsub16 %0, %1, %2" : "=r" (result) : "r" (op1), "r" (op2) );
        return(result);
}

__STATIC_FORCEINLINE uint32_t __SASX(uint32_t op1, uint32_t op2)
{
        uint32_t result;

        __ASM volatile ("sasx %0, %1, %2" : "=r" (result) : "r" (op1), "r" (op2) );
        return(result);
}

__STATIC_FORCEINLINE uint32_t __QASX(uint32_t op1, uint32_t op2)
{
        uint32_t result;

        __ASM volatile ("qasx %0, %1, %2" : "=r" (result) : "r" (op1), "r" (op2) );
        return(result);
}

__STATIC_FORCEINLINE uint32_t __SHASX(uint32_t op1, uint32_t op2)
{
        uint32_t result;

        __ASM volatile ("shasx %0, %1, %2" : "=r" (result) : "r" (op1), "r" (op2) );
        return(result);
}

__STATIC_FORCEINLINE uint32_t __UASX(uint32_t op1, uint32_t op2)
{
        uint32_t result;

        __ASM volatile ("uasx %0, %1, %2" : "=r" (result) : "r" (op1), "r" (op2) );
        return(result);
}

__STATIC_FORCEINLINE uint32_t __UQASX(uint32_t op1, uint32_t op2)
{
        uint32_t result;

        __ASM volatile ("uqasx %0, %1, %2" : "=r" (result) : "r" (op1), "r" (op2) );
        return(result);
}

__STATIC_FORCEINLINE uint32_t __UHASX(uint32_t op1, uint32_t op2)
{
        uint32_t result;

        __ASM volatile ("uhasx %0, %1, %2" : "=r" (result) : "r" (op1), "r" (op2) );
        return(result);
}

__STATIC_FORCEINLINE uint32_t __SSAX(uint32_t op1, uint32_t op2)
{
        uint32_t result;

        __ASM volatile ("ssax %0, %1, %2" : "=r" (result) : "r" (op1), "r" (op2) );
        return(result);
}

__STATIC_FORCEINLINE uint32_t __QSAX(uint32_t op1, uint32_t op2)
{
        uint32_t result;

        __ASM volatile ("qsax %0, %1, %2" : "=r" (result) : "r" (op1), "r" (op2) );
        return(result);
}

__STATIC_FORCEINLINE uint32_t __SHSAX(uint32_t op1, uint32_t op2)
{
        uint32_t result;

        __ASM volatile ("shsax %0, %1, %2" : "=r" (result) : "r" (op1), "r" (op2) );
        return(result);
}

__STATIC_FORCEINLINE uint32_t __USAX(uint32_t op1, uint32_t op2)
{
        uint32_t result;

        __ASM volatile ("usax %0, %1, %2" : "=r" (result) : "r" (op1), "r" (op2) );
        return(result);
}

__STATIC_FORCEINLINE uint32_t __UQSAX(uint32_t op1, uint32_t op2)
{
        uint32_t result;

        __ASM volatile ("uqsax %0, %1, %2" : "=r" (result) : "r" (op1), "r" (op2) );
        return(result);
}

__STATIC_FORCEINLINE uint32_t __UHSAX(uint32_t op1, uint32_t op2)
{
        uint32_t result;

        __ASM volatile ("uhsax %0, %1, %2" : "=r" (result) : "r" (op1), "r" (op2) );
        return(result);
}

__STATIC_FORCEINLINE uint32_t __USAD8(uint32_t op1, uint32_t op2)
{
        uint32_t result;

        __ASM volatile ("usad8 %0, %1, %2" : "=r" (result) : "r" (op1), "r" (op2) );
        return(result);
}

__STATIC_FORCEINLINE uint32_t __USADA8(uint32_t op1, uint32_t op2, uint32_t op3)
{
        uint32_t result;

        __ASM volatile ("usada8 %0, %1, %2, %3" : "=r" (result) : "r" (op1), "r" (op2), "r" (op3) );
        return(result);
}

#define __SSAT16(ARG1,ARG2) \
({                          \
        int32_t __RES, __ARG1 = (ARG1); \
        __ASM ("ssat16 %0, %1, %2" : "=r" (__RES) :  "I" (ARG2), "r" (__ARG1) ); \
        __RES; \
 })

#define __USAT16(ARG1,ARG2) \
({                          \
        uint32_t __RES, __ARG1 = (ARG1); \
        __ASM ("usat16 %0, %1, %2" : "=r" (__RES) :  "I" (ARG2), "r" (__ARG1) ); \
        __RES; \
 })

__STATIC_FORCEINLINE uint32_t __UXTB16(uint32_t op1)
{
        uint32_t result;

        __ASM volatile ("uxtb16 %0, %1" : "=r" (result) : "r" (op1));
        return(result);
}

__STATIC_FORCEINLINE uint32_t __UXTAB16(uint32_t op1, uint32_t op2)
{
        uint32_t result;

        __ASM volatile ("uxtab16 %0, %1, %2" : "=r" (result) : "r" (op1), "r" (op2) );
        return(result);
}

__STATIC_FORCEINLINE uint32_t __SXTB16(uint32_t op1)
{
        uint32_t result;

        __ASM volatile ("sxtb16 %0, %1" : "=r" (result) : "r" (op1));
        return(result);
}

__STATIC_FORCEINLINE uint32_t __SXTAB16(uint32_t op1, uint32_t op2)
{
        uint32_t result;

        __ASM volatile ("sxtab16 %0, %1, %2" : "=r" (result) : "r" (op1), "r" (op2) );
        return(result);
}

__STATIC_FORCEINLINE uint32_t __SMUAD  (uint32_t op1, uint32_t op2)
{
        uint32_t result;

        __ASM volatile ("smuad %0, %1, %2" : "=r" (result) : "r" (op1), "r" (op2) );
        return(result);
}

__STATIC_FORCEINLINE uint32_t __SMUADX (uint32_t op1, uint32_t op2)
{
        uint32_t result;

        __ASM volatile ("smuadx %0, %1, %2" : "=r" (result) : "r" (op1), "r" (op2) );
        return(result);
}

__STATIC_FORCEINLINE uint32_t __SMLAD (uint32_t op1, uint32_t op2, uint32_t op3)
{
        uint32_t result;

        __ASM volatile ("smlad %0, %1, %2, %3" : "=r" (result) : "r" (op1), "r" (op2), "r" (op3) );
        return(result);
}

__STATIC_FORCEINLINE uint32_t __SMLADX (uint32_t op1, uint32_t op2, uint32_t op3)
{
        uint32_t result;

        __ASM volatile ("smladx %0, %1, %2, %3" : "=r" (result) : "r" (op1), "r" (op2), "r" (op3) );
        return(result);
}

__STATIC_FORCEINLINE uint64_t __SMLALD (uint32_t op1, uint32_t op2, uint64_t acc)
{
        union llreg_u{
                uint32_t w32[2];
                uint64_t w64;
        } llr;
  llr.w64 = acc;

#ifndef __ARMEB__   /* Little endian */
        __ASM volatile ("smlald %0, %1, %2, %3" : "=r" (llr.w32[0]), "=r" (llr.w32[1]): "r" (op1), "r" (op2) , "0" (llr.w32[0]), "1" (llr.w32[1]) );
#else               /* Big endian */
        __ASM volatile ("smlald %0, %1, %2, %3" : "=r" (llr.w32[1]), "=r" (llr.w32[0]): "r" (op1), "r" (op2) , "0" (llr.w32[1]), "1" (llr.w32[0]) );
#endif

        return(llr.w64);
}

__STATIC_FORCEINLINE uint64_t __SMLALDX (uint32_t op1, uint32_t op2, uint64_t acc)
{
        union llreg_u{
                uint32_t w32[2];
                uint64_t w64;
        } llr;
  llr.w64 = acc;

#ifndef __ARMEB__   /* Little endian */
        __ASM volatile ("smlaldx %0, %1, %2, %3" : "=r" (llr.w32[0]), "=r" (llr.w32[1]): "r" (op1), "r" (op2) , "0" (llr.w32[0]), "1" (llr.w32[1]) );
#else               /* Big endian */
        __ASM volatile ("smlaldx %0, %1, %2, %3" : "=r" (llr.w32[1]), "=r" (llr.w32[0]): "r" (op1), "r" (op2) , "0" (llr.w32[1]), "1" (llr.w32[0]) );
#endif

        return(llr.w64);
}

__STATIC_FORCEINLINE uint32_t __SMUSD  (uint32_t op1, uint32_t op2)
{
        uint32_t result;

        __ASM volatile ("smusd %0, %1, %2" : "=r" (result) : "r" (op1), "r" (op2) );
        return(result);
}

__STATIC_FORCEINLINE uint32_t __SMUSDX (uint32_t op1, uint32_t op2)
{
        uint32_t result;

        __ASM volatile ("smusdx %0, %1, %2" : "=r" (result) : "r" (op1), "r" (op2) );
        return(result);
}

__STATIC_FORCEINLINE uint32_t __SMLSD (uint32_t op1, uint32_t op2, uint32_t op3)
{
        uint32_t result;

        __ASM volatile ("smlsd %0, %1, %2, %3" : "=r" (result) : "r" (op1), "r" (op2), "r" (op3) );
        return(result);
}

__STATIC_FORCEINLINE uint32_t __SMLSDX (uint32_t op1, uint32_t op2, uint32_t op3)
{
        uint32_t result;

        __ASM volatile ("smlsdx %0, %1, %2, %3" : "=r" (result) : "r" (op1), "r" (op2), "r" (op3) );
        return(result);
}

__STATIC_FORCEINLINE uint64_t __SMLSLD (uint32_t op1, uint32_t op2, uint64_t acc)
{
        union llreg_u{
                uint32_t w32[2];
                uint64_t w64;
        } llr;
  llr.w64 = acc;

#ifndef __ARMEB__   /* Little endian */
        __ASM volatile ("smlsld %0, %1, %2, %3" : "=r" (llr.w32[0]), "=r" (llr.w32[1]): "r" (op1), "r" (op2) , "0" (llr.w32[0]), "1" (llr.w32[1]) );
#else               /* Big endian */
        __ASM volatile ("smlsld %0, %1, %2, %3" : "=r" (llr.w32[1]), "=r" (llr.w32[0]): "r" (op1), "r" (op2) , "0" (llr.w32[1]), "1" (llr.w32[0]) );
#endif

        return(llr.w64);
}

__STATIC_FORCEINLINE uint64_t __SMLSLDX (uint32_t op1, uint32_t op2, uint64_t acc)
{
        union llreg_u{
                uint32_t w32[2];
                uint64_t w64;
        } llr;
  llr.w64 = acc;

#ifndef __ARMEB__   /* Little endian */
        __ASM volatile ("smlsldx %0, %1, %2, %3" : "=r" (llr.w32[0]), "=r" (llr.w32[1]): "r" (op1), "r" (op2) , "0" (llr.w32[0]), "1" (llr.w32[1]) );
#else               /* Big endian */
        __ASM volatile ("smlsldx %0, %1, %2, %3" : "=r" (llr.w32[1]), "=r" (llr.w32[0]): "r" (op1), "r" (op2) , "0" (llr.w32[1]), "1" (llr.w32[0]) );
#endif

        return(llr.w64);
}

__STATIC_FORCEINLINE uint32_t __SEL  (uint32_t op1, uint32_t op2)
{
        uint32_t result;

        __ASM volatile ("sel %0, %1, %2" : "=r" (result) : "r" (op1), "r" (op2) );
        return(result);
}

__STATIC_FORCEINLINE  int32_t __QADD( int32_t op1,  int32_t op2)
{
        int32_t result;

        __ASM volatile ("qadd %0, %1, %2" : "=r" (result) : "r" (op1), "r" (op2) );
        return(result);
}

__STATIC_FORCEINLINE  int32_t __QSUB( int32_t op1,  int32_t op2)
{
        int32_t result;

        __ASM volatile ("qsub %0, %1, %2" : "=r" (result) : "r" (op1), "r" (op2) );
        return(result);
}

#if 0
#define __PKHBT(ARG1,ARG2,ARG3) \
({                          \
        uint32_t __RES, __ARG1 = (ARG1), __ARG2 = (ARG2); \
        __ASM ("pkhbt %0, %1, %2, lsl %3" : "=r" (__RES) :  "r" (__ARG1), "r" (__ARG2), "I" (ARG3)  ); \
        __RES; \
 })

#define __PKHTB(ARG1,ARG2,ARG3) \
({                          \
        uint32_t __RES, __ARG1 = (ARG1), __ARG2 = (ARG2); \
        if (ARG3 == 0) \
                __ASM ("pkhtb %0, %1, %2" : "=r" (__RES) :  "r" (__ARG1), "r" (__ARG2)  ); \
        else \
                __ASM ("pkhtb %0, %1, %2, asr %3" : "=r" (__RES) :  "r" (__ARG1), "r" (__ARG2), "I" (ARG3)  ); \
        __RES; \
 })
#endif

#define __PKHBT(ARG1,ARG2,ARG3)          ( ((((uint32_t)(ARG1))          ) & 0x0000FFFFUL) |  \
                                           ((((uint32_t)(ARG2)) << (ARG3)) & 0xFFFF0000UL)  )

#define __PKHTB(ARG1,ARG2,ARG3)          ( ((((uint32_t)(ARG1))          ) & 0xFFFF0000UL) |  \
                                           ((((uint32_t)(ARG2)) >> (ARG3)) & 0x0000FFFFUL)  )

__STATIC_FORCEINLINE int32_t __SMMLA (int32_t op1, int32_t op2, int32_t op3)
{
 int32_t result;

 __ASM volatile ("smmla %0, %1, %2, %3" : "=r" (result): "r"  (op1), "r" (op2), "r" (op3) );
 return(result);
}

#endif /* (__ARM_FEATURE_DSP == 1) */

#pragma GCC diagnostic pop

#endif /* __CMSIS_GCC_H */

/*
 * IAR Compiler
 */
#elif defined ( __ICCARM__ )
/**************************************************************************/

//------------------------------------------------------------------------------
//
// Copyright (c) 2017-2019 IAR Systems
// Copyright (c) 2017-2019 Arm Limited. All rights reserved.
//
// Licensed under the Apache License, Version 2.0 (the "License")
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//     http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.
//
//------------------------------------------------------------------------------

#ifndef __CMSIS_ICCARM_H__
#define __CMSIS_ICCARM_H__

#ifndef __ICCARM__
        #error This file should only be compiled by ICCARM
#endif

#pragma system_include

#define __IAR_FT _Pragma("inline=forced") __intrinsic

#if (__VER__ >= 8000000)
        #define __ICCARM_V8 1
#else
        #define __ICCARM_V8 0
#endif

#ifndef __ALIGNED
        #if __ICCARM_V8
                #define __ALIGNED(x) __attribute__((aligned(x)))
        #elif (__VER__ >= 7080000)
    /* Needs IAR language extensions */
                #define __ALIGNED(x) __attribute__((aligned(x)))
        #else
                #warning No compiler specific solution for __ALIGNED.__ALIGNED is ignored.
                #define __ALIGNED(x)
        #endif
#endif

/* Define compiler macros for CPU architecture, used in CMSIS 5.
 */
#if __ARM_ARCH_6M__ || __ARM_ARCH_7M__ || __ARM_ARCH_7EM__ || __ARM_ARCH_8M_BASE__ || __ARM_ARCH_8M_MAIN__
/* Macros already defined */
#else
        #if defined(__ARM8M_MAINLINE__) || defined(__ARM8EM_MAINLINE__)
                #define __ARM_ARCH_8M_MAIN__ 1
        #elif defined(__ARM8M_BASELINE__)
                #define __ARM_ARCH_8M_BASE__ 1
        #elif defined(__ARM_ARCH_PROFILE) && __ARM_ARCH_PROFILE == 'M'
                #if __ARM_ARCH == 6
                        #define __ARM_ARCH_6M__ 1
                #elif __ARM_ARCH == 7
                        #if __ARM_FEATURE_DSP
        #define __ARM_ARCH_7EM__ 1
                        #else
        #define __ARM_ARCH_7M__ 1
                        #endif
                #endif /* __ARM_ARCH */
        #endif /* __ARM_ARCH_PROFILE == 'M' */
#endif

/* Alternativ core deduction for older ICCARM's */
#if !defined(__ARM_ARCH_6M__) && !defined(__ARM_ARCH_7M__) && !defined(__ARM_ARCH_7EM__) && \
    !defined(__ARM_ARCH_8M_BASE__) && !defined(__ARM_ARCH_8M_MAIN__)
        #if defined(__ARM6M__) && (__CORE__ == __ARM6M__)
                #define __ARM_ARCH_6M__ 1
        #elif defined(__ARM7M__) && (__CORE__ == __ARM7M__)
                #define __ARM_ARCH_7M__ 1
        #elif defined(__ARM7EM__) && (__CORE__ == __ARM7EM__)
                #define __ARM_ARCH_7EM__  1
        #elif defined(__ARM8M_BASELINE__) && (__CORE == __ARM8M_BASELINE__)
                #define __ARM_ARCH_8M_BASE__ 1
        #elif defined(__ARM8M_MAINLINE__) && (__CORE == __ARM8M_MAINLINE__)
                #define __ARM_ARCH_8M_MAIN__ 1
        #elif defined(__ARM8EM_MAINLINE__) && (__CORE == __ARM8EM_MAINLINE__)
                #define __ARM_ARCH_8M_MAIN__ 1
        #else
                #error "Unknown target."
        #endif
#endif

#if defined(__ARM_ARCH_6M__) && __ARM_ARCH_6M__==1
        #define __IAR_M0_FAMILY  1
#elif defined(__ARM_ARCH_8M_BASE__) && __ARM_ARCH_8M_BASE__==1
        #define __IAR_M0_FAMILY  1
#else
        #define __IAR_M0_FAMILY  0
#endif

#ifndef __ASM
        #define __ASM __asm
#endif

#ifndef   __COMPILER_BARRIER
        #define __COMPILER_BARRIER() __ASM volatile("":::"memory")
#endif

#ifndef __INLINE
        #define __INLINE inline
#endif

#ifndef   __NO_RETURN
        #if __ICCARM_V8
                #define __NO_RETURN __attribute__((__noreturn__))
        #else
                #define __NO_RETURN _Pragma("object_attribute=__noreturn")
        #endif
#endif

#ifndef   __PACKED
        #if __ICCARM_V8
                #define __PACKED __attribute__((packed, aligned(1)))
        #else
    /* Needs IAR language extensions */
                #define __PACKED __packed
        #endif
#endif

#ifndef   __PACKED_STRUCT
        #if __ICCARM_V8
                #define __PACKED_STRUCT struct __attribute__((packed, aligned(1)))
        #else
    /* Needs IAR language extensions */
                #define __PACKED_STRUCT __packed struct
        #endif
#endif

#ifndef   __PACKED_UNION
        #if __ICCARM_V8
                #define __PACKED_UNION union __attribute__((packed, aligned(1)))
        #else
    /* Needs IAR language extensions */
                #define __PACKED_UNION __packed union
        #endif
#endif

#ifndef   __RESTRICT
        #if __ICCARM_V8
                #define __RESTRICT            __restrict
        #else
    /* Needs IAR language extensions */
                #define __RESTRICT            restrict
        #endif
#endif

#ifndef   __STATIC_INLINE
        #define __STATIC_INLINE       static inline
#endif

#ifndef   __FORCEINLINE
        #define __FORCEINLINE         _Pragma("inline=forced")
#endif

#ifndef   __STATIC_FORCEINLINE
        #define __STATIC_FORCEINLINE  __FORCEINLINE __STATIC_INLINE
#endif

#ifndef __UNALIGNED_UINT16_READ
#pragma language=save
#pragma language=extended
__IAR_FT uint16_t __iar_uint16_read(void const *ptr)
{
        return *(__packed uint16_t*)(ptr);
}
#pragma language=restore
#define __UNALIGNED_UINT16_READ(PTR) __iar_uint16_read(PTR)
#endif

#ifndef __UNALIGNED_UINT16_WRITE
#pragma language=save
#pragma language=extended
__IAR_FT void __iar_uint16_write(void const *ptr, uint16_t val)
{
  *(__packed uint16_t*)(ptr) = val;;
}
#pragma language=restore
#define __UNALIGNED_UINT16_WRITE(PTR,VAL) __iar_uint16_write(PTR,VAL)
#endif

#ifndef __UNALIGNED_UINT32_READ
#pragma language=save
#pragma language=extended
__IAR_FT uint32_t __iar_uint32_read(void const *ptr)
{
        return *(__packed uint32_t*)(ptr);
}
#pragma language=restore
#define __UNALIGNED_UINT32_READ(PTR) __iar_uint32_read(PTR)
#endif

#ifndef __UNALIGNED_UINT32_WRITE
#pragma language=save
#pragma language=extended
__IAR_FT void __iar_uint32_write(void const *ptr, uint32_t val)
{
  *(__packed uint32_t*)(ptr) = val;;
}
#pragma language=restore
#define __UNALIGNED_UINT32_WRITE(PTR,VAL) __iar_uint32_write(PTR,VAL)
#endif

#ifndef __UNALIGNED_UINT32   /* deprecated */
#pragma language=save
#pragma language=extended
__packed struct  __iar_u32 { uint32_t v; };
#pragma language=restore
#define __UNALIGNED_UINT32(PTR) (((struct __iar_u32 *)(PTR))->v)
#endif

#ifndef   __USED
        #if __ICCARM_V8
                #define __USED __attribute__((used))
        #else
                #define __USED _Pragma("__root")
        #endif
#endif

#ifndef   __WEAK
        #if __ICCARM_V8
                #define __WEAK __attribute__((weak))
        #else
                #define __WEAK _Pragma("__weak")
        #endif
#endif

#ifndef __PROGRAM_START
#define __PROGRAM_START           __iar_program_start
#endif

#ifndef __INITIAL_SP
#define __INITIAL_SP              CSTACK$$Limit
#endif

#ifndef __STACK_LIMIT
#define __STACK_LIMIT             CSTACK$$Base
#endif

#ifndef __VECTOR_TABLE
#define __VECTOR_TABLE            __vector_table
#endif

#ifndef __VECTOR_TABLE_ATTRIBUTE
#define __VECTOR_TABLE_ATTRIBUTE  @".intvec"
#endif

#ifndef __ICCARM_INTRINSICS_VERSION__
        #define __ICCARM_INTRINSICS_VERSION__  0
#endif

#if __ICCARM_INTRINSICS_VERSION__ == 2

        #if defined(__CLZ)
                #undef __CLZ
        #endif
        #if defined(__REVSH)
                #undef __REVSH
        #endif
        #if defined(__RBIT)
                #undef __RBIT
        #endif
        #if defined(__SSAT)
                #undef __SSAT
        #endif
        #if defined(__USAT)
                #undef __USAT
        #endif

        #include "iccarm_builtin.h"

        #define __disable_fault_irq __iar_builtin_disable_fiq
        #define __disable_irq       __iar_builtin_disable_interrupt
        #define __enable_fault_irq  __iar_builtin_enable_fiq
        #define __enable_irq        __iar_builtin_enable_interrupt
        #define __arm_rsr           __iar_builtin_rsr
        #define __arm_wsr           __iar_builtin_wsr

        #define __get_APSR()                (__arm_rsr("APSR"))
        #define __get_BASEPRI()             (__arm_rsr("BASEPRI"))
        #define __get_CONTROL()             (__arm_rsr("CONTROL"))
        #define __get_FAULTMASK()           (__arm_rsr("FAULTMASK"))

        #if ((defined (__FPU_PRESENT) && (__FPU_PRESENT == 1U)) && \
       (defined (__FPU_USED   ) && (__FPU_USED    == 1U))     )
                #define __get_FPSCR()             (__arm_rsr("FPSCR"))
                #define __set_FPSCR(VALUE)        (__arm_wsr("FPSCR", (VALUE)))
        #else
                #define __get_FPSCR()             ( 0 )
                #define __set_FPSCR(VALUE)        ((void)VALUE)
        #endif

        #define __get_IPSR()                (__arm_rsr("IPSR"))
        #define __get_MSP()                 (__arm_rsr("MSP"))
        #if (!(defined (__ARM_ARCH_8M_MAIN__ ) && (__ARM_ARCH_8M_MAIN__ == 1)) && \
       (!defined (__ARM_FEATURE_CMSE) || (__ARM_FEATURE_CMSE < 3)))
    // without main extensions, the non-secure MSPLIM is RAZ/WI
                #define __get_MSPLIM()            (0U)
        #else
                #define __get_MSPLIM()            (__arm_rsr("MSPLIM"))
        #endif
        #define __get_PRIMASK()             (__arm_rsr("PRIMASK"))
        #define __get_PSP()                 (__arm_rsr("PSP"))

        #if (!(defined (__ARM_ARCH_8M_MAIN__ ) && (__ARM_ARCH_8M_MAIN__ == 1)) && \
       (!defined (__ARM_FEATURE_CMSE) || (__ARM_FEATURE_CMSE < 3)))
    // without main extensions, the non-secure PSPLIM is RAZ/WI
                #define __get_PSPLIM()            (0U)
        #else
                #define __get_PSPLIM()            (__arm_rsr("PSPLIM"))
        #endif

        #define __get_xPSR()                (__arm_rsr("xPSR"))

        #define __set_BASEPRI(VALUE)        (__arm_wsr("BASEPRI", (VALUE)))
        #define __set_BASEPRI_MAX(VALUE)    (__arm_wsr("BASEPRI_MAX", (VALUE)))
        #define __set_CONTROL(VALUE)        (__arm_wsr("CONTROL", (VALUE)))
        #define __set_FAULTMASK(VALUE)      (__arm_wsr("FAULTMASK", (VALUE)))
        #define __set_MSP(VALUE)            (__arm_wsr("MSP", (VALUE)))

        #if (!(defined (__ARM_ARCH_8M_MAIN__ ) && (__ARM_ARCH_8M_MAIN__ == 1)) && \
       (!defined (__ARM_FEATURE_CMSE) || (__ARM_FEATURE_CMSE < 3)))
    // without main extensions, the non-secure MSPLIM is RAZ/WI
                #define __set_MSPLIM(VALUE)       ((void)(VALUE))
        #else
                #define __set_MSPLIM(VALUE)       (__arm_wsr("MSPLIM", (VALUE)))
        #endif
        #define __set_PRIMASK(VALUE)        (__arm_wsr("PRIMASK", (VALUE)))
        #define __set_PSP(VALUE)            (__arm_wsr("PSP", (VALUE)))
        #if (!(defined (__ARM_ARCH_8M_MAIN__ ) && (__ARM_ARCH_8M_MAIN__ == 1)) && \
       (!defined (__ARM_FEATURE_CMSE) || (__ARM_FEATURE_CMSE < 3)))
    // without main extensions, the non-secure PSPLIM is RAZ/WI
                #define __set_PSPLIM(VALUE)       ((void)(VALUE))
        #else
                #define __set_PSPLIM(VALUE)       (__arm_wsr("PSPLIM", (VALUE)))
        #endif

        #define __TZ_get_CONTROL_NS()       (__arm_rsr("CONTROL_NS"))
        #define __TZ_set_CONTROL_NS(VALUE)  (__arm_wsr("CONTROL_NS", (VALUE)))
        #define __TZ_get_PSP_NS()           (__arm_rsr("PSP_NS"))
        #define __TZ_set_PSP_NS(VALUE)      (__arm_wsr("PSP_NS", (VALUE)))
        #define __TZ_get_MSP_NS()           (__arm_rsr("MSP_NS"))
        #define __TZ_set_MSP_NS(VALUE)      (__arm_wsr("MSP_NS", (VALUE)))
        #define __TZ_get_SP_NS()            (__arm_rsr("SP_NS"))
        #define __TZ_set_SP_NS(VALUE)       (__arm_wsr("SP_NS", (VALUE)))
        #define __TZ_get_PRIMASK_NS()       (__arm_rsr("PRIMASK_NS"))
        #define __TZ_set_PRIMASK_NS(VALUE)  (__arm_wsr("PRIMASK_NS", (VALUE)))
        #define __TZ_get_BASEPRI_NS()       (__arm_rsr("BASEPRI_NS"))
        #define __TZ_set_BASEPRI_NS(VALUE)  (__arm_wsr("BASEPRI_NS", (VALUE)))
        #define __TZ_get_FAULTMASK_NS()     (__arm_rsr("FAULTMASK_NS"))
        #define __TZ_set_FAULTMASK_NS(VALUE)(__arm_wsr("FAULTMASK_NS", (VALUE)))

        #if (!(defined (__ARM_ARCH_8M_MAIN__ ) && (__ARM_ARCH_8M_MAIN__ == 1)) && \
       (!defined (__ARM_FEATURE_CMSE) || (__ARM_FEATURE_CMSE < 3)))
    // without main extensions, the non-secure PSPLIM is RAZ/WI
                #define __TZ_get_PSPLIM_NS()      (0U)
                #define __TZ_set_PSPLIM_NS(VALUE) ((void)(VALUE))
        #else
                #define __TZ_get_PSPLIM_NS()      (__arm_rsr("PSPLIM_NS"))
                #define __TZ_set_PSPLIM_NS(VALUE) (__arm_wsr("PSPLIM_NS", (VALUE)))
        #endif

        #define __TZ_get_MSPLIM_NS()        (__arm_rsr("MSPLIM_NS"))
        #define __TZ_set_MSPLIM_NS(VALUE)   (__arm_wsr("MSPLIM_NS", (VALUE)))

        #define __NOP     __iar_builtin_no_operation

        #define __CLZ     __iar_builtin_CLZ
        #define __CLREX   __iar_builtin_CLREX

        #define __DMB     __iar_builtin_DMB
        #define __DSB     __iar_builtin_DSB
        #define __ISB     __iar_builtin_ISB

        #define __LDREXB  __iar_builtin_LDREXB
        #define __LDREXH  __iar_builtin_LDREXH
        #define __LDREXW  __iar_builtin_LDREX

        #define __RBIT    __iar_builtin_RBIT
        #define __REV     __iar_builtin_REV
        #define __REV16   __iar_builtin_REV16

        __IAR_FT int16_t __REVSH(int16_t val) {
                return (int16_t) __iar_builtin_REVSH(val);
        }

        #define __ROR     __iar_builtin_ROR
        #define __RRX     __iar_builtin_RRX

        #define __SEV     __iar_builtin_SEV

        #if !__IAR_M0_FAMILY
                #define __SSAT    __iar_builtin_SSAT
        #endif

        #define __STREXB  __iar_builtin_STREXB
        #define __STREXH  __iar_builtin_STREXH
        #define __STREXW  __iar_builtin_STREX

        #if !__IAR_M0_FAMILY
                #define __USAT    __iar_builtin_USAT
        #endif

        #define __WFE     __iar_builtin_WFE
        #define __WFI     __iar_builtin_WFI

        #if __ARM_MEDIA__
                #define __SADD8   __iar_builtin_SADD8
                #define __QADD8   __iar_builtin_QADD8
                #define __SHADD8  __iar_builtin_SHADD8
                #define __UADD8   __iar_builtin_UADD8
                #define __UQADD8  __iar_builtin_UQADD8
                #define __UHADD8  __iar_builtin_UHADD8
                #define __SSUB8   __iar_builtin_SSUB8
                #define __QSUB8   __iar_builtin_QSUB8
                #define __SHSUB8  __iar_builtin_SHSUB8
                #define __USUB8   __iar_builtin_USUB8
                #define __UQSUB8  __iar_builtin_UQSUB8
                #define __UHSUB8  __iar_builtin_UHSUB8
                #define __SADD16  __iar_builtin_SADD16
                #define __QADD16  __iar_builtin_QADD16
                #define __SHADD16 __iar_builtin_SHADD16
                #define __UADD16  __iar_builtin_UADD16
                #define __UQADD16 __iar_builtin_UQADD16
                #define __UHADD16 __iar_builtin_UHADD16
                #define __SSUB16  __iar_builtin_SSUB16
                #define __QSUB16  __iar_builtin_QSUB16
                #define __SHSUB16 __iar_builtin_SHSUB16
                #define __USUB16  __iar_builtin_USUB16
                #define __UQSUB16 __iar_builtin_UQSUB16
                #define __UHSUB16 __iar_builtin_UHSUB16
                #define __SASX    __iar_builtin_SASX
                #define __QASX    __iar_builtin_QASX
                #define __SHASX   __iar_builtin_SHASX
                #define __UASX    __iar_builtin_UASX
                #define __UQASX   __iar_builtin_UQASX
                #define __UHASX   __iar_builtin_UHASX
                #define __SSAX    __iar_builtin_SSAX
                #define __QSAX    __iar_builtin_QSAX
                #define __SHSAX   __iar_builtin_SHSAX
                #define __USAX    __iar_builtin_USAX
                #define __UQSAX   __iar_builtin_UQSAX
                #define __UHSAX   __iar_builtin_UHSAX
                #define __USAD8   __iar_builtin_USAD8
                #define __USADA8  __iar_builtin_USADA8
                #define __SSAT16  __iar_builtin_SSAT16
                #define __USAT16  __iar_builtin_USAT16
                #define __UXTB16  __iar_builtin_UXTB16
                #define __UXTAB16 __iar_builtin_UXTAB16
                #define __SXTB16  __iar_builtin_SXTB16
                #define __SXTAB16 __iar_builtin_SXTAB16
                #define __SMUAD   __iar_builtin_SMUAD
                #define __SMUADX  __iar_builtin_SMUADX
                #define __SMMLA   __iar_builtin_SMMLA
                #define __SMLAD   __iar_builtin_SMLAD
                #define __SMLADX  __iar_builtin_SMLADX
                #define __SMLALD  __iar_builtin_SMLALD
                #define __SMLALDX __iar_builtin_SMLALDX
                #define __SMUSD   __iar_builtin_SMUSD
                #define __SMUSDX  __iar_builtin_SMUSDX
                #define __SMLSD   __iar_builtin_SMLSD
                #define __SMLSDX  __iar_builtin_SMLSDX
                #define __SMLSLD  __iar_builtin_SMLSLD
                #define __SMLSLDX __iar_builtin_SMLSLDX
                #define __SEL     __iar_builtin_SEL
                #define __QADD    __iar_builtin_QADD
                #define __QSUB    __iar_builtin_QSUB
                #define __PKHBT   __iar_builtin_PKHBT
                #define __PKHTB   __iar_builtin_PKHTB
        #endif

#else /* __ICCARM_INTRINSICS_VERSION__ == 2 */

        #if __IAR_M0_FAMILY
   /* Avoid clash between intrinsics.h and arm_math.h when compiling for Cortex-M0. */
                #define __CLZ  __cmsis_iar_clz_not_active
                #define __SSAT __cmsis_iar_ssat_not_active
                #define __USAT __cmsis_iar_usat_not_active
                #define __RBIT __cmsis_iar_rbit_not_active
                #define __get_APSR  __cmsis_iar_get_APSR_not_active
        #endif

        #if (!((defined (__FPU_PRESENT) && (__FPU_PRESENT == 1U)) && \
         (defined (__FPU_USED   ) && (__FPU_USED    == 1U))     ))
                #define __get_FPSCR __cmsis_iar_get_FPSR_not_active
                #define __set_FPSCR __cmsis_iar_set_FPSR_not_active
        #endif

        #ifdef __INTRINSICS_INCLUDED
        #error intrinsics.h is already included previously!
        #endif

        #include <intrinsics.h>

        #if __IAR_M0_FAMILY
   /* Avoid clash between intrinsics.h and arm_math.h when compiling for Cortex-M0. */
                #undef __CLZ
                #undef __SSAT
                #undef __USAT
                #undef __RBIT
                #undef __get_APSR

                __STATIC_INLINE uint8_t __CLZ(uint32_t data)
                {
                        if (data == 0U) { return 32U; }

                        uint32_t count = 0U;
                        uint32_t mask = 0x80000000U;

                        while ((data & mask) == 0U)
                        {
        count += 1U;
        mask = mask >> 1U;
                        }
                        return count;
                }

                __STATIC_INLINE uint32_t __RBIT(uint32_t v)
                {
                        uint8_t sc = 31U;
                        uint32_t r = v;
                        for (v >>= 1U; v; v >>= 1U)
                        {
        r <<= 1U;
        r |= v & 1U;
        sc--;
                        }
                        return (r << sc);
                }

                __STATIC_INLINE  uint32_t __get_APSR(void)
                {
                        uint32_t res;
                        __asm("MRS      %0,APSR" : "=r" (res));
                        return res;
                }

        #endif

        #if (!((defined (__FPU_PRESENT) && (__FPU_PRESENT == 1U)) && \
         (defined (__FPU_USED   ) && (__FPU_USED    == 1U))     ))
                #undef __get_FPSCR
                #undef __set_FPSCR
                #define __get_FPSCR()       (0)
                #define __set_FPSCR(VALUE)  ((void)VALUE)
        #endif

        #pragma diag_suppress=Pe940
        #pragma diag_suppress=Pe177

        #define __enable_irq    __enable_interrupt
        #define __disable_irq   __disable_interrupt
        #define __NOP           __no_operation

        #define __get_xPSR      __get_PSR

        #if (!defined(__ARM_ARCH_6M__) || __ARM_ARCH_6M__==0)

                __IAR_FT uint32_t __LDREXW(uint32_t volatile *ptr)
                {
                        return __LDREX((unsigned long *)ptr);
                }

                __IAR_FT uint32_t __STREXW(uint32_t value, uint32_t volatile *ptr)
                {
                        return __STREX(value, (unsigned long *)ptr);
                }
        #endif

  /* __CORTEX_M is defined in core_cm0.h, core_cm3.h and core_cm4.h. */
        #if (__CORTEX_M >= 0x03)

                __IAR_FT uint32_t __RRX(uint32_t value)
                {
                        uint32_t result;
                        __ASM("RRX      %0, %1" : "=r"(result) : "r" (value) : "cc");
                        return(result);
                }

                __IAR_FT void __set_BASEPRI_MAX(uint32_t value)
                {
                        __asm volatile("MSR      BASEPRI_MAX,%0"::"r" (value));
                }

                #define __enable_fault_irq  __enable_fiq
                #define __disable_fault_irq __disable_fiq

        #endif /* (__CORTEX_M >= 0x03) */

        __IAR_FT uint32_t __ROR(uint32_t op1, uint32_t op2)
        {
                return (op1 >> op2) | (op1 << ((sizeof(op1)*8)-op2));
        }

        #if ((defined (__ARM_ARCH_8M_MAIN__ ) && (__ARM_ARCH_8M_MAIN__ == 1)) || \
       (defined (__ARM_ARCH_8M_BASE__ ) && (__ARM_ARCH_8M_BASE__ == 1))    )

   __IAR_FT uint32_t __get_MSPLIM(void)
                {
                        uint32_t res;
                #if (!(defined (__ARM_ARCH_8M_MAIN__ ) && (__ARM_ARCH_8M_MAIN__ == 1)) && \
         (!defined (__ARM_FEATURE_CMSE  ) || (__ARM_FEATURE_CMSE   < 3)))
      // without main extensions, the non-secure MSPLIM is RAZ/WI
                        res = 0U;
                #else
                        __asm volatile("MRS      %0,MSPLIM" : "=r" (res));
                #endif
                        return res;
                }

                __IAR_FT void   __set_MSPLIM(uint32_t value)
                {
                #if (!(defined (__ARM_ARCH_8M_MAIN__ ) && (__ARM_ARCH_8M_MAIN__ == 1)) && \
         (!defined (__ARM_FEATURE_CMSE  ) || (__ARM_FEATURE_CMSE   < 3)))
      // without main extensions, the non-secure MSPLIM is RAZ/WI
      (void)value;
                #else
                        __asm volatile("MSR      MSPLIM,%0" :: "r" (value));
                #endif
                }

                __IAR_FT uint32_t __get_PSPLIM(void)
                {
                        uint32_t res;
                #if (!(defined (__ARM_ARCH_8M_MAIN__ ) && (__ARM_ARCH_8M_MAIN__ == 1)) && \
         (!defined (__ARM_FEATURE_CMSE  ) || (__ARM_FEATURE_CMSE   < 3)))
      // without main extensions, the non-secure PSPLIM is RAZ/WI
                        res = 0U;
                #else
                        __asm volatile("MRS      %0,PSPLIM" : "=r" (res));
                #endif
                        return res;
                }

                __IAR_FT void   __set_PSPLIM(uint32_t value)
                {
                #if (!(defined (__ARM_ARCH_8M_MAIN__ ) && (__ARM_ARCH_8M_MAIN__ == 1)) && \
         (!defined (__ARM_FEATURE_CMSE  ) || (__ARM_FEATURE_CMSE   < 3)))
      // without main extensions, the non-secure PSPLIM is RAZ/WI
      (void)value;
                #else
                        __asm volatile("MSR      PSPLIM,%0" :: "r" (value));
                #endif
                }

                __IAR_FT uint32_t __TZ_get_CONTROL_NS(void)
                {
                        uint32_t res;
                        __asm volatile("MRS      %0,CONTROL_NS" : "=r" (res));
                        return res;
                }

                __IAR_FT void   __TZ_set_CONTROL_NS(uint32_t value)
                {
                        __asm volatile("MSR      CONTROL_NS,%0" :: "r" (value));
                }

                __IAR_FT uint32_t   __TZ_get_PSP_NS(void)
                {
                        uint32_t res;
                        __asm volatile("MRS      %0,PSP_NS" : "=r" (res));
                        return res;
                }

                __IAR_FT void   __TZ_set_PSP_NS(uint32_t value)
                {
                        __asm volatile("MSR      PSP_NS,%0" :: "r" (value));
                }

                __IAR_FT uint32_t   __TZ_get_MSP_NS(void)
                {
                        uint32_t res;
                        __asm volatile("MRS      %0,MSP_NS" : "=r" (res));
                        return res;
                }

                __IAR_FT void   __TZ_set_MSP_NS(uint32_t value)
                {
                        __asm volatile("MSR      MSP_NS,%0" :: "r" (value));
                }

                __IAR_FT uint32_t   __TZ_get_SP_NS(void)
                {
                        uint32_t res;
                        __asm volatile("MRS      %0,SP_NS" : "=r" (res));
                        return res;
                }
                __IAR_FT void   __TZ_set_SP_NS(uint32_t value)
                {
                        __asm volatile("MSR      SP_NS,%0" :: "r" (value));
                }

                __IAR_FT uint32_t   __TZ_get_PRIMASK_NS(void)
                {
                        uint32_t res;
                        __asm volatile("MRS      %0,PRIMASK_NS" : "=r" (res));
                        return res;
                }

                __IAR_FT void   __TZ_set_PRIMASK_NS(uint32_t value)
                {
                        __asm volatile("MSR      PRIMASK_NS,%0" :: "r" (value));
                }

                __IAR_FT uint32_t   __TZ_get_BASEPRI_NS(void)
                {
                        uint32_t res;
                        __asm volatile("MRS      %0,BASEPRI_NS" : "=r" (res));
                        return res;
                }

                __IAR_FT void   __TZ_set_BASEPRI_NS(uint32_t value)
                {
                        __asm volatile("MSR      BASEPRI_NS,%0" :: "r" (value));
                }

                __IAR_FT uint32_t   __TZ_get_FAULTMASK_NS(void)
                {
                        uint32_t res;
                        __asm volatile("MRS      %0,FAULTMASK_NS" : "=r" (res));
                        return res;
                }

                __IAR_FT void   __TZ_set_FAULTMASK_NS(uint32_t value)
                {
                        __asm volatile("MSR      FAULTMASK_NS,%0" :: "r" (value));
                }

                __IAR_FT uint32_t   __TZ_get_PSPLIM_NS(void)
                {
                        uint32_t res;
                #if (!(defined (__ARM_ARCH_8M_MAIN__ ) && (__ARM_ARCH_8M_MAIN__ == 1)) && \
         (!defined (__ARM_FEATURE_CMSE  ) || (__ARM_FEATURE_CMSE   < 3)))
      // without main extensions, the non-secure PSPLIM is RAZ/WI
                        res = 0U;
                #else
                        __asm volatile("MRS      %0,PSPLIM_NS" : "=r" (res));
                #endif
                        return res;
                }

                __IAR_FT void   __TZ_set_PSPLIM_NS(uint32_t value)
                {
                #if (!(defined (__ARM_ARCH_8M_MAIN__ ) && (__ARM_ARCH_8M_MAIN__ == 1)) && \
         (!defined (__ARM_FEATURE_CMSE  ) || (__ARM_FEATURE_CMSE   < 3)))
      // without main extensions, the non-secure PSPLIM is RAZ/WI
      (void)value;
                #else
                        __asm volatile("MSR      PSPLIM_NS,%0" :: "r" (value));
                #endif
                }

                __IAR_FT uint32_t   __TZ_get_MSPLIM_NS(void)
                {
                        uint32_t res;
                        __asm volatile("MRS      %0,MSPLIM_NS" : "=r" (res));
                        return res;
                }

                __IAR_FT void   __TZ_set_MSPLIM_NS(uint32_t value)
                {
                        __asm volatile("MSR      MSPLIM_NS,%0" :: "r" (value));
                }

        #endif /* __ARM_ARCH_8M_MAIN__ or __ARM_ARCH_8M_BASE__ */

#endif   /* __ICCARM_INTRINSICS_VERSION__ == 2 */

#define __BKPT(value)    __asm volatile ("BKPT     %0" : : "i"(value))

#if __IAR_M0_FAMILY
        __STATIC_INLINE int32_t __SSAT(int32_t val, uint32_t sat)
        {
                if ((sat >= 1U) && (sat <= 32U))
                {
                        const int32_t max = (int32_t)((1U << (sat - 1U)) - 1U);
                        const int32_t min = -1 - max ;
                        if (val > max)
                        {
        return max;
                        }
                        else if (val < min)
                        {
        return min;
                        }
                }
                return val;
        }

        __STATIC_INLINE uint32_t __USAT(int32_t val, uint32_t sat)
        {
                if (sat <= 31U)
                {
                        const uint32_t max = ((1U << sat) - 1U);
                        if (val > (int32_t)max)
                        {
        return max;
                        }
                        else if (val < 0)
                        {
        return 0U;
                        }
                }
                return (uint32_t)val;
        }
#endif

#if (__CORTEX_M >= 0x03)   /* __CORTEX_M is defined in core_cm0.h, core_cm3.h and core_cm4.h. */

        __IAR_FT uint8_t __LDRBT(volatile uint8_t *addr)
        {
                uint32_t res;
                __ASM("LDRBT %0, [%1]" : "=r" (res) : "r" (addr) : "memory");
                return ((uint8_t)res);
        }

        __IAR_FT uint16_t __LDRHT(volatile uint16_t *addr)
        {
                uint32_t res;
                __ASM("LDRHT %0, [%1]" : "=r" (res) : "r" (addr) : "memory");
                return ((uint16_t)res);
        }

        __IAR_FT uint32_t __LDRT(volatile uint32_t *addr)
        {
                uint32_t res;
                __ASM("LDRT %0, [%1]" : "=r" (res) : "r" (addr) : "memory");
                return res;
        }

        __IAR_FT void __STRBT(uint8_t value, volatile uint8_t *addr)
        {
                __ASM("STRBT %1, [%0]" : : "r" (addr), "r" ((uint32_t)value) : "memory");
        }

        __IAR_FT void __STRHT(uint16_t value, volatile uint16_t *addr)
        {
                __ASM("STRHT %1, [%0]" : : "r" (addr), "r" ((uint32_t)value) : "memory");
        }

        __IAR_FT void __STRT(uint32_t value, volatile uint32_t *addr)
        {
                __ASM("STRT %1, [%0]" : : "r" (addr), "r" (value) : "memory");
        }

#endif /* (__CORTEX_M >= 0x03) */

#if ((defined (__ARM_ARCH_8M_MAIN__ ) && (__ARM_ARCH_8M_MAIN__ == 1)) || \
     (defined (__ARM_ARCH_8M_BASE__ ) && (__ARM_ARCH_8M_BASE__ == 1))    )

        __IAR_FT uint8_t __LDAB(volatile uint8_t *ptr)
        {
                uint32_t res;
                __ASM volatile ("LDAB %0, [%1]" : "=r" (res) : "r" (ptr) : "memory");
                return ((uint8_t)res);
        }

        __IAR_FT uint16_t __LDAH(volatile uint16_t *ptr)
        {
                uint32_t res;
                __ASM volatile ("LDAH %0, [%1]" : "=r" (res) : "r" (ptr) : "memory");
                return ((uint16_t)res);
        }

        __IAR_FT uint32_t __LDA(volatile uint32_t *ptr)
        {
                uint32_t res;
                __ASM volatile ("LDA %0, [%1]" : "=r" (res) : "r" (ptr) : "memory");
                return res;
        }

        __IAR_FT void __STLB(uint8_t value, volatile uint8_t *ptr)
        {
                __ASM volatile ("STLB %1, [%0]" :: "r" (ptr), "r" (value) : "memory");
        }

        __IAR_FT void __STLH(uint16_t value, volatile uint16_t *ptr)
        {
                __ASM volatile ("STLH %1, [%0]" :: "r" (ptr), "r" (value) : "memory");
        }

        __IAR_FT void __STL(uint32_t value, volatile uint32_t *ptr)
        {
                __ASM volatile ("STL %1, [%0]" :: "r" (ptr), "r" (value) : "memory");
        }

        __IAR_FT uint8_t __LDAEXB(volatile uint8_t *ptr)
        {
                uint32_t res;
                __ASM volatile ("LDAEXB %0, [%1]" : "=r" (res) : "r" (ptr) : "memory");
                return ((uint8_t)res);
        }

        __IAR_FT uint16_t __LDAEXH(volatile uint16_t *ptr)
        {
                uint32_t res;
                __ASM volatile ("LDAEXH %0, [%1]" : "=r" (res) : "r" (ptr) : "memory");
                return ((uint16_t)res);
        }

        __IAR_FT uint32_t __LDAEX(volatile uint32_t *ptr)
        {
                uint32_t res;
                __ASM volatile ("LDAEX %0, [%1]" : "=r" (res) : "r" (ptr) : "memory");
                return res;
        }

        __IAR_FT uint32_t __STLEXB(uint8_t value, volatile uint8_t *ptr)
        {
                uint32_t res;
                __ASM volatile ("STLEXB %0, %2, [%1]" : "=r" (res) : "r" (ptr), "r" (value) : "memory");
                return res;
        }

        __IAR_FT uint32_t __STLEXH(uint16_t value, volatile uint16_t *ptr)
        {
                uint32_t res;
                __ASM volatile ("STLEXH %0, %2, [%1]" : "=r" (res) : "r" (ptr), "r" (value) : "memory");
                return res;
        }

        __IAR_FT uint32_t __STLEX(uint32_t value, volatile uint32_t *ptr)
        {
                uint32_t res;
                __ASM volatile ("STLEX %0, %2, [%1]" : "=r" (res) : "r" (ptr), "r" (value) : "memory");
                return res;
        }

#endif /* __ARM_ARCH_8M_MAIN__ or __ARM_ARCH_8M_BASE__ */

#undef __IAR_FT
#undef __IAR_M0_FAMILY
#undef __ICCARM_V8

#pragma diag_default=Pe940
#pragma diag_default=Pe177

#endif /* __CMSIS_ICCARM_H__ */

/*
 * TI Arm Compiler
 */
#elif defined ( __TI_ARM__ )
        #include <cmsis_ccs.h>

        #ifndef   __ASM
                #define __ASM                                  __asm
        #endif
        #ifndef   __INLINE
                #define __INLINE                               inline
        #endif
        #ifndef   __STATIC_INLINE
                #define __STATIC_INLINE                        static inline
        #endif
        #ifndef   __STATIC_FORCEINLINE
                #define __STATIC_FORCEINLINE                   __STATIC_INLINE
        #endif
        #ifndef   __NO_RETURN
                #define __NO_RETURN                            __attribute__((noreturn))
        #endif
        #ifndef   __USED
                #define __USED                                 __attribute__((used))
        #endif
        #ifndef   __WEAK
                #define __WEAK                                 __attribute__((weak))
        #endif
        #ifndef   __PACKED
                #define __PACKED                               __attribute__((packed))
        #endif
        #ifndef   __PACKED_STRUCT
                #define __PACKED_STRUCT                        struct __attribute__((packed))
        #endif
        #ifndef   __PACKED_UNION
                #define __PACKED_UNION                         union __attribute__((packed))
        #endif
        #ifndef   __UNALIGNED_UINT32        /* deprecated */
                struct __attribute__((packed)) T_UINT32 { uint32_t v; };
                #define __UNALIGNED_UINT32(x)                  (((struct T_UINT32 *)(x))->v)
        #endif
        #ifndef   __UNALIGNED_UINT16_WRITE
                __PACKED_STRUCT T_UINT16_WRITE { uint16_t v; };
                #define __UNALIGNED_UINT16_WRITE(addr, val)    (void)((((struct T_UINT16_WRITE *)(void*)(addr))->v) = (val))
        #endif
        #ifndef   __UNALIGNED_UINT16_READ
                __PACKED_STRUCT T_UINT16_READ { uint16_t v; };
                #define __UNALIGNED_UINT16_READ(addr)          (((const struct T_UINT16_READ *)(const void *)(addr))->v)
        #endif
        #ifndef   __UNALIGNED_UINT32_WRITE
                __PACKED_STRUCT T_UINT32_WRITE { uint32_t v; };
                #define __UNALIGNED_UINT32_WRITE(addr, val)    (void)((((struct T_UINT32_WRITE *)(void *)(addr))->v) = (val))
        #endif
        #ifndef   __UNALIGNED_UINT32_READ
                __PACKED_STRUCT T_UINT32_READ { uint32_t v; };
                #define __UNALIGNED_UINT32_READ(addr)          (((const struct T_UINT32_READ *)(const void *)(addr))->v)
        #endif
        #ifndef   __ALIGNED
                #define __ALIGNED(x)                           __attribute__((aligned(x)))
        #endif
        #ifndef   __RESTRICT
                #define __RESTRICT                             __restrict
        #endif
        #ifndef   __COMPILER_BARRIER
                #warning No compiler specific solution for __COMPILER_BARRIER. __COMPILER_BARRIER is ignored.
                #define __COMPILER_BARRIER()                   (void)0
        #endif

/*
 * TASKING Compiler
 */
#elif defined ( __TASKING__ )
  /*
   * The CMSIS functions have been implemented as intrinsics in the compiler.
   * Please use "carm -?i" to get an up to date list of all intrinsics,
   * Including the CMSIS ones.
   */

        #ifndef   __ASM
                #define __ASM                                  __asm
        #endif
        #ifndef   __INLINE
                #define __INLINE                               inline
        #endif
        #ifndef   __STATIC_INLINE
                #define __STATIC_INLINE                        static inline
        #endif
        #ifndef   __STATIC_FORCEINLINE
                #define __STATIC_FORCEINLINE                   __STATIC_INLINE
        #endif
        #ifndef   __NO_RETURN
                #define __NO_RETURN                            __attribute__((noreturn))
        #endif
        #ifndef   __USED
                #define __USED                                 __attribute__((used))
        #endif
        #ifndef   __WEAK
                #define __WEAK                                 __attribute__((weak))
        #endif
        #ifndef   __PACKED
                #define __PACKED                               __packed__
        #endif
        #ifndef   __PACKED_STRUCT
                #define __PACKED_STRUCT                        struct __packed__
        #endif
        #ifndef   __PACKED_UNION
                #define __PACKED_UNION                         union __packed__
        #endif
        #ifndef   __UNALIGNED_UINT32        /* deprecated */
                struct __packed__ T_UINT32 { uint32_t v; };
                #define __UNALIGNED_UINT32(x)                  (((struct T_UINT32 *)(x))->v)
        #endif
        #ifndef   __UNALIGNED_UINT16_WRITE
                __PACKED_STRUCT T_UINT16_WRITE { uint16_t v; };
                #define __UNALIGNED_UINT16_WRITE(addr, val)    (void)((((struct T_UINT16_WRITE *)(void *)(addr))->v) = (val))
        #endif
        #ifndef   __UNALIGNED_UINT16_READ
                __PACKED_STRUCT T_UINT16_READ { uint16_t v; };
                #define __UNALIGNED_UINT16_READ(addr)          (((const struct T_UINT16_READ *)(const void *)(addr))->v)
        #endif
        #ifndef   __UNALIGNED_UINT32_WRITE
                __PACKED_STRUCT T_UINT32_WRITE { uint32_t v; };
                #define __UNALIGNED_UINT32_WRITE(addr, val)    (void)((((struct T_UINT32_WRITE *)(void *)(addr))->v) = (val))
        #endif
        #ifndef   __UNALIGNED_UINT32_READ
                __PACKED_STRUCT T_UINT32_READ { uint32_t v; };
                #define __UNALIGNED_UINT32_READ(addr)          (((const struct T_UINT32_READ *)(const void *)(addr))->v)
        #endif
        #ifndef   __ALIGNED
                #define __ALIGNED(x)              __align(x)
        #endif
        #ifndef   __RESTRICT
                #warning No compiler specific solution for __RESTRICT. __RESTRICT is ignored.
                #define __RESTRICT
        #endif
        #ifndef   __COMPILER_BARRIER
                #warning No compiler specific solution for __COMPILER_BARRIER. __COMPILER_BARRIER is ignored.
                #define __COMPILER_BARRIER()                   (void)0
        #endif

/*
 * COSMIC Compiler
 */
#elif defined ( __CSMC__ )
   #include <cmsis_csm.h>

 #ifndef   __ASM
                #define __ASM                                  _asm
        #endif
        #ifndef   __INLINE
                #define __INLINE                               inline
        #endif
        #ifndef   __STATIC_INLINE
                #define __STATIC_INLINE                        static inline
        #endif
        #ifndef   __STATIC_FORCEINLINE
                #define __STATIC_FORCEINLINE                   __STATIC_INLINE
        #endif
        #ifndef   __NO_RETURN
    // NO RETURN is automatically detected hence no warning here
                #define __NO_RETURN
        #endif
        #ifndef   __USED
                #warning No compiler specific solution for __USED. __USED is ignored.
                #define __USED
        #endif
        #ifndef   __WEAK
                #define __WEAK                                 __weak
        #endif
        #ifndef   __PACKED
                #define __PACKED                               @packed
        #endif
        #ifndef   __PACKED_STRUCT
                #define __PACKED_STRUCT                        @packed struct
        #endif
        #ifndef   __PACKED_UNION
                #define __PACKED_UNION                         @packed union
        #endif
        #ifndef   __UNALIGNED_UINT32        /* deprecated */
    @packed struct T_UINT32 { uint32_t v; };
                #define __UNALIGNED_UINT32(x)                  (((struct T_UINT32 *)(x))->v)
        #endif
        #ifndef   __UNALIGNED_UINT16_WRITE
                __PACKED_STRUCT T_UINT16_WRITE { uint16_t v; };
                #define __UNALIGNED_UINT16_WRITE(addr, val)    (void)((((struct T_UINT16_WRITE *)(void *)(addr))->v) = (val))
        #endif
        #ifndef   __UNALIGNED_UINT16_READ
                __PACKED_STRUCT T_UINT16_READ { uint16_t v; };
                #define __UNALIGNED_UINT16_READ(addr)          (((const struct T_UINT16_READ *)(const void *)(addr))->v)
        #endif
        #ifndef   __UNALIGNED_UINT32_WRITE
                __PACKED_STRUCT T_UINT32_WRITE { uint32_t v; };
                #define __UNALIGNED_UINT32_WRITE(addr, val)    (void)((((struct T_UINT32_WRITE *)(void *)(addr))->v) = (val))
        #endif
        #ifndef   __UNALIGNED_UINT32_READ
                __PACKED_STRUCT T_UINT32_READ { uint32_t v; };
                #define __UNALIGNED_UINT32_READ(addr)          (((const struct T_UINT32_READ *)(const void *)(addr))->v)
        #endif
        #ifndef   __ALIGNED
                #warning No compiler specific solution for __ALIGNED. __ALIGNED is ignored.
                #define __ALIGNED(x)
        #endif
        #ifndef   __RESTRICT
                #warning No compiler specific solution for __RESTRICT. __RESTRICT is ignored.
                #define __RESTRICT
        #endif
        #ifndef   __COMPILER_BARRIER
                #warning No compiler specific solution for __COMPILER_BARRIER. __COMPILER_BARRIER is ignored.
                #define __COMPILER_BARRIER()                   (void)0
        #endif

#else
        #error Unknown compiler.
#endif

#endif /* __CMSIS_COMPILER_H */

#ifdef __cplusplus
}
#endif

#endif /* __CORE_CM4_H_GENERIC */

#ifndef __CMSIS_GENERIC

#ifndef __CORE_CM4_H_DEPENDANT
#define __CORE_CM4_H_DEPENDANT

#ifdef __cplusplus
 extern "C" {
#endif

/* check device defines and use defaults */
#if defined __CHECK_DEVICE_DEFINES
        #ifndef __CM4_REV
                #define __CM4_REV               0x0000U
                #warning "__CM4_REV not defined in device header file; using default!"
        #endif

        #ifndef __FPU_PRESENT
                #define __FPU_PRESENT             0U
                #warning "__FPU_PRESENT not defined in device header file; using default!"
        #endif

        #ifndef __MPU_PRESENT
                #define __MPU_PRESENT             0U
                #warning "__MPU_PRESENT not defined in device header file; using default!"
        #endif

        #ifndef __NVIC_PRIO_BITS
                #define __NVIC_PRIO_BITS          3U
                #warning "__NVIC_PRIO_BITS not defined in device header file; using default!"
        #endif

        #ifndef __Vendor_SysTickConfig
                #define __Vendor_SysTickConfig    0U
                #warning "__Vendor_SysTickConfig not defined in device header file; using default!"
        #endif
#endif

/* IO definitions (access restrictions to peripheral registers) */

#ifdef __cplusplus
        #define   __I     volatile    /* Defines 'read only' permissions */
#else
        #define   __I     volatile const    /* Defines 'read only' permissions */
#endif
#define     __O     volatile    /* Defines 'write only' permissions */
#define     __IO    volatile    /* Defines 'read / write' permissions */

/* following defines should be used for structure members */
#define     __IM     volatile const
#define     __OM     volatile
#define     __IOM    volatile

/*******************************************************************************
 *                 Register Abstraction
  Core Register contain:
  - Core Register
  - Core NVIC Register
  - Core SCB Register
  - Core SysTick Register
  - Core Debug Register
  - Core MPU Register
  - Core FPU Register
 ******************************************************************************/

typedef union
{
        struct
        {
                uint32_t _reserved0:16;    /* bit:  0..15  Reserved */
                uint32_t GE:4;    /* bit: 16..19  Greater than or Equal flags */
                uint32_t _reserved1:7;    /* bit: 20..26  Reserved */
                uint32_t Q:1;    /* bit:     27  Saturation condition flag */
                uint32_t V:1;    /* bit:     28  Overflow condition code flag */
                uint32_t C:1;    /* bit:     29  Carry condition code flag */
                uint32_t Z:1;    /* bit:     30  Zero condition code flag */
                uint32_t N:1;    /* bit:     31  Negative condition code flag */
        } b;    /* Structure used for bit  access */
        uint32_t w;    /* Type      used for word access */
} APSR_Type;

/* APSR Register Definitions */
#define APSR_N_Pos                         31U    /* APSR: N Position */
#define APSR_N_Msk                         (1UL << APSR_N_Pos)    /* APSR: N Mask */

#define APSR_Z_Pos                         30U    /* APSR: Z Position */
#define APSR_Z_Msk                         (1UL << APSR_Z_Pos)    /* APSR: Z Mask */

#define APSR_C_Pos                         29U    /* APSR: C Position */
#define APSR_C_Msk                         (1UL << APSR_C_Pos)    /* APSR: C Mask */

#define APSR_V_Pos                         28U    /* APSR: V Position */
#define APSR_V_Msk                         (1UL << APSR_V_Pos)    /* APSR: V Mask */

#define APSR_Q_Pos                         27U    /* APSR: Q Position */
#define APSR_Q_Msk                         (1UL << APSR_Q_Pos)    /* APSR: Q Mask */

#define APSR_GE_Pos                        16U    /* APSR: GE Position */
#define APSR_GE_Msk                        (0xFUL << APSR_GE_Pos)    /* APSR: GE Mask */

typedef union
{
        struct
        {
                uint32_t ISR:9;    /* bit:  0.. 8  Exception number */
                uint32_t _reserved0:23;    /* bit:  9..31  Reserved */
        } b;    /* Structure used for bit  access */
        uint32_t w;    /* Type      used for word access */
} IPSR_Type;

/* IPSR Register Definitions */
#define IPSR_ISR_Pos                        0U    /* IPSR: ISR Position */
#define IPSR_ISR_Msk                       (0x1FFUL /*<< IPSR_ISR_Pos*/)

typedef union
{
        struct
        {
                uint32_t ISR:9;    /* bit:  0.. 8  Exception number */
                uint32_t _reserved0:1;    /* bit:      9  Reserved */
                uint32_t ICI_IT_1:6;    /* bit: 10..15  ICI/IT part 1 */
                uint32_t GE:4;    /* bit: 16..19  Greater than or Equal flags */
                uint32_t _reserved1:4;    /* bit: 20..23  Reserved */
                uint32_t T:1;    /* bit:     24  Thumb bit */
                uint32_t ICI_IT_2:2;    /* bit: 25..26  ICI/IT part 2 */
                uint32_t Q:1;    /* bit:     27  Saturation condition flag */
                uint32_t V:1;    /* bit:     28  Overflow condition code flag */
                uint32_t C:1;    /* bit:     29  Carry condition code flag */
                uint32_t Z:1;    /* bit:     30  Zero condition code flag */
                uint32_t N:1;    /* bit:     31  Negative condition code flag */
        } b;    /* Structure used for bit  access */
        uint32_t w;    /* Type      used for word access */
} xPSR_Type;

/* xPSR Register Definitions */
#define xPSR_N_Pos                         31U    /* xPSR: N Position */
#define xPSR_N_Msk                         (1UL << xPSR_N_Pos)    /* xPSR: N Mask */

#define xPSR_Z_Pos                         30U    /* xPSR: Z Position */
#define xPSR_Z_Msk                         (1UL << xPSR_Z_Pos)    /* xPSR: Z Mask */

#define xPSR_C_Pos                         29U    /* xPSR: C Position */
#define xPSR_C_Msk                         (1UL << xPSR_C_Pos)    /* xPSR: C Mask */

#define xPSR_V_Pos                         28U    /* xPSR: V Position */
#define xPSR_V_Msk                         (1UL << xPSR_V_Pos)    /* xPSR: V Mask */

#define xPSR_Q_Pos                         27U    /* xPSR: Q Position */
#define xPSR_Q_Msk                         (1UL << xPSR_Q_Pos)    /* xPSR: Q Mask */

#define xPSR_ICI_IT_2_Pos                  25U    /* xPSR: ICI/IT part 2 Position */
#define xPSR_ICI_IT_2_Msk                  (3UL << xPSR_ICI_IT_2_Pos)    /* xPSR: ICI/IT part 2 Mask */

#define xPSR_T_Pos                         24U    /* xPSR: T Position */
#define xPSR_T_Msk                         (1UL << xPSR_T_Pos)    /* xPSR: T Mask */

#define xPSR_GE_Pos                        16U    /* xPSR: GE Position */
#define xPSR_GE_Msk                        (0xFUL << xPSR_GE_Pos)    /* xPSR: GE Mask */

#define xPSR_ICI_IT_1_Pos                  10U    /* xPSR: ICI/IT part 1 Position */
#define xPSR_ICI_IT_1_Msk                  (0x3FUL << xPSR_ICI_IT_1_Pos)    /* xPSR: ICI/IT part 1 Mask */

#define xPSR_ISR_Pos                        0U    /* xPSR: ISR Position */
#define xPSR_ISR_Msk                       (0x1FFUL /*<< xPSR_ISR_Pos*/)

typedef union
{
        struct
        {
                uint32_t nPRIV:1;    /* bit:      0  Execution privilege in Thread mode */
                uint32_t SPSEL:1;    /* bit:      1  Stack to be used */
                uint32_t FPCA:1;    /* bit:      2  FP extension active flag */
                uint32_t _reserved0:29;    /* bit:  3..31  Reserved */
        } b;    /* Structure used for bit  access */
        uint32_t w;    /* Type      used for word access */
} CONTROL_Type;

/* CONTROL Register Definitions */
#define CONTROL_FPCA_Pos                    2U    /* CONTROL: FPCA Position */
#define CONTROL_FPCA_Msk                   (1UL << CONTROL_FPCA_Pos)    /* CONTROL: FPCA Mask */

#define CONTROL_SPSEL_Pos                   1U    /* CONTROL: SPSEL Position */
#define CONTROL_SPSEL_Msk                  (1UL << CONTROL_SPSEL_Pos)    /* CONTROL: SPSEL Mask */

#define CONTROL_nPRIV_Pos                   0U    /* CONTROL: nPRIV Position */
#define CONTROL_nPRIV_Msk                  (1UL /*<< CONTROL_nPRIV_Pos*/)

typedef struct
{
        __IOM uint32_t ISER[8U];    /* Offset: 0x000 (R/W)  Interrupt Set Enable Register */
        uint32_t RESERVED0[24U];
        __IOM uint32_t ICER[8U];    /* Offset: 0x080 (R/W)  Interrupt Clear Enable Register */
        uint32_t RESERVED1[24U];
        __IOM uint32_t ISPR[8U];    /* Offset: 0x100 (R/W)  Interrupt Set Pending Register */
        uint32_t RESERVED2[24U];
        __IOM uint32_t ICPR[8U];    /* Offset: 0x180 (R/W)  Interrupt Clear Pending Register */
        uint32_t RESERVED3[24U];
        __IOM uint32_t IABR[8U];    /* Offset: 0x200 (R/W)  Interrupt Active bit Register */
        uint32_t RESERVED4[56U];
        __IOM uint8_t  IP[240U];    /* Offset: 0x300 (R/W)  Interrupt Priority Register (8Bit wide) */
        uint32_t RESERVED5[644U];
        __OM  uint32_t STIR;    /* Offset: 0xE00 ( /W)  Software Trigger Interrupt Register */
}  NVIC_Type;

/* Software Triggered Interrupt Register Definitions */
#define NVIC_STIR_INTID_Pos                 0U    /* STIR: INTLINESNUM Position */
#define NVIC_STIR_INTID_Msk                (0x1FFUL /*<< NVIC_STIR_INTID_Pos*/)

typedef struct
{
        __IM  uint32_t CPUID;    /* Offset: 0x000 (R/ )  CPUID Base Register */
        __IOM uint32_t ICSR;    /* Offset: 0x004 (R/W)  Interrupt Control and State Register */
        __IOM uint32_t VTOR;    /* Offset: 0x008 (R/W)  Vector Table Offset Register */
        __IOM uint32_t AIRCR;    /* Offset: 0x00C (R/W)  Application Interrupt and Reset Control Register */
        __IOM uint32_t SCR;    /* Offset: 0x010 (R/W)  System Control Register */
        __IOM uint32_t CCR;    /* Offset: 0x014 (R/W)  Configuration Control Register */
        __IOM uint8_t  SHP[12U];    /* Offset: 0x018 (R/W)  System Handlers Priority Registers (4-7, 8-11, 12-15) */
        __IOM uint32_t SHCSR;    /* Offset: 0x024 (R/W)  System Handler Control and State Register */
        __IOM uint32_t CFSR;    /* Offset: 0x028 (R/W)  Configurable Fault Status Register */
        __IOM uint32_t HFSR;    /* Offset: 0x02C (R/W)  HardFault Status Register */
        __IOM uint32_t DFSR;    /* Offset: 0x030 (R/W)  Debug Fault Status Register */
        __IOM uint32_t MMFAR;    /* Offset: 0x034 (R/W)  MemManage Fault Address Register */
        __IOM uint32_t BFAR;    /* Offset: 0x038 (R/W)  BusFault Address Register */
        __IOM uint32_t AFSR;    /* Offset: 0x03C (R/W)  Auxiliary Fault Status Register */
        __IM  uint32_t PFR[2U];    /* Offset: 0x040 (R/ )  Processor Feature Register */
        __IM  uint32_t DFR;    /* Offset: 0x048 (R/ )  Debug Feature Register */
        __IM  uint32_t ADR;    /* Offset: 0x04C (R/ )  Auxiliary Feature Register */
        __IM  uint32_t MMFR[4U];    /* Offset: 0x050 (R/ )  Memory Model Feature Register */
        __IM  uint32_t ISAR[5U];    /* Offset: 0x060 (R/ )  Instruction Set Attributes Register */
        uint32_t RESERVED0[5U];
        __IOM uint32_t CPACR;    /* Offset: 0x088 (R/W)  Coprocessor Access Control Register */
} SCB_Type;

/* SCB CPUID Register Definitions */
#define SCB_CPUID_IMPLEMENTER_Pos          24U    /* SCB CPUID: IMPLEMENTER Position */
#define SCB_CPUID_IMPLEMENTER_Msk          (0xFFUL << SCB_CPUID_IMPLEMENTER_Pos)    /* SCB CPUID: IMPLEMENTER Mask */

#define SCB_CPUID_VARIANT_Pos              20U    /* SCB CPUID: VARIANT Position */
#define SCB_CPUID_VARIANT_Msk              (0xFUL << SCB_CPUID_VARIANT_Pos)    /* SCB CPUID: VARIANT Mask */

#define SCB_CPUID_ARCHITECTURE_Pos         16U    /* SCB CPUID: ARCHITECTURE Position */
#define SCB_CPUID_ARCHITECTURE_Msk         (0xFUL << SCB_CPUID_ARCHITECTURE_Pos)    /* SCB CPUID: ARCHITECTURE Mask */

#define SCB_CPUID_PARTNO_Pos                4U    /* SCB CPUID: PARTNO Position */
#define SCB_CPUID_PARTNO_Msk               (0xFFFUL << SCB_CPUID_PARTNO_Pos)    /* SCB CPUID: PARTNO Mask */

#define SCB_CPUID_REVISION_Pos              0U    /* SCB CPUID: REVISION Position */
#define SCB_CPUID_REVISION_Msk             (0xFUL /*<< SCB_CPUID_REVISION_Pos*/)

/* SCB Interrupt Control State Register Definitions */
#define SCB_ICSR_NMIPENDSET_Pos            31U    /* SCB ICSR: NMIPENDSET Position */
#define SCB_ICSR_NMIPENDSET_Msk            (1UL << SCB_ICSR_NMIPENDSET_Pos)    /* SCB ICSR: NMIPENDSET Mask */

#define SCB_ICSR_PENDSVSET_Pos             28U    /* SCB ICSR: PENDSVSET Position */
#define SCB_ICSR_PENDSVSET_Msk             (1UL << SCB_ICSR_PENDSVSET_Pos)    /* SCB ICSR: PENDSVSET Mask */

#define SCB_ICSR_PENDSVCLR_Pos             27U    /* SCB ICSR: PENDSVCLR Position */
#define SCB_ICSR_PENDSVCLR_Msk             (1UL << SCB_ICSR_PENDSVCLR_Pos)    /* SCB ICSR: PENDSVCLR Mask */

#define SCB_ICSR_PENDSTSET_Pos             26U    /* SCB ICSR: PENDSTSET Position */
#define SCB_ICSR_PENDSTSET_Msk             (1UL << SCB_ICSR_PENDSTSET_Pos)    /* SCB ICSR: PENDSTSET Mask */

#define SCB_ICSR_PENDSTCLR_Pos             25U    /* SCB ICSR: PENDSTCLR Position */
#define SCB_ICSR_PENDSTCLR_Msk             (1UL << SCB_ICSR_PENDSTCLR_Pos)    /* SCB ICSR: PENDSTCLR Mask */

#define SCB_ICSR_ISRPREEMPT_Pos            23U    /* SCB ICSR: ISRPREEMPT Position */
#define SCB_ICSR_ISRPREEMPT_Msk            (1UL << SCB_ICSR_ISRPREEMPT_Pos)    /* SCB ICSR: ISRPREEMPT Mask */

#define SCB_ICSR_ISRPENDING_Pos            22U    /* SCB ICSR: ISRPENDING Position */
#define SCB_ICSR_ISRPENDING_Msk            (1UL << SCB_ICSR_ISRPENDING_Pos)    /* SCB ICSR: ISRPENDING Mask */

#define SCB_ICSR_VECTPENDING_Pos           12U    /* SCB ICSR: VECTPENDING Position */
#define SCB_ICSR_VECTPENDING_Msk           (0x1FFUL << SCB_ICSR_VECTPENDING_Pos)    /* SCB ICSR: VECTPENDING Mask */

#define SCB_ICSR_RETTOBASE_Pos             11U    /* SCB ICSR: RETTOBASE Position */
#define SCB_ICSR_RETTOBASE_Msk             (1UL << SCB_ICSR_RETTOBASE_Pos)    /* SCB ICSR: RETTOBASE Mask */

#define SCB_ICSR_VECTACTIVE_Pos             0U    /* SCB ICSR: VECTACTIVE Position */
#define SCB_ICSR_VECTACTIVE_Msk            (0x1FFUL /*<< SCB_ICSR_VECTACTIVE_Pos*/)

/* SCB Vector Table Offset Register Definitions */
#define SCB_VTOR_TBLOFF_Pos                 7U    /* SCB VTOR: TBLOFF Position */
#define SCB_VTOR_TBLOFF_Msk                (0x1FFFFFFUL << SCB_VTOR_TBLOFF_Pos)    /* SCB VTOR: TBLOFF Mask */

/* SCB Application Interrupt and Reset Control Register Definitions */
#define SCB_AIRCR_VECTKEY_Pos              16U    /* SCB AIRCR: VECTKEY Position */
#define SCB_AIRCR_VECTKEY_Msk              (0xFFFFUL << SCB_AIRCR_VECTKEY_Pos)    /* SCB AIRCR: VECTKEY Mask */

#define SCB_AIRCR_VECTKEYSTAT_Pos          16U    /* SCB AIRCR: VECTKEYSTAT Position */
#define SCB_AIRCR_VECTKEYSTAT_Msk          (0xFFFFUL << SCB_AIRCR_VECTKEYSTAT_Pos)    /* SCB AIRCR: VECTKEYSTAT Mask */

#define SCB_AIRCR_ENDIANESS_Pos            15U    /* SCB AIRCR: ENDIANESS Position */
#define SCB_AIRCR_ENDIANESS_Msk            (1UL << SCB_AIRCR_ENDIANESS_Pos)    /* SCB AIRCR: ENDIANESS Mask */

#define SCB_AIRCR_PRIGROUP_Pos              8U    /* SCB AIRCR: PRIGROUP Position */
#define SCB_AIRCR_PRIGROUP_Msk             (7UL << SCB_AIRCR_PRIGROUP_Pos)    /* SCB AIRCR: PRIGROUP Mask */

#define SCB_AIRCR_SYSRESETREQ_Pos           2U    /* SCB AIRCR: SYSRESETREQ Position */
#define SCB_AIRCR_SYSRESETREQ_Msk          (1UL << SCB_AIRCR_SYSRESETREQ_Pos)    /* SCB AIRCR: SYSRESETREQ Mask */

#define SCB_AIRCR_VECTCLRACTIVE_Pos         1U    /* SCB AIRCR: VECTCLRACTIVE Position */
#define SCB_AIRCR_VECTCLRACTIVE_Msk        (1UL << SCB_AIRCR_VECTCLRACTIVE_Pos)    /* SCB AIRCR: VECTCLRACTIVE Mask */

#define SCB_AIRCR_VECTRESET_Pos             0U    /* SCB AIRCR: VECTRESET Position */
#define SCB_AIRCR_VECTRESET_Msk            (1UL /*<< SCB_AIRCR_VECTRESET_Pos*/)

/* SCB System Control Register Definitions */
#define SCB_SCR_SEVONPEND_Pos               4U    /* SCB SCR: SEVONPEND Position */
#define SCB_SCR_SEVONPEND_Msk              (1UL << SCB_SCR_SEVONPEND_Pos)    /* SCB SCR: SEVONPEND Mask */

#define SCB_SCR_SLEEPDEEP_Pos               2U    /* SCB SCR: SLEEPDEEP Position */
#define SCB_SCR_SLEEPDEEP_Msk              (1UL << SCB_SCR_SLEEPDEEP_Pos)    /* SCB SCR: SLEEPDEEP Mask */

#define SCB_SCR_SLEEPONEXIT_Pos             1U    /* SCB SCR: SLEEPONEXIT Position */
#define SCB_SCR_SLEEPONEXIT_Msk            (1UL << SCB_SCR_SLEEPONEXIT_Pos)    /* SCB SCR: SLEEPONEXIT Mask */

/* SCB Configuration Control Register Definitions */
#define SCB_CCR_STKALIGN_Pos                9U    /* SCB CCR: STKALIGN Position */
#define SCB_CCR_STKALIGN_Msk               (1UL << SCB_CCR_STKALIGN_Pos)    /* SCB CCR: STKALIGN Mask */

#define SCB_CCR_BFHFNMIGN_Pos               8U    /* SCB CCR: BFHFNMIGN Position */
#define SCB_CCR_BFHFNMIGN_Msk              (1UL << SCB_CCR_BFHFNMIGN_Pos)    /* SCB CCR: BFHFNMIGN Mask */

#define SCB_CCR_DIV_0_TRP_Pos               4U    /* SCB CCR: DIV_0_TRP Position */
#define SCB_CCR_DIV_0_TRP_Msk              (1UL << SCB_CCR_DIV_0_TRP_Pos)    /* SCB CCR: DIV_0_TRP Mask */

#define SCB_CCR_UNALIGN_TRP_Pos             3U    /* SCB CCR: UNALIGN_TRP Position */
#define SCB_CCR_UNALIGN_TRP_Msk            (1UL << SCB_CCR_UNALIGN_TRP_Pos)    /* SCB CCR: UNALIGN_TRP Mask */

#define SCB_CCR_USERSETMPEND_Pos            1U    /* SCB CCR: USERSETMPEND Position */
#define SCB_CCR_USERSETMPEND_Msk           (1UL << SCB_CCR_USERSETMPEND_Pos)    /* SCB CCR: USERSETMPEND Mask */

#define SCB_CCR_NONBASETHRDENA_Pos          0U    /* SCB CCR: NONBASETHRDENA Position */
#define SCB_CCR_NONBASETHRDENA_Msk         (1UL /*<< SCB_CCR_NONBASETHRDENA_Pos*/)

/* SCB System Handler Control and State Register Definitions */
#define SCB_SHCSR_USGFAULTENA_Pos          18U    /* SCB SHCSR: USGFAULTENA Position */
#define SCB_SHCSR_USGFAULTENA_Msk          (1UL << SCB_SHCSR_USGFAULTENA_Pos)    /* SCB SHCSR: USGFAULTENA Mask */

#define SCB_SHCSR_BUSFAULTENA_Pos          17U    /* SCB SHCSR: BUSFAULTENA Position */
#define SCB_SHCSR_BUSFAULTENA_Msk          (1UL << SCB_SHCSR_BUSFAULTENA_Pos)    /* SCB SHCSR: BUSFAULTENA Mask */

#define SCB_SHCSR_MEMFAULTENA_Pos          16U    /* SCB SHCSR: MEMFAULTENA Position */
#define SCB_SHCSR_MEMFAULTENA_Msk          (1UL << SCB_SHCSR_MEMFAULTENA_Pos)    /* SCB SHCSR: MEMFAULTENA Mask */

#define SCB_SHCSR_SVCALLPENDED_Pos         15U    /* SCB SHCSR: SVCALLPENDED Position */
#define SCB_SHCSR_SVCALLPENDED_Msk         (1UL << SCB_SHCSR_SVCALLPENDED_Pos)    /* SCB SHCSR: SVCALLPENDED Mask */

#define SCB_SHCSR_BUSFAULTPENDED_Pos       14U    /* SCB SHCSR: BUSFAULTPENDED Position */
#define SCB_SHCSR_BUSFAULTPENDED_Msk       (1UL << SCB_SHCSR_BUSFAULTPENDED_Pos)    /* SCB SHCSR: BUSFAULTPENDED Mask */

#define SCB_SHCSR_MEMFAULTPENDED_Pos       13U    /* SCB SHCSR: MEMFAULTPENDED Position */
#define SCB_SHCSR_MEMFAULTPENDED_Msk       (1UL << SCB_SHCSR_MEMFAULTPENDED_Pos)    /* SCB SHCSR: MEMFAULTPENDED Mask */

#define SCB_SHCSR_USGFAULTPENDED_Pos       12U    /* SCB SHCSR: USGFAULTPENDED Position */
#define SCB_SHCSR_USGFAULTPENDED_Msk       (1UL << SCB_SHCSR_USGFAULTPENDED_Pos)    /* SCB SHCSR: USGFAULTPENDED Mask */

#define SCB_SHCSR_SYSTICKACT_Pos           11U    /* SCB SHCSR: SYSTICKACT Position */
#define SCB_SHCSR_SYSTICKACT_Msk           (1UL << SCB_SHCSR_SYSTICKACT_Pos)    /* SCB SHCSR: SYSTICKACT Mask */

#define SCB_SHCSR_PENDSVACT_Pos            10U    /* SCB SHCSR: PENDSVACT Position */
#define SCB_SHCSR_PENDSVACT_Msk            (1UL << SCB_SHCSR_PENDSVACT_Pos)    /* SCB SHCSR: PENDSVACT Mask */

#define SCB_SHCSR_MONITORACT_Pos            8U    /* SCB SHCSR: MONITORACT Position */
#define SCB_SHCSR_MONITORACT_Msk           (1UL << SCB_SHCSR_MONITORACT_Pos)    /* SCB SHCSR: MONITORACT Mask */

#define SCB_SHCSR_SVCALLACT_Pos             7U    /* SCB SHCSR: SVCALLACT Position */
#define SCB_SHCSR_SVCALLACT_Msk            (1UL << SCB_SHCSR_SVCALLACT_Pos)    /* SCB SHCSR: SVCALLACT Mask */

#define SCB_SHCSR_USGFAULTACT_Pos           3U    /* SCB SHCSR: USGFAULTACT Position */
#define SCB_SHCSR_USGFAULTACT_Msk          (1UL << SCB_SHCSR_USGFAULTACT_Pos)    /* SCB SHCSR: USGFAULTACT Mask */

#define SCB_SHCSR_BUSFAULTACT_Pos           1U    /* SCB SHCSR: BUSFAULTACT Position */
#define SCB_SHCSR_BUSFAULTACT_Msk          (1UL << SCB_SHCSR_BUSFAULTACT_Pos)    /* SCB SHCSR: BUSFAULTACT Mask */

#define SCB_SHCSR_MEMFAULTACT_Pos           0U    /* SCB SHCSR: MEMFAULTACT Position */
#define SCB_SHCSR_MEMFAULTACT_Msk          (1UL /*<< SCB_SHCSR_MEMFAULTACT_Pos*/)

/* SCB Configurable Fault Status Register Definitions */
#define SCB_CFSR_USGFAULTSR_Pos            16U    /* SCB CFSR: Usage Fault Status Register Position */
#define SCB_CFSR_USGFAULTSR_Msk            (0xFFFFUL << SCB_CFSR_USGFAULTSR_Pos)    /* SCB CFSR: Usage Fault Status Register Mask */

#define SCB_CFSR_BUSFAULTSR_Pos             8U    /* SCB CFSR: Bus Fault Status Register Position */
#define SCB_CFSR_BUSFAULTSR_Msk            (0xFFUL << SCB_CFSR_BUSFAULTSR_Pos)    /* SCB CFSR: Bus Fault Status Register Mask */

#define SCB_CFSR_MEMFAULTSR_Pos             0U    /* SCB CFSR: Memory Manage Fault Status Register Position */
#define SCB_CFSR_MEMFAULTSR_Msk            (0xFFUL /*<< SCB_CFSR_MEMFAULTSR_Pos*/)

/* MemManage Fault Status Register (part of SCB Configurable Fault Status Register) */
#define SCB_CFSR_MMARVALID_Pos             (SCB_SHCSR_MEMFAULTACT_Pos + 7U)    /* SCB CFSR (MMFSR): MMARVALID Position */
#define SCB_CFSR_MMARVALID_Msk             (1UL << SCB_CFSR_MMARVALID_Pos)    /* SCB CFSR (MMFSR): MMARVALID Mask */

#define SCB_CFSR_MLSPERR_Pos               (SCB_SHCSR_MEMFAULTACT_Pos + 5U)    /* SCB CFSR (MMFSR): MLSPERR Position */
#define SCB_CFSR_MLSPERR_Msk               (1UL << SCB_CFSR_MLSPERR_Pos)    /* SCB CFSR (MMFSR): MLSPERR Mask */

#define SCB_CFSR_MSTKERR_Pos               (SCB_SHCSR_MEMFAULTACT_Pos + 4U)    /* SCB CFSR (MMFSR): MSTKERR Position */
#define SCB_CFSR_MSTKERR_Msk               (1UL << SCB_CFSR_MSTKERR_Pos)    /* SCB CFSR (MMFSR): MSTKERR Mask */

#define SCB_CFSR_MUNSTKERR_Pos             (SCB_SHCSR_MEMFAULTACT_Pos + 3U)    /* SCB CFSR (MMFSR): MUNSTKERR Position */
#define SCB_CFSR_MUNSTKERR_Msk             (1UL << SCB_CFSR_MUNSTKERR_Pos)    /* SCB CFSR (MMFSR): MUNSTKERR Mask */

#define SCB_CFSR_DACCVIOL_Pos              (SCB_SHCSR_MEMFAULTACT_Pos + 1U)    /* SCB CFSR (MMFSR): DACCVIOL Position */
#define SCB_CFSR_DACCVIOL_Msk              (1UL << SCB_CFSR_DACCVIOL_Pos)    /* SCB CFSR (MMFSR): DACCVIOL Mask */

#define SCB_CFSR_IACCVIOL_Pos              (SCB_SHCSR_MEMFAULTACT_Pos + 0U)    /* SCB CFSR (MMFSR): IACCVIOL Position */
#define SCB_CFSR_IACCVIOL_Msk              (1UL /*<< SCB_CFSR_IACCVIOL_Pos*/)

/* BusFault Status Register (part of SCB Configurable Fault Status Register) */
#define SCB_CFSR_BFARVALID_Pos            (SCB_CFSR_BUSFAULTSR_Pos + 7U)    /* SCB CFSR (BFSR): BFARVALID Position */
#define SCB_CFSR_BFARVALID_Msk            (1UL << SCB_CFSR_BFARVALID_Pos)    /* SCB CFSR (BFSR): BFARVALID Mask */

#define SCB_CFSR_LSPERR_Pos               (SCB_CFSR_BUSFAULTSR_Pos + 5U)    /* SCB CFSR (BFSR): LSPERR Position */
#define SCB_CFSR_LSPERR_Msk               (1UL << SCB_CFSR_LSPERR_Pos)    /* SCB CFSR (BFSR): LSPERR Mask */

#define SCB_CFSR_STKERR_Pos               (SCB_CFSR_BUSFAULTSR_Pos + 4U)    /* SCB CFSR (BFSR): STKERR Position */
#define SCB_CFSR_STKERR_Msk               (1UL << SCB_CFSR_STKERR_Pos)    /* SCB CFSR (BFSR): STKERR Mask */

#define SCB_CFSR_UNSTKERR_Pos             (SCB_CFSR_BUSFAULTSR_Pos + 3U)    /* SCB CFSR (BFSR): UNSTKERR Position */
#define SCB_CFSR_UNSTKERR_Msk             (1UL << SCB_CFSR_UNSTKERR_Pos)    /* SCB CFSR (BFSR): UNSTKERR Mask */

#define SCB_CFSR_IMPRECISERR_Pos          (SCB_CFSR_BUSFAULTSR_Pos + 2U)    /* SCB CFSR (BFSR): IMPRECISERR Position */
#define SCB_CFSR_IMPRECISERR_Msk          (1UL << SCB_CFSR_IMPRECISERR_Pos)    /* SCB CFSR (BFSR): IMPRECISERR Mask */

#define SCB_CFSR_PRECISERR_Pos            (SCB_CFSR_BUSFAULTSR_Pos + 1U)    /* SCB CFSR (BFSR): PRECISERR Position */
#define SCB_CFSR_PRECISERR_Msk            (1UL << SCB_CFSR_PRECISERR_Pos)    /* SCB CFSR (BFSR): PRECISERR Mask */

#define SCB_CFSR_IBUSERR_Pos              (SCB_CFSR_BUSFAULTSR_Pos + 0U)    /* SCB CFSR (BFSR): IBUSERR Position */
#define SCB_CFSR_IBUSERR_Msk              (1UL << SCB_CFSR_IBUSERR_Pos)    /* SCB CFSR (BFSR): IBUSERR Mask */

/* UsageFault Status Register (part of SCB Configurable Fault Status Register) */
#define SCB_CFSR_DIVBYZERO_Pos            (SCB_CFSR_USGFAULTSR_Pos + 9U)    /* SCB CFSR (UFSR): DIVBYZERO Position */
#define SCB_CFSR_DIVBYZERO_Msk            (1UL << SCB_CFSR_DIVBYZERO_Pos)    /* SCB CFSR (UFSR): DIVBYZERO Mask */

#define SCB_CFSR_UNALIGNED_Pos            (SCB_CFSR_USGFAULTSR_Pos + 8U)    /* SCB CFSR (UFSR): UNALIGNED Position */
#define SCB_CFSR_UNALIGNED_Msk            (1UL << SCB_CFSR_UNALIGNED_Pos)    /* SCB CFSR (UFSR): UNALIGNED Mask */

#define SCB_CFSR_NOCP_Pos                 (SCB_CFSR_USGFAULTSR_Pos + 3U)    /* SCB CFSR (UFSR): NOCP Position */
#define SCB_CFSR_NOCP_Msk                 (1UL << SCB_CFSR_NOCP_Pos)    /* SCB CFSR (UFSR): NOCP Mask */

#define SCB_CFSR_INVPC_Pos                (SCB_CFSR_USGFAULTSR_Pos + 2U)    /* SCB CFSR (UFSR): INVPC Position */
#define SCB_CFSR_INVPC_Msk                (1UL << SCB_CFSR_INVPC_Pos)    /* SCB CFSR (UFSR): INVPC Mask */

#define SCB_CFSR_INVSTATE_Pos             (SCB_CFSR_USGFAULTSR_Pos + 1U)    /* SCB CFSR (UFSR): INVSTATE Position */
#define SCB_CFSR_INVSTATE_Msk             (1UL << SCB_CFSR_INVSTATE_Pos)    /* SCB CFSR (UFSR): INVSTATE Mask */

#define SCB_CFSR_UNDEFINSTR_Pos           (SCB_CFSR_USGFAULTSR_Pos + 0U)    /* SCB CFSR (UFSR): UNDEFINSTR Position */
#define SCB_CFSR_UNDEFINSTR_Msk           (1UL << SCB_CFSR_UNDEFINSTR_Pos)    /* SCB CFSR (UFSR): UNDEFINSTR Mask */

/* SCB Hard Fault Status Register Definitions */
#define SCB_HFSR_DEBUGEVT_Pos              31U    /* SCB HFSR: DEBUGEVT Position */
#define SCB_HFSR_DEBUGEVT_Msk              (1UL << SCB_HFSR_DEBUGEVT_Pos)    /* SCB HFSR: DEBUGEVT Mask */

#define SCB_HFSR_FORCED_Pos                30U    /* SCB HFSR: FORCED Position */
#define SCB_HFSR_FORCED_Msk                (1UL << SCB_HFSR_FORCED_Pos)    /* SCB HFSR: FORCED Mask */

#define SCB_HFSR_VECTTBL_Pos                1U    /* SCB HFSR: VECTTBL Position */
#define SCB_HFSR_VECTTBL_Msk               (1UL << SCB_HFSR_VECTTBL_Pos)    /* SCB HFSR: VECTTBL Mask */

/* SCB Debug Fault Status Register Definitions */
#define SCB_DFSR_EXTERNAL_Pos               4U    /* SCB DFSR: EXTERNAL Position */
#define SCB_DFSR_EXTERNAL_Msk              (1UL << SCB_DFSR_EXTERNAL_Pos)    /* SCB DFSR: EXTERNAL Mask */

#define SCB_DFSR_VCATCH_Pos                 3U    /* SCB DFSR: VCATCH Position */
#define SCB_DFSR_VCATCH_Msk                (1UL << SCB_DFSR_VCATCH_Pos)    /* SCB DFSR: VCATCH Mask */

#define SCB_DFSR_DWTTRAP_Pos                2U    /* SCB DFSR: DWTTRAP Position */
#define SCB_DFSR_DWTTRAP_Msk               (1UL << SCB_DFSR_DWTTRAP_Pos)    /* SCB DFSR: DWTTRAP Mask */

#define SCB_DFSR_BKPT_Pos                   1U    /* SCB DFSR: BKPT Position */
#define SCB_DFSR_BKPT_Msk                  (1UL << SCB_DFSR_BKPT_Pos)    /* SCB DFSR: BKPT Mask */

#define SCB_DFSR_HALTED_Pos                 0U    /* SCB DFSR: HALTED Position */
#define SCB_DFSR_HALTED_Msk                (1UL /*<< SCB_DFSR_HALTED_Pos*/)

typedef struct
{
        uint32_t RESERVED0[1U];
        __IM  uint32_t ICTR;    /* Offset: 0x004 (R/ )  Interrupt Controller Type Register */
        __IOM uint32_t ACTLR;    /* Offset: 0x008 (R/W)  Auxiliary Control Register */
} SCnSCB_Type;

/* Interrupt Controller Type Register Definitions */
#define SCnSCB_ICTR_INTLINESNUM_Pos         0U    /* ICTR: INTLINESNUM Position */
#define SCnSCB_ICTR_INTLINESNUM_Msk        (0xFUL /*<< SCnSCB_ICTR_INTLINESNUM_Pos*/)

/* Auxiliary Control Register Definitions */
#define SCnSCB_ACTLR_DISOOFP_Pos            9U    /* ACTLR: DISOOFP Position */
#define SCnSCB_ACTLR_DISOOFP_Msk           (1UL << SCnSCB_ACTLR_DISOOFP_Pos)    /* ACTLR: DISOOFP Mask */

#define SCnSCB_ACTLR_DISFPCA_Pos            8U    /* ACTLR: DISFPCA Position */
#define SCnSCB_ACTLR_DISFPCA_Msk           (1UL << SCnSCB_ACTLR_DISFPCA_Pos)    /* ACTLR: DISFPCA Mask */

#define SCnSCB_ACTLR_DISFOLD_Pos            2U    /* ACTLR: DISFOLD Position */
#define SCnSCB_ACTLR_DISFOLD_Msk           (1UL << SCnSCB_ACTLR_DISFOLD_Pos)    /* ACTLR: DISFOLD Mask */

#define SCnSCB_ACTLR_DISDEFWBUF_Pos         1U    /* ACTLR: DISDEFWBUF Position */
#define SCnSCB_ACTLR_DISDEFWBUF_Msk        (1UL << SCnSCB_ACTLR_DISDEFWBUF_Pos)    /* ACTLR: DISDEFWBUF Mask */

#define SCnSCB_ACTLR_DISMCYCINT_Pos         0U    /* ACTLR: DISMCYCINT Position */
#define SCnSCB_ACTLR_DISMCYCINT_Msk        (1UL /*<< SCnSCB_ACTLR_DISMCYCINT_Pos*/)

typedef struct
{
        __IOM uint32_t CTRL;    /* Offset: 0x000 (R/W)  SysTick Control and Status Register */
        __IOM uint32_t LOAD;    /* Offset: 0x004 (R/W)  SysTick Reload Value Register */
        __IOM uint32_t VAL;    /* Offset: 0x008 (R/W)  SysTick Current Value Register */
        __IM  uint32_t CALIB;    /* Offset: 0x00C (R/ )  SysTick Calibration Register */
} SysTick_Type;

/* SysTick Control / Status Register Definitions */
#define SysTick_CTRL_COUNTFLAG_Pos         16U    /* SysTick CTRL: COUNTFLAG Position */
#define SysTick_CTRL_COUNTFLAG_Msk         (1UL << SysTick_CTRL_COUNTFLAG_Pos)    /* SysTick CTRL: COUNTFLAG Mask */

#define SysTick_CTRL_CLKSOURCE_Pos          2U    /* SysTick CTRL: CLKSOURCE Position */
#define SysTick_CTRL_CLKSOURCE_Msk         (1UL << SysTick_CTRL_CLKSOURCE_Pos)    /* SysTick CTRL: CLKSOURCE Mask */

#define SysTick_CTRL_TICKINT_Pos            1U    /* SysTick CTRL: TICKINT Position */
#define SysTick_CTRL_TICKINT_Msk           (1UL << SysTick_CTRL_TICKINT_Pos)    /* SysTick CTRL: TICKINT Mask */

#define SysTick_CTRL_ENABLE_Pos             0U    /* SysTick CTRL: ENABLE Position */
#define SysTick_CTRL_ENABLE_Msk            (1UL /*<< SysTick_CTRL_ENABLE_Pos*/)

/* SysTick Reload Register Definitions */
#define SysTick_LOAD_RELOAD_Pos             0U    /* SysTick LOAD: RELOAD Position */
#define SysTick_LOAD_RELOAD_Msk            (0xFFFFFFUL /*<< SysTick_LOAD_RELOAD_Pos*/)

/* SysTick Current Register Definitions */
#define SysTick_VAL_CURRENT_Pos             0U    /* SysTick VAL: CURRENT Position */
#define SysTick_VAL_CURRENT_Msk            (0xFFFFFFUL /*<< SysTick_VAL_CURRENT_Pos*/)

/* SysTick Calibration Register Definitions */
#define SysTick_CALIB_NOREF_Pos            31U    /* SysTick CALIB: NOREF Position */
#define SysTick_CALIB_NOREF_Msk            (1UL << SysTick_CALIB_NOREF_Pos)    /* SysTick CALIB: NOREF Mask */

#define SysTick_CALIB_SKEW_Pos             30U    /* SysTick CALIB: SKEW Position */
#define SysTick_CALIB_SKEW_Msk             (1UL << SysTick_CALIB_SKEW_Pos)    /* SysTick CALIB: SKEW Mask */

#define SysTick_CALIB_TENMS_Pos             0U    /* SysTick CALIB: TENMS Position */
#define SysTick_CALIB_TENMS_Msk            (0xFFFFFFUL /*<< SysTick_CALIB_TENMS_Pos*/)

typedef struct
{
        __OM  union
        {
                __OM  uint8_t    u8;    /* Offset: 0x000 ( /W)  ITM Stimulus Port 8-bit */
                __OM  uint16_t   u16;    /* Offset: 0x000 ( /W)  ITM Stimulus Port 16-bit */
                __OM  uint32_t   u32;    /* Offset: 0x000 ( /W)  ITM Stimulus Port 32-bit */
        }  PORT [32U];    /* Offset: 0x000 ( /W)  ITM Stimulus Port Registers */
        uint32_t RESERVED0[864U];
        __IOM uint32_t TER;    /* Offset: 0xE00 (R/W)  ITM Trace Enable Register */
        uint32_t RESERVED1[15U];
        __IOM uint32_t TPR;    /* Offset: 0xE40 (R/W)  ITM Trace Privilege Register */
        uint32_t RESERVED2[15U];
        __IOM uint32_t TCR;    /* Offset: 0xE80 (R/W)  ITM Trace Control Register */
        uint32_t RESERVED3[32U];
        uint32_t RESERVED4[43U];
        __OM  uint32_t LAR;    /* Offset: 0xFB0 ( /W)  ITM Lock Access Register */
        __IM  uint32_t LSR;    /* Offset: 0xFB4 (R/ )  ITM Lock Status Register */
        uint32_t RESERVED5[6U];
        __IM  uint32_t PID4;    /* Offset: 0xFD0 (R/ )  ITM Peripheral Identification Register #4 */
        __IM  uint32_t PID5;    /* Offset: 0xFD4 (R/ )  ITM Peripheral Identification Register #5 */
        __IM  uint32_t PID6;    /* Offset: 0xFD8 (R/ )  ITM Peripheral Identification Register #6 */
        __IM  uint32_t PID7;    /* Offset: 0xFDC (R/ )  ITM Peripheral Identification Register #7 */
        __IM  uint32_t PID0;    /* Offset: 0xFE0 (R/ )  ITM Peripheral Identification Register #0 */
        __IM  uint32_t PID1;    /* Offset: 0xFE4 (R/ )  ITM Peripheral Identification Register #1 */
        __IM  uint32_t PID2;    /* Offset: 0xFE8 (R/ )  ITM Peripheral Identification Register #2 */
        __IM  uint32_t PID3;    /* Offset: 0xFEC (R/ )  ITM Peripheral Identification Register #3 */
        __IM  uint32_t CID0;    /* Offset: 0xFF0 (R/ )  ITM Component  Identification Register #0 */
        __IM  uint32_t CID1;    /* Offset: 0xFF4 (R/ )  ITM Component  Identification Register #1 */
        __IM  uint32_t CID2;    /* Offset: 0xFF8 (R/ )  ITM Component  Identification Register #2 */
        __IM  uint32_t CID3;    /* Offset: 0xFFC (R/ )  ITM Component  Identification Register #3 */
} ITM_Type;

/* ITM Trace Privilege Register Definitions */
#define ITM_TPR_PRIVMASK_Pos                0U    /* ITM TPR: PRIVMASK Position */
#define ITM_TPR_PRIVMASK_Msk               (0xFFFFFFFFUL /*<< ITM_TPR_PRIVMASK_Pos*/)

/* ITM Trace Control Register Definitions */
#define ITM_TCR_BUSY_Pos                   23U    /* ITM TCR: BUSY Position */
#define ITM_TCR_BUSY_Msk                   (1UL << ITM_TCR_BUSY_Pos)    /* ITM TCR: BUSY Mask */

#define ITM_TCR_TraceBusID_Pos             16U    /* ITM TCR: ATBID Position */
#define ITM_TCR_TraceBusID_Msk             (0x7FUL << ITM_TCR_TraceBusID_Pos)    /* ITM TCR: ATBID Mask */

#define ITM_TCR_GTSFREQ_Pos                10U    /* ITM TCR: Global timestamp frequency Position */
#define ITM_TCR_GTSFREQ_Msk                (3UL << ITM_TCR_GTSFREQ_Pos)    /* ITM TCR: Global timestamp frequency Mask */

#define ITM_TCR_TSPrescale_Pos              8U    /* ITM TCR: TSPrescale Position */
#define ITM_TCR_TSPrescale_Msk             (3UL << ITM_TCR_TSPrescale_Pos)    /* ITM TCR: TSPrescale Mask */

#define ITM_TCR_SWOENA_Pos                  4U    /* ITM TCR: SWOENA Position */
#define ITM_TCR_SWOENA_Msk                 (1UL << ITM_TCR_SWOENA_Pos)    /* ITM TCR: SWOENA Mask */

#define ITM_TCR_DWTENA_Pos                  3U    /* ITM TCR: DWTENA Position */
#define ITM_TCR_DWTENA_Msk                 (1UL << ITM_TCR_DWTENA_Pos)    /* ITM TCR: DWTENA Mask */

#define ITM_TCR_SYNCENA_Pos                 2U    /* ITM TCR: SYNCENA Position */
#define ITM_TCR_SYNCENA_Msk                (1UL << ITM_TCR_SYNCENA_Pos)    /* ITM TCR: SYNCENA Mask */

#define ITM_TCR_TSENA_Pos                   1U    /* ITM TCR: TSENA Position */
#define ITM_TCR_TSENA_Msk                  (1UL << ITM_TCR_TSENA_Pos)    /* ITM TCR: TSENA Mask */

#define ITM_TCR_ITMENA_Pos                  0U    /* ITM TCR: ITM Enable bit Position */
#define ITM_TCR_ITMENA_Msk                 (1UL /*<< ITM_TCR_ITMENA_Pos*/)

/* ITM Lock Status Register Definitions */
#define ITM_LSR_ByteAcc_Pos                 2U    /* ITM LSR: ByteAcc Position */
#define ITM_LSR_ByteAcc_Msk                (1UL << ITM_LSR_ByteAcc_Pos)    /* ITM LSR: ByteAcc Mask */

#define ITM_LSR_Access_Pos                  1U    /* ITM LSR: Access Position */
#define ITM_LSR_Access_Msk                 (1UL << ITM_LSR_Access_Pos)    /* ITM LSR: Access Mask */

#define ITM_LSR_Present_Pos                 0U    /* ITM LSR: Present Position */
#define ITM_LSR_Present_Msk                (1UL /*<< ITM_LSR_Present_Pos*/)

  /* end of group CMSIS_ITM */

typedef struct
{
        __IOM uint32_t CTRL;    /* Offset: 0x000 (R/W)  Control Register */
        __IOM uint32_t CYCCNT;    /* Offset: 0x004 (R/W)  Cycle Count Register */
        __IOM uint32_t CPICNT;    /* Offset: 0x008 (R/W)  CPI Count Register */
        __IOM uint32_t EXCCNT;    /* Offset: 0x00C (R/W)  Exception Overhead Count Register */
        __IOM uint32_t SLEEPCNT;    /* Offset: 0x010 (R/W)  Sleep Count Register */
        __IOM uint32_t LSUCNT;    /* Offset: 0x014 (R/W)  LSU Count Register */
        __IOM uint32_t FOLDCNT;    /* Offset: 0x018 (R/W)  Folded-instruction Count Register */
        __IM  uint32_t PCSR;    /* Offset: 0x01C (R/ )  Program Counter Sample Register */
        __IOM uint32_t COMP0;    /* Offset: 0x020 (R/W)  Comparator Register 0 */
        __IOM uint32_t MASK0;    /* Offset: 0x024 (R/W)  Mask Register 0 */
        __IOM uint32_t FUNCTION0;    /* Offset: 0x028 (R/W)  Function Register 0 */
        uint32_t RESERVED0[1U];
        __IOM uint32_t COMP1;    /* Offset: 0x030 (R/W)  Comparator Register 1 */
        __IOM uint32_t MASK1;    /* Offset: 0x034 (R/W)  Mask Register 1 */
        __IOM uint32_t FUNCTION1;    /* Offset: 0x038 (R/W)  Function Register 1 */
        uint32_t RESERVED1[1U];
        __IOM uint32_t COMP2;    /* Offset: 0x040 (R/W)  Comparator Register 2 */
        __IOM uint32_t MASK2;    /* Offset: 0x044 (R/W)  Mask Register 2 */
        __IOM uint32_t FUNCTION2;    /* Offset: 0x048 (R/W)  Function Register 2 */
        uint32_t RESERVED2[1U];
        __IOM uint32_t COMP3;    /* Offset: 0x050 (R/W)  Comparator Register 3 */
        __IOM uint32_t MASK3;    /* Offset: 0x054 (R/W)  Mask Register 3 */
        __IOM uint32_t FUNCTION3;    /* Offset: 0x058 (R/W)  Function Register 3 */
} DWT_Type;

/* DWT Control Register Definitions */
#define DWT_CTRL_NUMCOMP_Pos               28U    /* DWT CTRL: NUMCOMP Position */
#define DWT_CTRL_NUMCOMP_Msk               (0xFUL << DWT_CTRL_NUMCOMP_Pos)    /* DWT CTRL: NUMCOMP Mask */

#define DWT_CTRL_NOTRCPKT_Pos              27U    /* DWT CTRL: NOTRCPKT Position */
#define DWT_CTRL_NOTRCPKT_Msk              (0x1UL << DWT_CTRL_NOTRCPKT_Pos)    /* DWT CTRL: NOTRCPKT Mask */

#define DWT_CTRL_NOEXTTRIG_Pos             26U    /* DWT CTRL: NOEXTTRIG Position */
#define DWT_CTRL_NOEXTTRIG_Msk             (0x1UL << DWT_CTRL_NOEXTTRIG_Pos)    /* DWT CTRL: NOEXTTRIG Mask */

#define DWT_CTRL_NOCYCCNT_Pos              25U    /* DWT CTRL: NOCYCCNT Position */
#define DWT_CTRL_NOCYCCNT_Msk              (0x1UL << DWT_CTRL_NOCYCCNT_Pos)    /* DWT CTRL: NOCYCCNT Mask */

#define DWT_CTRL_NOPRFCNT_Pos              24U    /* DWT CTRL: NOPRFCNT Position */
#define DWT_CTRL_NOPRFCNT_Msk              (0x1UL << DWT_CTRL_NOPRFCNT_Pos)    /* DWT CTRL: NOPRFCNT Mask */

#define DWT_CTRL_CYCEVTENA_Pos             22U    /* DWT CTRL: CYCEVTENA Position */
#define DWT_CTRL_CYCEVTENA_Msk             (0x1UL << DWT_CTRL_CYCEVTENA_Pos)    /* DWT CTRL: CYCEVTENA Mask */

#define DWT_CTRL_FOLDEVTENA_Pos            21U    /* DWT CTRL: FOLDEVTENA Position */
#define DWT_CTRL_FOLDEVTENA_Msk            (0x1UL << DWT_CTRL_FOLDEVTENA_Pos)    /* DWT CTRL: FOLDEVTENA Mask */

#define DWT_CTRL_LSUEVTENA_Pos             20U    /* DWT CTRL: LSUEVTENA Position */
#define DWT_CTRL_LSUEVTENA_Msk             (0x1UL << DWT_CTRL_LSUEVTENA_Pos)    /* DWT CTRL: LSUEVTENA Mask */

#define DWT_CTRL_SLEEPEVTENA_Pos           19U    /* DWT CTRL: SLEEPEVTENA Position */
#define DWT_CTRL_SLEEPEVTENA_Msk           (0x1UL << DWT_CTRL_SLEEPEVTENA_Pos)    /* DWT CTRL: SLEEPEVTENA Mask */

#define DWT_CTRL_EXCEVTENA_Pos             18U    /* DWT CTRL: EXCEVTENA Position */
#define DWT_CTRL_EXCEVTENA_Msk             (0x1UL << DWT_CTRL_EXCEVTENA_Pos)    /* DWT CTRL: EXCEVTENA Mask */

#define DWT_CTRL_CPIEVTENA_Pos             17U    /* DWT CTRL: CPIEVTENA Position */
#define DWT_CTRL_CPIEVTENA_Msk             (0x1UL << DWT_CTRL_CPIEVTENA_Pos)    /* DWT CTRL: CPIEVTENA Mask */

#define DWT_CTRL_EXCTRCENA_Pos             16U    /* DWT CTRL: EXCTRCENA Position */
#define DWT_CTRL_EXCTRCENA_Msk             (0x1UL << DWT_CTRL_EXCTRCENA_Pos)    /* DWT CTRL: EXCTRCENA Mask */

#define DWT_CTRL_PCSAMPLENA_Pos            12U    /* DWT CTRL: PCSAMPLENA Position */
#define DWT_CTRL_PCSAMPLENA_Msk            (0x1UL << DWT_CTRL_PCSAMPLENA_Pos)    /* DWT CTRL: PCSAMPLENA Mask */

#define DWT_CTRL_SYNCTAP_Pos               10U    /* DWT CTRL: SYNCTAP Position */
#define DWT_CTRL_SYNCTAP_Msk               (0x3UL << DWT_CTRL_SYNCTAP_Pos)    /* DWT CTRL: SYNCTAP Mask */

#define DWT_CTRL_CYCTAP_Pos                 9U    /* DWT CTRL: CYCTAP Position */
#define DWT_CTRL_CYCTAP_Msk                (0x1UL << DWT_CTRL_CYCTAP_Pos)    /* DWT CTRL: CYCTAP Mask */

#define DWT_CTRL_POSTINIT_Pos               5U    /* DWT CTRL: POSTINIT Position */
#define DWT_CTRL_POSTINIT_Msk              (0xFUL << DWT_CTRL_POSTINIT_Pos)    /* DWT CTRL: POSTINIT Mask */

#define DWT_CTRL_POSTPRESET_Pos             1U    /* DWT CTRL: POSTPRESET Position */
#define DWT_CTRL_POSTPRESET_Msk            (0xFUL << DWT_CTRL_POSTPRESET_Pos)    /* DWT CTRL: POSTPRESET Mask */

#define DWT_CTRL_CYCCNTENA_Pos              0U    /* DWT CTRL: CYCCNTENA Position */
#define DWT_CTRL_CYCCNTENA_Msk             (0x1UL /*<< DWT_CTRL_CYCCNTENA_Pos*/)

/* DWT CPI Count Register Definitions */
#define DWT_CPICNT_CPICNT_Pos               0U    /* DWT CPICNT: CPICNT Position */
#define DWT_CPICNT_CPICNT_Msk              (0xFFUL /*<< DWT_CPICNT_CPICNT_Pos*/)

/* DWT Exception Overhead Count Register Definitions */
#define DWT_EXCCNT_EXCCNT_Pos               0U    /* DWT EXCCNT: EXCCNT Position */
#define DWT_EXCCNT_EXCCNT_Msk              (0xFFUL /*<< DWT_EXCCNT_EXCCNT_Pos*/)

/* DWT Sleep Count Register Definitions */
#define DWT_SLEEPCNT_SLEEPCNT_Pos           0U    /* DWT SLEEPCNT: SLEEPCNT Position */
#define DWT_SLEEPCNT_SLEEPCNT_Msk          (0xFFUL /*<< DWT_SLEEPCNT_SLEEPCNT_Pos*/)

/* DWT LSU Count Register Definitions */
#define DWT_LSUCNT_LSUCNT_Pos               0U    /* DWT LSUCNT: LSUCNT Position */
#define DWT_LSUCNT_LSUCNT_Msk              (0xFFUL /*<< DWT_LSUCNT_LSUCNT_Pos*/)

/* DWT Folded-instruction Count Register Definitions */
#define DWT_FOLDCNT_FOLDCNT_Pos             0U    /* DWT FOLDCNT: FOLDCNT Position */
#define DWT_FOLDCNT_FOLDCNT_Msk            (0xFFUL /*<< DWT_FOLDCNT_FOLDCNT_Pos*/)

/* DWT Comparator Mask Register Definitions */
#define DWT_MASK_MASK_Pos                   0U    /* DWT MASK: MASK Position */
#define DWT_MASK_MASK_Msk                  (0x1FUL /*<< DWT_MASK_MASK_Pos*/)

/* DWT Comparator Function Register Definitions */
#define DWT_FUNCTION_MATCHED_Pos           24U    /* DWT FUNCTION: MATCHED Position */
#define DWT_FUNCTION_MATCHED_Msk           (0x1UL << DWT_FUNCTION_MATCHED_Pos)    /* DWT FUNCTION: MATCHED Mask */

#define DWT_FUNCTION_DATAVADDR1_Pos        16U    /* DWT FUNCTION: DATAVADDR1 Position */
#define DWT_FUNCTION_DATAVADDR1_Msk        (0xFUL << DWT_FUNCTION_DATAVADDR1_Pos)    /* DWT FUNCTION: DATAVADDR1 Mask */

#define DWT_FUNCTION_DATAVADDR0_Pos        12U    /* DWT FUNCTION: DATAVADDR0 Position */
#define DWT_FUNCTION_DATAVADDR0_Msk        (0xFUL << DWT_FUNCTION_DATAVADDR0_Pos)    /* DWT FUNCTION: DATAVADDR0 Mask */

#define DWT_FUNCTION_DATAVSIZE_Pos         10U    /* DWT FUNCTION: DATAVSIZE Position */
#define DWT_FUNCTION_DATAVSIZE_Msk         (0x3UL << DWT_FUNCTION_DATAVSIZE_Pos)    /* DWT FUNCTION: DATAVSIZE Mask */

#define DWT_FUNCTION_LNK1ENA_Pos            9U    /* DWT FUNCTION: LNK1ENA Position */
#define DWT_FUNCTION_LNK1ENA_Msk           (0x1UL << DWT_FUNCTION_LNK1ENA_Pos)    /* DWT FUNCTION: LNK1ENA Mask */

#define DWT_FUNCTION_DATAVMATCH_Pos         8U    /* DWT FUNCTION: DATAVMATCH Position */
#define DWT_FUNCTION_DATAVMATCH_Msk        (0x1UL << DWT_FUNCTION_DATAVMATCH_Pos)    /* DWT FUNCTION: DATAVMATCH Mask */

#define DWT_FUNCTION_CYCMATCH_Pos           7U    /* DWT FUNCTION: CYCMATCH Position */
#define DWT_FUNCTION_CYCMATCH_Msk          (0x1UL << DWT_FUNCTION_CYCMATCH_Pos)    /* DWT FUNCTION: CYCMATCH Mask */

#define DWT_FUNCTION_EMITRANGE_Pos          5U    /* DWT FUNCTION: EMITRANGE Position */
#define DWT_FUNCTION_EMITRANGE_Msk         (0x1UL << DWT_FUNCTION_EMITRANGE_Pos)    /* DWT FUNCTION: EMITRANGE Mask */

#define DWT_FUNCTION_FUNCTION_Pos           0U    /* DWT FUNCTION: FUNCTION Position */
#define DWT_FUNCTION_FUNCTION_Msk          (0xFUL /*<< DWT_FUNCTION_FUNCTION_Pos*/)

  /* end of group CMSIS_DWT */

typedef struct
{
        __IM  uint32_t SSPSR;    /* Offset: 0x000 (R/ )  Supported Parallel Port Size Register */
        __IOM uint32_t CSPSR;    /* Offset: 0x004 (R/W)  Current Parallel Port Size Register */
        uint32_t RESERVED0[2U];
        __IOM uint32_t ACPR;    /* Offset: 0x010 (R/W)  Asynchronous Clock Prescaler Register */
        uint32_t RESERVED1[55U];
        __IOM uint32_t SPPR;    /* Offset: 0x0F0 (R/W)  Selected Pin Protocol Register */
        uint32_t RESERVED2[131U];
        __IM  uint32_t FFSR;    /* Offset: 0x300 (R/ )  Formatter and Flush Status Register */
        __IOM uint32_t FFCR;    /* Offset: 0x304 (R/W)  Formatter and Flush Control Register */
        __IM  uint32_t FSCR;    /* Offset: 0x308 (R/ )  Formatter Synchronization Counter Register */
        uint32_t RESERVED3[759U];
        __IM  uint32_t TRIGGER;    /* Offset: 0xEE8 (R/ )  TRIGGER Register */
        __IM  uint32_t FIFO0;    /* Offset: 0xEEC (R/ )  Integration ETM Data */
        __IM  uint32_t ITATBCTR2;    /* Offset: 0xEF0 (R/ )  ITATBCTR2 */
        uint32_t RESERVED4[1U];
        __IM  uint32_t ITATBCTR0;    /* Offset: 0xEF8 (R/ )  ITATBCTR0 */
        __IM  uint32_t FIFO1;    /* Offset: 0xEFC (R/ )  Integration ITM Data */
        __IOM uint32_t ITCTRL;    /* Offset: 0xF00 (R/W)  Integration Mode Control */
        uint32_t RESERVED5[39U];
        __IOM uint32_t CLAIMSET;    /* Offset: 0xFA0 (R/W)  Claim tag set */
        __IOM uint32_t CLAIMCLR;    /* Offset: 0xFA4 (R/W)  Claim tag clear */
        uint32_t RESERVED7[8U];
        __IM  uint32_t DEVID;    /* Offset: 0xFC8 (R/ )  TPIU_DEVID */
        __IM  uint32_t DEVTYPE;    /* Offset: 0xFCC (R/ )  TPIU_DEVTYPE */
} TPI_Type;

/* TPI Asynchronous Clock Prescaler Register Definitions */
#define TPI_ACPR_PRESCALER_Pos              0U    /* TPI ACPR: PRESCALER Position */
#define TPI_ACPR_PRESCALER_Msk             (0x1FFFUL /*<< TPI_ACPR_PRESCALER_Pos*/)

/* TPI Selected Pin Protocol Register Definitions */
#define TPI_SPPR_TXMODE_Pos                 0U    /* TPI SPPR: TXMODE Position */
#define TPI_SPPR_TXMODE_Msk                (0x3UL /*<< TPI_SPPR_TXMODE_Pos*/)

/* TPI Formatter and Flush Status Register Definitions */
#define TPI_FFSR_FtNonStop_Pos              3U    /* TPI FFSR: FtNonStop Position */
#define TPI_FFSR_FtNonStop_Msk             (0x1UL << TPI_FFSR_FtNonStop_Pos)    /* TPI FFSR: FtNonStop Mask */

#define TPI_FFSR_TCPresent_Pos              2U    /* TPI FFSR: TCPresent Position */
#define TPI_FFSR_TCPresent_Msk             (0x1UL << TPI_FFSR_TCPresent_Pos)    /* TPI FFSR: TCPresent Mask */

#define TPI_FFSR_FtStopped_Pos              1U    /* TPI FFSR: FtStopped Position */
#define TPI_FFSR_FtStopped_Msk             (0x1UL << TPI_FFSR_FtStopped_Pos)    /* TPI FFSR: FtStopped Mask */

#define TPI_FFSR_FlInProg_Pos               0U    /* TPI FFSR: FlInProg Position */
#define TPI_FFSR_FlInProg_Msk              (0x1UL /*<< TPI_FFSR_FlInProg_Pos*/)

/* TPI Formatter and Flush Control Register Definitions */
#define TPI_FFCR_TrigIn_Pos                 8U    /* TPI FFCR: TrigIn Position */
#define TPI_FFCR_TrigIn_Msk                (0x1UL << TPI_FFCR_TrigIn_Pos)    /* TPI FFCR: TrigIn Mask */

#define TPI_FFCR_EnFCont_Pos                1U    /* TPI FFCR: EnFCont Position */
#define TPI_FFCR_EnFCont_Msk               (0x1UL << TPI_FFCR_EnFCont_Pos)    /* TPI FFCR: EnFCont Mask */

/* TPI TRIGGER Register Definitions */
#define TPI_TRIGGER_TRIGGER_Pos             0U    /* TPI TRIGGER: TRIGGER Position */
#define TPI_TRIGGER_TRIGGER_Msk            (0x1UL /*<< TPI_TRIGGER_TRIGGER_Pos*/)

/* TPI Integration ETM Data Register Definitions (FIFO0) */
#define TPI_FIFO0_ITM_ATVALID_Pos          29U    /* TPI FIFO0: ITM_ATVALID Position */
#define TPI_FIFO0_ITM_ATVALID_Msk          (0x1UL << TPI_FIFO0_ITM_ATVALID_Pos)    /* TPI FIFO0: ITM_ATVALID Mask */

#define TPI_FIFO0_ITM_bytecount_Pos        27U    /* TPI FIFO0: ITM_bytecount Position */
#define TPI_FIFO0_ITM_bytecount_Msk        (0x3UL << TPI_FIFO0_ITM_bytecount_Pos)    /* TPI FIFO0: ITM_bytecount Mask */

#define TPI_FIFO0_ETM_ATVALID_Pos          26U    /* TPI FIFO0: ETM_ATVALID Position */
#define TPI_FIFO0_ETM_ATVALID_Msk          (0x1UL << TPI_FIFO0_ETM_ATVALID_Pos)    /* TPI FIFO0: ETM_ATVALID Mask */

#define TPI_FIFO0_ETM_bytecount_Pos        24U    /* TPI FIFO0: ETM_bytecount Position */
#define TPI_FIFO0_ETM_bytecount_Msk        (0x3UL << TPI_FIFO0_ETM_bytecount_Pos)    /* TPI FIFO0: ETM_bytecount Mask */

#define TPI_FIFO0_ETM2_Pos                 16U    /* TPI FIFO0: ETM2 Position */
#define TPI_FIFO0_ETM2_Msk                 (0xFFUL << TPI_FIFO0_ETM2_Pos)    /* TPI FIFO0: ETM2 Mask */

#define TPI_FIFO0_ETM1_Pos                  8U    /* TPI FIFO0: ETM1 Position */
#define TPI_FIFO0_ETM1_Msk                 (0xFFUL << TPI_FIFO0_ETM1_Pos)    /* TPI FIFO0: ETM1 Mask */

#define TPI_FIFO0_ETM0_Pos                  0U    /* TPI FIFO0: ETM0 Position */
#define TPI_FIFO0_ETM0_Msk                 (0xFFUL /*<< TPI_FIFO0_ETM0_Pos*/)

/* TPI ITATBCTR2 Register Definitions */
#define TPI_ITATBCTR2_ATREADY2_Pos          0U    /* TPI ITATBCTR2: ATREADY2 Position */
#define TPI_ITATBCTR2_ATREADY2_Msk         (0x1UL /*<< TPI_ITATBCTR2_ATREADY2_Pos*/)

#define TPI_ITATBCTR2_ATREADY1_Pos          0U    /* TPI ITATBCTR2: ATREADY1 Position */
#define TPI_ITATBCTR2_ATREADY1_Msk         (0x1UL /*<< TPI_ITATBCTR2_ATREADY1_Pos*/)

/* TPI Integration ITM Data Register Definitions (FIFO1) */
#define TPI_FIFO1_ITM_ATVALID_Pos          29U    /* TPI FIFO1: ITM_ATVALID Position */
#define TPI_FIFO1_ITM_ATVALID_Msk          (0x1UL << TPI_FIFO1_ITM_ATVALID_Pos)    /* TPI FIFO1: ITM_ATVALID Mask */

#define TPI_FIFO1_ITM_bytecount_Pos        27U    /* TPI FIFO1: ITM_bytecount Position */
#define TPI_FIFO1_ITM_bytecount_Msk        (0x3UL << TPI_FIFO1_ITM_bytecount_Pos)    /* TPI FIFO1: ITM_bytecount Mask */

#define TPI_FIFO1_ETM_ATVALID_Pos          26U    /* TPI FIFO1: ETM_ATVALID Position */
#define TPI_FIFO1_ETM_ATVALID_Msk          (0x1UL << TPI_FIFO1_ETM_ATVALID_Pos)    /* TPI FIFO1: ETM_ATVALID Mask */

#define TPI_FIFO1_ETM_bytecount_Pos        24U    /* TPI FIFO1: ETM_bytecount Position */
#define TPI_FIFO1_ETM_bytecount_Msk        (0x3UL << TPI_FIFO1_ETM_bytecount_Pos)    /* TPI FIFO1: ETM_bytecount Mask */

#define TPI_FIFO1_ITM2_Pos                 16U    /* TPI FIFO1: ITM2 Position */
#define TPI_FIFO1_ITM2_Msk                 (0xFFUL << TPI_FIFO1_ITM2_Pos)    /* TPI FIFO1: ITM2 Mask */

#define TPI_FIFO1_ITM1_Pos                  8U    /* TPI FIFO1: ITM1 Position */
#define TPI_FIFO1_ITM1_Msk                 (0xFFUL << TPI_FIFO1_ITM1_Pos)    /* TPI FIFO1: ITM1 Mask */

#define TPI_FIFO1_ITM0_Pos                  0U    /* TPI FIFO1: ITM0 Position */
#define TPI_FIFO1_ITM0_Msk                 (0xFFUL /*<< TPI_FIFO1_ITM0_Pos*/)

/* TPI ITATBCTR0 Register Definitions */
#define TPI_ITATBCTR0_ATREADY2_Pos          0U    /* TPI ITATBCTR0: ATREADY2 Position */
#define TPI_ITATBCTR0_ATREADY2_Msk         (0x1UL /*<< TPI_ITATBCTR0_ATREADY2_Pos*/)

#define TPI_ITATBCTR0_ATREADY1_Pos          0U    /* TPI ITATBCTR0: ATREADY1 Position */
#define TPI_ITATBCTR0_ATREADY1_Msk         (0x1UL /*<< TPI_ITATBCTR0_ATREADY1_Pos*/)

/* TPI Integration Mode Control Register Definitions */
#define TPI_ITCTRL_Mode_Pos                 0U    /* TPI ITCTRL: Mode Position */
#define TPI_ITCTRL_Mode_Msk                (0x3UL /*<< TPI_ITCTRL_Mode_Pos*/)

/* TPI DEVID Register Definitions */
#define TPI_DEVID_NRZVALID_Pos             11U    /* TPI DEVID: NRZVALID Position */
#define TPI_DEVID_NRZVALID_Msk             (0x1UL << TPI_DEVID_NRZVALID_Pos)    /* TPI DEVID: NRZVALID Mask */

#define TPI_DEVID_MANCVALID_Pos            10U    /* TPI DEVID: MANCVALID Position */
#define TPI_DEVID_MANCVALID_Msk            (0x1UL << TPI_DEVID_MANCVALID_Pos)    /* TPI DEVID: MANCVALID Mask */

#define TPI_DEVID_PTINVALID_Pos             9U    /* TPI DEVID: PTINVALID Position */
#define TPI_DEVID_PTINVALID_Msk            (0x1UL << TPI_DEVID_PTINVALID_Pos)    /* TPI DEVID: PTINVALID Mask */

#define TPI_DEVID_MinBufSz_Pos              6U    /* TPI DEVID: MinBufSz Position */
#define TPI_DEVID_MinBufSz_Msk             (0x7UL << TPI_DEVID_MinBufSz_Pos)    /* TPI DEVID: MinBufSz Mask */

#define TPI_DEVID_AsynClkIn_Pos             5U    /* TPI DEVID: AsynClkIn Position */
#define TPI_DEVID_AsynClkIn_Msk            (0x1UL << TPI_DEVID_AsynClkIn_Pos)    /* TPI DEVID: AsynClkIn Mask */

#define TPI_DEVID_NrTraceInput_Pos          0U    /* TPI DEVID: NrTraceInput Position */
#define TPI_DEVID_NrTraceInput_Msk         (0x1FUL /*<< TPI_DEVID_NrTraceInput_Pos*/)

/* TPI DEVTYPE Register Definitions */
#define TPI_DEVTYPE_SubType_Pos             4U    /* TPI DEVTYPE: SubType Position */
#define TPI_DEVTYPE_SubType_Msk            (0xFUL /*<< TPI_DEVTYPE_SubType_Pos*/)

#define TPI_DEVTYPE_MajorType_Pos           0U    /* TPI DEVTYPE: MajorType Position */
#define TPI_DEVTYPE_MajorType_Msk          (0xFUL << TPI_DEVTYPE_MajorType_Pos)    /* TPI DEVTYPE: MajorType Mask */

  /* end of group CMSIS_TPI */

#if defined (__MPU_PRESENT) && (__MPU_PRESENT == 1U)

typedef struct
{
        __IM  uint32_t TYPE;    /* Offset: 0x000 (R/ )  MPU Type Register */
        __IOM uint32_t CTRL;    /* Offset: 0x004 (R/W)  MPU Control Register */
        __IOM uint32_t RNR;    /* Offset: 0x008 (R/W)  MPU Region RNRber Register */
        __IOM uint32_t RBAR;    /* Offset: 0x00C (R/W)  MPU Region Base Address Register */
        __IOM uint32_t RASR;    /* Offset: 0x010 (R/W)  MPU Region Attribute and Size Register */
        __IOM uint32_t RBAR_A1;    /* Offset: 0x014 (R/W)  MPU Alias 1 Region Base Address Register */
        __IOM uint32_t RASR_A1;    /* Offset: 0x018 (R/W)  MPU Alias 1 Region Attribute and Size Register */
        __IOM uint32_t RBAR_A2;    /* Offset: 0x01C (R/W)  MPU Alias 2 Region Base Address Register */
        __IOM uint32_t RASR_A2;    /* Offset: 0x020 (R/W)  MPU Alias 2 Region Attribute and Size Register */
        __IOM uint32_t RBAR_A3;    /* Offset: 0x024 (R/W)  MPU Alias 3 Region Base Address Register */
        __IOM uint32_t RASR_A3;    /* Offset: 0x028 (R/W)  MPU Alias 3 Region Attribute and Size Register */
} MPU_Type;

#define MPU_TYPE_RALIASES                  4U

/* MPU Type Register Definitions */
#define MPU_TYPE_IREGION_Pos               16U    /* MPU TYPE: IREGION Position */
#define MPU_TYPE_IREGION_Msk               (0xFFUL << MPU_TYPE_IREGION_Pos)    /* MPU TYPE: IREGION Mask */

#define MPU_TYPE_DREGION_Pos                8U    /* MPU TYPE: DREGION Position */
#define MPU_TYPE_DREGION_Msk               (0xFFUL << MPU_TYPE_DREGION_Pos)    /* MPU TYPE: DREGION Mask */

#define MPU_TYPE_SEPARATE_Pos               0U    /* MPU TYPE: SEPARATE Position */
#define MPU_TYPE_SEPARATE_Msk              (1UL /*<< MPU_TYPE_SEPARATE_Pos*/)

/* MPU Control Register Definitions */
#define MPU_CTRL_PRIVDEFENA_Pos             2U    /* MPU CTRL: PRIVDEFENA Position */
#define MPU_CTRL_PRIVDEFENA_Msk            (1UL << MPU_CTRL_PRIVDEFENA_Pos)    /* MPU CTRL: PRIVDEFENA Mask */

#define MPU_CTRL_HFNMIENA_Pos               1U    /* MPU CTRL: HFNMIENA Position */
#define MPU_CTRL_HFNMIENA_Msk              (1UL << MPU_CTRL_HFNMIENA_Pos)    /* MPU CTRL: HFNMIENA Mask */

#define MPU_CTRL_ENABLE_Pos                 0U    /* MPU CTRL: ENABLE Position */
#define MPU_CTRL_ENABLE_Msk                (1UL /*<< MPU_CTRL_ENABLE_Pos*/)

/* MPU Region Number Register Definitions */
#define MPU_RNR_REGION_Pos                  0U    /* MPU RNR: REGION Position */
#define MPU_RNR_REGION_Msk                 (0xFFUL /*<< MPU_RNR_REGION_Pos*/)

/* MPU Region Base Address Register Definitions */
#define MPU_RBAR_ADDR_Pos                   5U    /* MPU RBAR: ADDR Position */
#define MPU_RBAR_ADDR_Msk                  (0x7FFFFFFUL << MPU_RBAR_ADDR_Pos)    /* MPU RBAR: ADDR Mask */

#define MPU_RBAR_VALID_Pos                  4U    /* MPU RBAR: VALID Position */
#define MPU_RBAR_VALID_Msk                 (1UL << MPU_RBAR_VALID_Pos)    /* MPU RBAR: VALID Mask */

#define MPU_RBAR_REGION_Pos                 0U    /* MPU RBAR: REGION Position */
#define MPU_RBAR_REGION_Msk                (0xFUL /*<< MPU_RBAR_REGION_Pos*/)

/* MPU Region Attribute and Size Register Definitions */
#define MPU_RASR_ATTRS_Pos                 16U    /* MPU RASR: MPU Region Attribute field Position */
#define MPU_RASR_ATTRS_Msk                 (0xFFFFUL << MPU_RASR_ATTRS_Pos)    /* MPU RASR: MPU Region Attribute field Mask */

#define MPU_RASR_XN_Pos                    28U    /* MPU RASR: ATTRS.XN Position */
#define MPU_RASR_XN_Msk                    (1UL << MPU_RASR_XN_Pos)    /* MPU RASR: ATTRS.XN Mask */

#define MPU_RASR_AP_Pos                    24U    /* MPU RASR: ATTRS.AP Position */
#define MPU_RASR_AP_Msk                    (0x7UL << MPU_RASR_AP_Pos)    /* MPU RASR: ATTRS.AP Mask */

#define MPU_RASR_TEX_Pos                   19U    /* MPU RASR: ATTRS.TEX Position */
#define MPU_RASR_TEX_Msk                   (0x7UL << MPU_RASR_TEX_Pos)    /* MPU RASR: ATTRS.TEX Mask */

#define MPU_RASR_S_Pos                     18U    /* MPU RASR: ATTRS.S Position */
#define MPU_RASR_S_Msk                     (1UL << MPU_RASR_S_Pos)    /* MPU RASR: ATTRS.S Mask */

#define MPU_RASR_C_Pos                     17U    /* MPU RASR: ATTRS.C Position */
#define MPU_RASR_C_Msk                     (1UL << MPU_RASR_C_Pos)    /* MPU RASR: ATTRS.C Mask */

#define MPU_RASR_B_Pos                     16U    /* MPU RASR: ATTRS.B Position */
#define MPU_RASR_B_Msk                     (1UL << MPU_RASR_B_Pos)    /* MPU RASR: ATTRS.B Mask */

#define MPU_RASR_SRD_Pos                    8U    /* MPU RASR: Sub-Region Disable Position */
#define MPU_RASR_SRD_Msk                   (0xFFUL << MPU_RASR_SRD_Pos)    /* MPU RASR: Sub-Region Disable Mask */

#define MPU_RASR_SIZE_Pos                   1U    /* MPU RASR: Region Size Field Position */
#define MPU_RASR_SIZE_Msk                  (0x1FUL << MPU_RASR_SIZE_Pos)    /* MPU RASR: Region Size Field Mask */

#define MPU_RASR_ENABLE_Pos                 0U    /* MPU RASR: Region enable bit Position */
#define MPU_RASR_ENABLE_Msk                (1UL /*<< MPU_RASR_ENABLE_Pos*/)

#endif /* defined (__MPU_PRESENT) && (__MPU_PRESENT == 1U) */

typedef struct
{
        uint32_t RESERVED0[1U];
        __IOM uint32_t FPCCR;    /* Offset: 0x004 (R/W)  Floating-Point Context Control Register */
        __IOM uint32_t FPCAR;    /* Offset: 0x008 (R/W)  Floating-Point Context Address Register */
        __IOM uint32_t FPDSCR;    /* Offset: 0x00C (R/W)  Floating-Point Default Status Control Register */
        __IM  uint32_t MVFR0;    /* Offset: 0x010 (R/ )  Media and FP Feature Register 0 */
        __IM  uint32_t MVFR1;    /* Offset: 0x014 (R/ )  Media and FP Feature Register 1 */
        __IM  uint32_t MVFR2;    /* Offset: 0x018 (R/ )  Media and FP Feature Register 2 */
} FPU_Type;

/* Floating-Point Context Control Register Definitions */
#define FPU_FPCCR_ASPEN_Pos                31U    /* FPCCR: ASPEN bit Position */
#define FPU_FPCCR_ASPEN_Msk                (1UL << FPU_FPCCR_ASPEN_Pos)    /* FPCCR: ASPEN bit Mask */

#define FPU_FPCCR_LSPEN_Pos                30U    /* FPCCR: LSPEN Position */
#define FPU_FPCCR_LSPEN_Msk                (1UL << FPU_FPCCR_LSPEN_Pos)    /* FPCCR: LSPEN bit Mask */

#define FPU_FPCCR_MONRDY_Pos                8U    /* FPCCR: MONRDY Position */
#define FPU_FPCCR_MONRDY_Msk               (1UL << FPU_FPCCR_MONRDY_Pos)    /* FPCCR: MONRDY bit Mask */

#define FPU_FPCCR_BFRDY_Pos                 6U    /* FPCCR: BFRDY Position */
#define FPU_FPCCR_BFRDY_Msk                (1UL << FPU_FPCCR_BFRDY_Pos)    /* FPCCR: BFRDY bit Mask */

#define FPU_FPCCR_MMRDY_Pos                 5U    /* FPCCR: MMRDY Position */
#define FPU_FPCCR_MMRDY_Msk                (1UL << FPU_FPCCR_MMRDY_Pos)    /* FPCCR: MMRDY bit Mask */

#define FPU_FPCCR_HFRDY_Pos                 4U    /* FPCCR: HFRDY Position */
#define FPU_FPCCR_HFRDY_Msk                (1UL << FPU_FPCCR_HFRDY_Pos)    /* FPCCR: HFRDY bit Mask */

#define FPU_FPCCR_THREAD_Pos                3U    /* FPCCR: processor mode bit Position */
#define FPU_FPCCR_THREAD_Msk               (1UL << FPU_FPCCR_THREAD_Pos)    /* FPCCR: processor mode active bit Mask */

#define FPU_FPCCR_USER_Pos                  1U    /* FPCCR: privilege level bit Position */
#define FPU_FPCCR_USER_Msk                 (1UL << FPU_FPCCR_USER_Pos)    /* FPCCR: privilege level bit Mask */

#define FPU_FPCCR_LSPACT_Pos                0U    /* FPCCR: Lazy state preservation active bit Position */
#define FPU_FPCCR_LSPACT_Msk               (1UL /*<< FPU_FPCCR_LSPACT_Pos*/)

/* Floating-Point Context Address Register Definitions */
#define FPU_FPCAR_ADDRESS_Pos               3U    /* FPCAR: ADDRESS bit Position */
#define FPU_FPCAR_ADDRESS_Msk              (0x1FFFFFFFUL << FPU_FPCAR_ADDRESS_Pos)    /* FPCAR: ADDRESS bit Mask */

/* Floating-Point Default Status Control Register Definitions */
#define FPU_FPDSCR_AHP_Pos                 26U    /* FPDSCR: AHP bit Position */
#define FPU_FPDSCR_AHP_Msk                 (1UL << FPU_FPDSCR_AHP_Pos)    /* FPDSCR: AHP bit Mask */

#define FPU_FPDSCR_DN_Pos                  25U    /* FPDSCR: DN bit Position */
#define FPU_FPDSCR_DN_Msk                  (1UL << FPU_FPDSCR_DN_Pos)    /* FPDSCR: DN bit Mask */

#define FPU_FPDSCR_FZ_Pos                  24U    /* FPDSCR: FZ bit Position */
#define FPU_FPDSCR_FZ_Msk                  (1UL << FPU_FPDSCR_FZ_Pos)    /* FPDSCR: FZ bit Mask */

#define FPU_FPDSCR_RMode_Pos               22U    /* FPDSCR: RMode bit Position */
#define FPU_FPDSCR_RMode_Msk               (3UL << FPU_FPDSCR_RMode_Pos)    /* FPDSCR: RMode bit Mask */

/* Media and FP Feature Register 0 Definitions */
#define FPU_MVFR0_FP_rounding_modes_Pos    28U    /* MVFR0: FP rounding modes bits Position */
#define FPU_MVFR0_FP_rounding_modes_Msk    (0xFUL << FPU_MVFR0_FP_rounding_modes_Pos)    /* MVFR0: FP rounding modes bits Mask */

#define FPU_MVFR0_Short_vectors_Pos        24U    /* MVFR0: Short vectors bits Position */
#define FPU_MVFR0_Short_vectors_Msk        (0xFUL << FPU_MVFR0_Short_vectors_Pos)    /* MVFR0: Short vectors bits Mask */

#define FPU_MVFR0_Square_root_Pos          20U    /* MVFR0: Square root bits Position */
#define FPU_MVFR0_Square_root_Msk          (0xFUL << FPU_MVFR0_Square_root_Pos)    /* MVFR0: Square root bits Mask */

#define FPU_MVFR0_Divide_Pos               16U    /* MVFR0: Divide bits Position */
#define FPU_MVFR0_Divide_Msk               (0xFUL << FPU_MVFR0_Divide_Pos)    /* MVFR0: Divide bits Mask */

#define FPU_MVFR0_FP_excep_trapping_Pos    12U    /* MVFR0: FP exception trapping bits Position */
#define FPU_MVFR0_FP_excep_trapping_Msk    (0xFUL << FPU_MVFR0_FP_excep_trapping_Pos)    /* MVFR0: FP exception trapping bits Mask */

#define FPU_MVFR0_Double_precision_Pos      8U    /* MVFR0: Double-precision bits Position */
#define FPU_MVFR0_Double_precision_Msk     (0xFUL << FPU_MVFR0_Double_precision_Pos)    /* MVFR0: Double-precision bits Mask */

#define FPU_MVFR0_Single_precision_Pos      4U    /* MVFR0: Single-precision bits Position */
#define FPU_MVFR0_Single_precision_Msk     (0xFUL << FPU_MVFR0_Single_precision_Pos)    /* MVFR0: Single-precision bits Mask */

#define FPU_MVFR0_A_SIMD_registers_Pos      0U    /* MVFR0: A_SIMD registers bits Position */
#define FPU_MVFR0_A_SIMD_registers_Msk     (0xFUL /*<< FPU_MVFR0_A_SIMD_registers_Pos*/)

/* Media and FP Feature Register 1 Definitions */
#define FPU_MVFR1_FP_fused_MAC_Pos         28U    /* MVFR1: FP fused MAC bits Position */
#define FPU_MVFR1_FP_fused_MAC_Msk         (0xFUL << FPU_MVFR1_FP_fused_MAC_Pos)    /* MVFR1: FP fused MAC bits Mask */

#define FPU_MVFR1_FP_HPFP_Pos              24U    /* MVFR1: FP HPFP bits Position */
#define FPU_MVFR1_FP_HPFP_Msk              (0xFUL << FPU_MVFR1_FP_HPFP_Pos)    /* MVFR1: FP HPFP bits Mask */

#define FPU_MVFR1_D_NaN_mode_Pos            4U    /* MVFR1: D_NaN mode bits Position */
#define FPU_MVFR1_D_NaN_mode_Msk           (0xFUL << FPU_MVFR1_D_NaN_mode_Pos)    /* MVFR1: D_NaN mode bits Mask */

#define FPU_MVFR1_FtZ_mode_Pos              0U    /* MVFR1: FtZ mode bits Position */
#define FPU_MVFR1_FtZ_mode_Msk             (0xFUL /*<< FPU_MVFR1_FtZ_mode_Pos*/)

/* Media and FP Feature Register 2 Definitions */

#define FPU_MVFR2_VFP_Misc_Pos              4U    /* MVFR2: VFP Misc bits Position */
#define FPU_MVFR2_VFP_Misc_Msk             (0xFUL << FPU_MVFR2_VFP_Misc_Pos)    /* MVFR2: VFP Misc bits Mask */

typedef struct
{
        __IOM uint32_t DHCSR;    /* Offset: 0x000 (R/W)  Debug Halting Control and Status Register */
        __OM  uint32_t DCRSR;    /* Offset: 0x004 ( /W)  Debug Core Register Selector Register */
        __IOM uint32_t DCRDR;    /* Offset: 0x008 (R/W)  Debug Core Register Data Register */
        __IOM uint32_t DEMCR;    /* Offset: 0x00C (R/W)  Debug Exception and Monitor Control Register */
} CoreDebug_Type;

/* Debug Halting Control and Status Register Definitions */
#define CoreDebug_DHCSR_DBGKEY_Pos         16U    /* CoreDebug DHCSR: DBGKEY Position */
#define CoreDebug_DHCSR_DBGKEY_Msk         (0xFFFFUL << CoreDebug_DHCSR_DBGKEY_Pos)    /* CoreDebug DHCSR: DBGKEY Mask */

#define CoreDebug_DHCSR_S_RESET_ST_Pos     25U    /* CoreDebug DHCSR: S_RESET_ST Position */
#define CoreDebug_DHCSR_S_RESET_ST_Msk     (1UL << CoreDebug_DHCSR_S_RESET_ST_Pos)    /* CoreDebug DHCSR: S_RESET_ST Mask */

#define CoreDebug_DHCSR_S_RETIRE_ST_Pos    24U    /* CoreDebug DHCSR: S_RETIRE_ST Position */
#define CoreDebug_DHCSR_S_RETIRE_ST_Msk    (1UL << CoreDebug_DHCSR_S_RETIRE_ST_Pos)    /* CoreDebug DHCSR: S_RETIRE_ST Mask */

#define CoreDebug_DHCSR_S_LOCKUP_Pos       19U    /* CoreDebug DHCSR: S_LOCKUP Position */
#define CoreDebug_DHCSR_S_LOCKUP_Msk       (1UL << CoreDebug_DHCSR_S_LOCKUP_Pos)    /* CoreDebug DHCSR: S_LOCKUP Mask */

#define CoreDebug_DHCSR_S_SLEEP_Pos        18U    /* CoreDebug DHCSR: S_SLEEP Position */
#define CoreDebug_DHCSR_S_SLEEP_Msk        (1UL << CoreDebug_DHCSR_S_SLEEP_Pos)    /* CoreDebug DHCSR: S_SLEEP Mask */

#define CoreDebug_DHCSR_S_HALT_Pos         17U    /* CoreDebug DHCSR: S_HALT Position */
#define CoreDebug_DHCSR_S_HALT_Msk         (1UL << CoreDebug_DHCSR_S_HALT_Pos)    /* CoreDebug DHCSR: S_HALT Mask */

#define CoreDebug_DHCSR_S_REGRDY_Pos       16U    /* CoreDebug DHCSR: S_REGRDY Position */
#define CoreDebug_DHCSR_S_REGRDY_Msk       (1UL << CoreDebug_DHCSR_S_REGRDY_Pos)    /* CoreDebug DHCSR: S_REGRDY Mask */

#define CoreDebug_DHCSR_C_SNAPSTALL_Pos     5U    /* CoreDebug DHCSR: C_SNAPSTALL Position */
#define CoreDebug_DHCSR_C_SNAPSTALL_Msk    (1UL << CoreDebug_DHCSR_C_SNAPSTALL_Pos)    /* CoreDebug DHCSR: C_SNAPSTALL Mask */

#define CoreDebug_DHCSR_C_MASKINTS_Pos      3U    /* CoreDebug DHCSR: C_MASKINTS Position */
#define CoreDebug_DHCSR_C_MASKINTS_Msk     (1UL << CoreDebug_DHCSR_C_MASKINTS_Pos)    /* CoreDebug DHCSR: C_MASKINTS Mask */

#define CoreDebug_DHCSR_C_STEP_Pos          2U    /* CoreDebug DHCSR: C_STEP Position */
#define CoreDebug_DHCSR_C_STEP_Msk         (1UL << CoreDebug_DHCSR_C_STEP_Pos)    /* CoreDebug DHCSR: C_STEP Mask */

#define CoreDebug_DHCSR_C_HALT_Pos          1U    /* CoreDebug DHCSR: C_HALT Position */
#define CoreDebug_DHCSR_C_HALT_Msk         (1UL << CoreDebug_DHCSR_C_HALT_Pos)    /* CoreDebug DHCSR: C_HALT Mask */

#define CoreDebug_DHCSR_C_DEBUGEN_Pos       0U    /* CoreDebug DHCSR: C_DEBUGEN Position */
#define CoreDebug_DHCSR_C_DEBUGEN_Msk      (1UL /*<< CoreDebug_DHCSR_C_DEBUGEN_Pos*/)

/* Debug Core Register Selector Register Definitions */
#define CoreDebug_DCRSR_REGWnR_Pos         16U    /* CoreDebug DCRSR: REGWnR Position */
#define CoreDebug_DCRSR_REGWnR_Msk         (1UL << CoreDebug_DCRSR_REGWnR_Pos)    /* CoreDebug DCRSR: REGWnR Mask */

#define CoreDebug_DCRSR_REGSEL_Pos          0U    /* CoreDebug DCRSR: REGSEL Position */
#define CoreDebug_DCRSR_REGSEL_Msk         (0x1FUL /*<< CoreDebug_DCRSR_REGSEL_Pos*/)

/* Debug Exception and Monitor Control Register Definitions */
#define CoreDebug_DEMCR_TRCENA_Pos         24U    /* CoreDebug DEMCR: TRCENA Position */
#define CoreDebug_DEMCR_TRCENA_Msk         (1UL << CoreDebug_DEMCR_TRCENA_Pos)    /* CoreDebug DEMCR: TRCENA Mask */

#define CoreDebug_DEMCR_MON_REQ_Pos        19U    /* CoreDebug DEMCR: MON_REQ Position */
#define CoreDebug_DEMCR_MON_REQ_Msk        (1UL << CoreDebug_DEMCR_MON_REQ_Pos)    /* CoreDebug DEMCR: MON_REQ Mask */

#define CoreDebug_DEMCR_MON_STEP_Pos       18U    /* CoreDebug DEMCR: MON_STEP Position */
#define CoreDebug_DEMCR_MON_STEP_Msk       (1UL << CoreDebug_DEMCR_MON_STEP_Pos)    /* CoreDebug DEMCR: MON_STEP Mask */

#define CoreDebug_DEMCR_MON_PEND_Pos       17U    /* CoreDebug DEMCR: MON_PEND Position */
#define CoreDebug_DEMCR_MON_PEND_Msk       (1UL << CoreDebug_DEMCR_MON_PEND_Pos)    /* CoreDebug DEMCR: MON_PEND Mask */

#define CoreDebug_DEMCR_MON_EN_Pos         16U    /* CoreDebug DEMCR: MON_EN Position */
#define CoreDebug_DEMCR_MON_EN_Msk         (1UL << CoreDebug_DEMCR_MON_EN_Pos)    /* CoreDebug DEMCR: MON_EN Mask */

#define CoreDebug_DEMCR_VC_HARDERR_Pos     10U    /* CoreDebug DEMCR: VC_HARDERR Position */
#define CoreDebug_DEMCR_VC_HARDERR_Msk     (1UL << CoreDebug_DEMCR_VC_HARDERR_Pos)    /* CoreDebug DEMCR: VC_HARDERR Mask */

#define CoreDebug_DEMCR_VC_INTERR_Pos       9U    /* CoreDebug DEMCR: VC_INTERR Position */
#define CoreDebug_DEMCR_VC_INTERR_Msk      (1UL << CoreDebug_DEMCR_VC_INTERR_Pos)    /* CoreDebug DEMCR: VC_INTERR Mask */

#define CoreDebug_DEMCR_VC_BUSERR_Pos       8U    /* CoreDebug DEMCR: VC_BUSERR Position */
#define CoreDebug_DEMCR_VC_BUSERR_Msk      (1UL << CoreDebug_DEMCR_VC_BUSERR_Pos)    /* CoreDebug DEMCR: VC_BUSERR Mask */

#define CoreDebug_DEMCR_VC_STATERR_Pos      7U    /* CoreDebug DEMCR: VC_STATERR Position */
#define CoreDebug_DEMCR_VC_STATERR_Msk     (1UL << CoreDebug_DEMCR_VC_STATERR_Pos)    /* CoreDebug DEMCR: VC_STATERR Mask */

#define CoreDebug_DEMCR_VC_CHKERR_Pos       6U    /* CoreDebug DEMCR: VC_CHKERR Position */
#define CoreDebug_DEMCR_VC_CHKERR_Msk      (1UL << CoreDebug_DEMCR_VC_CHKERR_Pos)    /* CoreDebug DEMCR: VC_CHKERR Mask */

#define CoreDebug_DEMCR_VC_NOCPERR_Pos      5U    /* CoreDebug DEMCR: VC_NOCPERR Position */
#define CoreDebug_DEMCR_VC_NOCPERR_Msk     (1UL << CoreDebug_DEMCR_VC_NOCPERR_Pos)    /* CoreDebug DEMCR: VC_NOCPERR Mask */

#define CoreDebug_DEMCR_VC_MMERR_Pos        4U    /* CoreDebug DEMCR: VC_MMERR Position */
#define CoreDebug_DEMCR_VC_MMERR_Msk       (1UL << CoreDebug_DEMCR_VC_MMERR_Pos)    /* CoreDebug DEMCR: VC_MMERR Mask */

#define CoreDebug_DEMCR_VC_CORERESET_Pos    0U    /* CoreDebug DEMCR: VC_CORERESET Position */
#define CoreDebug_DEMCR_VC_CORERESET_Msk   (1UL /*<< CoreDebug_DEMCR_VC_CORERESET_Pos*/)

#define _VAL2FLD(field, value)    (((uint32_t)(value) << field ## _Pos) & field ## _Msk)

#define _FLD2VAL(field, value)    (((uint32_t)(value) & field ## _Msk) >> field ## _Pos)

/* Memory mapping of Core Hardware */
#define SCS_BASE            (0xE000E000UL)    /* System Control Space Base Address */
#define ITM_BASE            (0xE0000000UL)    /* ITM Base Address */
#define DWT_BASE            (0xE0001000UL)    /* DWT Base Address */
#define TPI_BASE            (0xE0040000UL)    /* TPI Base Address */
#define CoreDebug_BASE      (0xE000EDF0UL)    /* Core Debug Base Address */
#define SysTick_BASE        (SCS_BASE +  0x0010UL)    /* SysTick Base Address */
#define NVIC_BASE           (SCS_BASE +  0x0100UL)    /* NVIC Base Address */
#define SCB_BASE            (SCS_BASE +  0x0D00UL)    /* System Control Block Base Address */

#define SCnSCB              ((SCnSCB_Type    *)     SCS_BASE      )    /* System control Register not in SCB */
#define SCB                 ((SCB_Type       *)     SCB_BASE      )    /* SCB configuration struct */
#define SysTick             ((SysTick_Type   *)     SysTick_BASE  )    /* SysTick configuration struct */
#define NVIC                ((NVIC_Type      *)     NVIC_BASE     )    /* NVIC configuration struct */
#define ITM                 ((ITM_Type       *)     ITM_BASE      )    /* ITM configuration struct */
#define DWT                 ((DWT_Type       *)     DWT_BASE      )    /* DWT configuration struct */
#define TPI                 ((TPI_Type       *)     TPI_BASE      )    /* TPI configuration struct */
#define CoreDebug           ((CoreDebug_Type *)     CoreDebug_BASE)    /* Core Debug configuration struct */

#if defined (__MPU_PRESENT) && (__MPU_PRESENT == 1U)
        #define MPU_BASE          (SCS_BASE +  0x0D90UL)    /* Memory Protection Unit */
        #define MPU               ((MPU_Type       *)     MPU_BASE      )    /* Memory Protection Unit */
#endif

#define FPU_BASE            (SCS_BASE +  0x0F30UL)    /* Floating Point Unit */
#define FPU                 ((FPU_Type       *)     FPU_BASE      )    /* Floating Point Unit */

/*******************************************************************************
 *                Hardware Abstraction Layer
  Core Function Interface contains:
  - Core NVIC Functions
  - Core SysTick Functions
  - Core Debug Functions
  - Core Register Access Functions
 ******************************************************************************/

/* ##########################   NVIC functions  #################################### */

#ifdef CMSIS_NVIC_VIRTUAL
        #ifndef CMSIS_NVIC_VIRTUAL_HEADER_FILE
                #define CMSIS_NVIC_VIRTUAL_HEADER_FILE "cmsis_nvic_virtual.h"
        #endif
        #include CMSIS_NVIC_VIRTUAL_HEADER_FILE
#else
        #define NVIC_SetPriorityGrouping    __NVIC_SetPriorityGrouping
        #define NVIC_GetPriorityGrouping    __NVIC_GetPriorityGrouping
        #define NVIC_EnableIRQ              __NVIC_EnableIRQ
        #define NVIC_GetEnableIRQ           __NVIC_GetEnableIRQ
        #define NVIC_DisableIRQ             __NVIC_DisableIRQ
        #define NVIC_GetPendingIRQ          __NVIC_GetPendingIRQ
        #define NVIC_SetPendingIRQ          __NVIC_SetPendingIRQ
        #define NVIC_ClearPendingIRQ        __NVIC_ClearPendingIRQ
        #define NVIC_GetActive              __NVIC_GetActive
        #define NVIC_SetPriority            __NVIC_SetPriority
        #define NVIC_GetPriority            __NVIC_GetPriority
        #define NVIC_SystemReset            __NVIC_SystemReset
#endif /* CMSIS_NVIC_VIRTUAL */

#ifdef CMSIS_VECTAB_VIRTUAL
        #ifndef CMSIS_VECTAB_VIRTUAL_HEADER_FILE
                #define CMSIS_VECTAB_VIRTUAL_HEADER_FILE "cmsis_vectab_virtual.h"
        #endif
        #include CMSIS_VECTAB_VIRTUAL_HEADER_FILE
#else
        #define NVIC_SetVector              __NVIC_SetVector
        #define NVIC_GetVector              __NVIC_GetVector
#endif  /* (CMSIS_VECTAB_VIRTUAL) */

#define NVIC_USER_IRQ_OFFSET          16

/* The following EXC_RETURN values are saved the LR on exception entry */
#define EXC_RETURN_HANDLER         (0xFFFFFFF1UL)     /* return to Handler mode, uses MSP after return                               */
#define EXC_RETURN_THREAD_MSP      (0xFFFFFFF9UL)     /* return to Thread mode, uses MSP after return                                */
#define EXC_RETURN_THREAD_PSP      (0xFFFFFFFDUL)     /* return to Thread mode, uses PSP after return                                */
#define EXC_RETURN_HANDLER_FPU     (0xFFFFFFE1UL)     /* return to Handler mode, uses MSP after return, restore floating-point state */
#define EXC_RETURN_THREAD_MSP_FPU  (0xFFFFFFE9UL)     /* return to Thread mode, uses MSP after return, restore floating-point state  */
#define EXC_RETURN_THREAD_PSP_FPU  (0xFFFFFFEDUL)     /* return to Thread mode, uses PSP after return, restore floating-point state  */

__STATIC_INLINE void __NVIC_SetPriorityGrouping(uint32_t PriorityGroup)
{
        uint32_t reg_value;
        uint32_t PriorityGroupTmp = (PriorityGroup & (uint32_t)0x07UL);             /* only values 0..7 are used          */

        reg_value  =  SCB->AIRCR;                                                   /* read old register configuration    */
        reg_value &= ~((uint32_t)(SCB_AIRCR_VECTKEY_Msk | SCB_AIRCR_PRIGROUP_Msk)); /* clear bits to change               */
        reg_value  =  (reg_value                                   |
                ((uint32_t)0x5FAUL << SCB_AIRCR_VECTKEY_Pos) |
                (PriorityGroupTmp << SCB_AIRCR_PRIGROUP_Pos)  );              /* Insert write key and priority group */
  SCB->AIRCR =  reg_value;
}

__STATIC_INLINE uint32_t __NVIC_GetPriorityGrouping(void)
{
        return ((uint32_t)((SCB->AIRCR & SCB_AIRCR_PRIGROUP_Msk) >> SCB_AIRCR_PRIGROUP_Pos));
}

__STATIC_INLINE void __NVIC_EnableIRQ(IRQn_Type IRQn)
{
        if ((int32_t)(IRQn) >= 0)
        {
                __COMPILER_BARRIER();
    NVIC->ISER[(((uint32_t)IRQn) >> 5UL)] = (uint32_t)(1UL << (((uint32_t)IRQn) & 0x1FUL));
                __COMPILER_BARRIER();
        }
}

__STATIC_INLINE uint32_t __NVIC_GetEnableIRQ(IRQn_Type IRQn)
{
        if ((int32_t)(IRQn) >= 0)
        {
                return((uint32_t)(((NVIC->ISER[(((uint32_t)IRQn) >> 5UL)] & (1UL << (((uint32_t)IRQn) & 0x1FUL))) != 0UL) ? 1UL : 0UL));
        }
        else
        {
                return(0U);
        }
}

__STATIC_INLINE void __NVIC_DisableIRQ(IRQn_Type IRQn)
{
        if ((int32_t)(IRQn) >= 0)
        {
    NVIC->ICER[(((uint32_t)IRQn) >> 5UL)] = (uint32_t)(1UL << (((uint32_t)IRQn) & 0x1FUL));
                __DSB();
                __ISB();
        }
}

__STATIC_INLINE uint32_t __NVIC_GetPendingIRQ(IRQn_Type IRQn)
{
        if ((int32_t)(IRQn) >= 0)
        {
                return((uint32_t)(((NVIC->ISPR[(((uint32_t)IRQn) >> 5UL)] & (1UL << (((uint32_t)IRQn) & 0x1FUL))) != 0UL) ? 1UL : 0UL));
        }
        else
        {
                return(0U);
        }
}

__STATIC_INLINE void __NVIC_SetPendingIRQ(IRQn_Type IRQn)
{
        if ((int32_t)(IRQn) >= 0)
        {
    NVIC->ISPR[(((uint32_t)IRQn) >> 5UL)] = (uint32_t)(1UL << (((uint32_t)IRQn) & 0x1FUL));
        }
}

__STATIC_INLINE void __NVIC_ClearPendingIRQ(IRQn_Type IRQn)
{
        if ((int32_t)(IRQn) >= 0)
        {
    NVIC->ICPR[(((uint32_t)IRQn) >> 5UL)] = (uint32_t)(1UL << (((uint32_t)IRQn) & 0x1FUL));
        }
}

__STATIC_INLINE uint32_t __NVIC_GetActive(IRQn_Type IRQn)
{
        if ((int32_t)(IRQn) >= 0)
        {
                return((uint32_t)(((NVIC->IABR[(((uint32_t)IRQn) >> 5UL)] & (1UL << (((uint32_t)IRQn) & 0x1FUL))) != 0UL) ? 1UL : 0UL));
        }
        else
        {
                return(0U);
        }
}

__STATIC_INLINE void __NVIC_SetPriority(IRQn_Type IRQn, uint32_t priority)
{
        if ((int32_t)(IRQn) >= 0)
        {
    NVIC->IP[((uint32_t)IRQn)]               = (uint8_t)((priority << (8U - __NVIC_PRIO_BITS)) & (uint32_t)0xFFUL);
        }
        else
        {
    SCB->SHP[(((uint32_t)IRQn) & 0xFUL)-4UL] = (uint8_t)((priority << (8U - __NVIC_PRIO_BITS)) & (uint32_t)0xFFUL);
        }
}

__STATIC_INLINE uint32_t __NVIC_GetPriority(IRQn_Type IRQn)
{

        if ((int32_t)(IRQn) >= 0)
        {
                return(((uint32_t)NVIC->IP[((uint32_t)IRQn)]               >> (8U - __NVIC_PRIO_BITS)));
        }
        else
        {
                return(((uint32_t)SCB->SHP[(((uint32_t)IRQn) & 0xFUL)-4UL] >> (8U - __NVIC_PRIO_BITS)));
        }
}

__STATIC_INLINE uint32_t NVIC_EncodePriority (uint32_t PriorityGroup, uint32_t PreemptPriority, uint32_t SubPriority)
{
        uint32_t PriorityGroupTmp = (PriorityGroup & (uint32_t)0x07UL);   /* only values 0..7 are used          */
        uint32_t PreemptPriorityBits;
        uint32_t SubPriorityBits;

        PreemptPriorityBits = ((7UL - PriorityGroupTmp) > (uint32_t)(__NVIC_PRIO_BITS)) ? (uint32_t)(__NVIC_PRIO_BITS) : (uint32_t)(7UL - PriorityGroupTmp);
        SubPriorityBits     = ((PriorityGroupTmp + (uint32_t)(__NVIC_PRIO_BITS)) < (uint32_t)7UL) ? (uint32_t)0UL : (uint32_t)((PriorityGroupTmp - 7UL) + (uint32_t)(__NVIC_PRIO_BITS));

        return (
           ((PreemptPriority & (uint32_t)((1UL << (PreemptPriorityBits)) - 1UL)) << SubPriorityBits) |
           ((SubPriority     & (uint32_t)((1UL << (SubPriorityBits    )) - 1UL)))
         );
}

__STATIC_INLINE void NVIC_DecodePriority (uint32_t Priority, uint32_t PriorityGroup, uint32_t* const pPreemptPriority, uint32_t* const pSubPriority)
{
        uint32_t PriorityGroupTmp = (PriorityGroup & (uint32_t)0x07UL);   /* only values 0..7 are used          */
        uint32_t PreemptPriorityBits;
        uint32_t SubPriorityBits;

        PreemptPriorityBits = ((7UL - PriorityGroupTmp) > (uint32_t)(__NVIC_PRIO_BITS)) ? (uint32_t)(__NVIC_PRIO_BITS) : (uint32_t)(7UL - PriorityGroupTmp);
        SubPriorityBits     = ((PriorityGroupTmp + (uint32_t)(__NVIC_PRIO_BITS)) < (uint32_t)7UL) ? (uint32_t)0UL : (uint32_t)((PriorityGroupTmp - 7UL) + (uint32_t)(__NVIC_PRIO_BITS));

  *pPreemptPriority = (Priority >> SubPriorityBits) & (uint32_t)((1UL << (PreemptPriorityBits)) - 1UL);
  *pSubPriority     = (Priority                   ) & (uint32_t)((1UL << (SubPriorityBits    )) - 1UL);
}

__STATIC_INLINE void __NVIC_SetVector(IRQn_Type IRQn, uint32_t vector)
{
        uint32_t vectors = (uint32_t )SCB->VTOR;
  (* (int *) (vectors + ((int32_t)IRQn + NVIC_USER_IRQ_OFFSET) * 4)) = vector;
  /* ARM Application Note 321 states that the M4 does not require the architectural barrier */
}

__STATIC_INLINE uint32_t __NVIC_GetVector(IRQn_Type IRQn)
{
        uint32_t vectors = (uint32_t )SCB->VTOR;
        return (uint32_t)(* (int *) (vectors + ((int32_t)IRQn + NVIC_USER_IRQ_OFFSET) * 4));
}

__NO_RETURN __STATIC_INLINE void __NVIC_SystemReset(void)
{
        __DSB();                                                          /* Ensure all outstanding memory accesses included
                                                                       buffered write are completed before reset */
  SCB->AIRCR  = (uint32_t)((0x5FAUL << SCB_AIRCR_VECTKEY_Pos)    |
                           (SCB->AIRCR & SCB_AIRCR_PRIGROUP_Msk) |
                            SCB_AIRCR_SYSRESETREQ_Msk    );         /* Keep priority group unchanged */
        __DSB();                                                          /* Ensure completion of memory access */

        for(;;)                                                           /* wait until reset */
        {
                __NOP();
        }
}

/* ##########################  MPU functions  #################################### */

#if defined (__MPU_PRESENT) && (__MPU_PRESENT == 1U)

/*
 * Copyright (c) 2017-2019 Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Licensed under the Apache License, Version 2.0 (the License); you may
 * not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an AS IS BASIS, WITHOUT
 * WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#if   defined ( __ICCARM__ )
        #pragma system_include         /* treat file as system include file for MISRA check */
#elif defined (__clang__)
        #pragma clang system_header    /* treat file as system include file */
#endif

#ifndef ARM_MPU_ARMV7_H
#define ARM_MPU_ARMV7_H

#define ARM_MPU_REGION_SIZE_32B      ((uint8_t)0x04U)
#define ARM_MPU_REGION_SIZE_64B      ((uint8_t)0x05U)
#define ARM_MPU_REGION_SIZE_128B     ((uint8_t)0x06U)
#define ARM_MPU_REGION_SIZE_256B     ((uint8_t)0x07U)
#define ARM_MPU_REGION_SIZE_512B     ((uint8_t)0x08U)
#define ARM_MPU_REGION_SIZE_1KB      ((uint8_t)0x09U)
#define ARM_MPU_REGION_SIZE_2KB      ((uint8_t)0x0AU)
#define ARM_MPU_REGION_SIZE_4KB      ((uint8_t)0x0BU)
#define ARM_MPU_REGION_SIZE_8KB      ((uint8_t)0x0CU)
#define ARM_MPU_REGION_SIZE_16KB     ((uint8_t)0x0DU)
#define ARM_MPU_REGION_SIZE_32KB     ((uint8_t)0x0EU)
#define ARM_MPU_REGION_SIZE_64KB     ((uint8_t)0x0FU)
#define ARM_MPU_REGION_SIZE_128KB    ((uint8_t)0x10U)
#define ARM_MPU_REGION_SIZE_256KB    ((uint8_t)0x11U)
#define ARM_MPU_REGION_SIZE_512KB    ((uint8_t)0x12U)
#define ARM_MPU_REGION_SIZE_1MB      ((uint8_t)0x13U)
#define ARM_MPU_REGION_SIZE_2MB      ((uint8_t)0x14U)
#define ARM_MPU_REGION_SIZE_4MB      ((uint8_t)0x15U)
#define ARM_MPU_REGION_SIZE_8MB      ((uint8_t)0x16U)
#define ARM_MPU_REGION_SIZE_16MB     ((uint8_t)0x17U)
#define ARM_MPU_REGION_SIZE_32MB     ((uint8_t)0x18U)
#define ARM_MPU_REGION_SIZE_64MB     ((uint8_t)0x19U)
#define ARM_MPU_REGION_SIZE_128MB    ((uint8_t)0x1AU)
#define ARM_MPU_REGION_SIZE_256MB    ((uint8_t)0x1BU)
#define ARM_MPU_REGION_SIZE_512MB    ((uint8_t)0x1CU)
#define ARM_MPU_REGION_SIZE_1GB      ((uint8_t)0x1DU)
#define ARM_MPU_REGION_SIZE_2GB      ((uint8_t)0x1EU)
#define ARM_MPU_REGION_SIZE_4GB      ((uint8_t)0x1FU)

#define ARM_MPU_AP_NONE 0U
#define ARM_MPU_AP_PRIV 1U
#define ARM_MPU_AP_URO  2U
#define ARM_MPU_AP_FULL 3U
#define ARM_MPU_AP_PRO  5U
#define ARM_MPU_AP_RO   6U

#define ARM_MPU_RBAR(Region, BaseAddress) \
  (((BaseAddress) & MPU_RBAR_ADDR_Msk) |  \
   ((Region) & MPU_RBAR_REGION_Msk)    |  \
   (MPU_RBAR_VALID_Msk))

#define ARM_MPU_ACCESS_(TypeExtField, IsShareable, IsCacheable, IsBufferable)   \
  ((((TypeExtField) << MPU_RASR_TEX_Pos) & MPU_RASR_TEX_Msk)                  | \
   (((IsShareable)  << MPU_RASR_S_Pos)   & MPU_RASR_S_Msk)                    | \
   (((IsCacheable)  << MPU_RASR_C_Pos)   & MPU_RASR_C_Msk)                    | \
   (((IsBufferable) << MPU_RASR_B_Pos)   & MPU_RASR_B_Msk))

#define ARM_MPU_RASR_EX(DisableExec, AccessPermission, AccessAttributes, SubRegionDisable, Size)    \
  ((((DisableExec)      << MPU_RASR_XN_Pos)   & MPU_RASR_XN_Msk)                                  | \
   (((AccessPermission) << MPU_RASR_AP_Pos)   & MPU_RASR_AP_Msk)                                  | \
   (((AccessAttributes) & (MPU_RASR_TEX_Msk | MPU_RASR_S_Msk | MPU_RASR_C_Msk | MPU_RASR_B_Msk))) | \
   (((SubRegionDisable) << MPU_RASR_SRD_Pos)  & MPU_RASR_SRD_Msk)                                 | \
   (((Size)             << MPU_RASR_SIZE_Pos) & MPU_RASR_SIZE_Msk)                                | \
   (((MPU_RASR_ENABLE_Msk))))

#define ARM_MPU_RASR(DisableExec, AccessPermission, TypeExtField, IsShareable, IsCacheable, IsBufferable, SubRegionDisable, Size) \
        ARM_MPU_RASR_EX(DisableExec, AccessPermission, ARM_MPU_ACCESS_(TypeExtField, IsShareable, IsCacheable, IsBufferable), SubRegionDisable, Size)

#define ARM_MPU_ACCESS_ORDERED ARM_MPU_ACCESS_(0U, 1U, 0U, 0U)

#define ARM_MPU_ACCESS_DEVICE(IsShareable) ((IsShareable) ? ARM_MPU_ACCESS_(0U, 1U, 0U, 1U) : ARM_MPU_ACCESS_(2U, 0U, 0U, 0U))

#define ARM_MPU_ACCESS_NORMAL(OuterCp, InnerCp, IsShareable) ARM_MPU_ACCESS_((4U | (OuterCp)), IsShareable, ((InnerCp) & 2U), ((InnerCp) & 1U))

#define ARM_MPU_CACHEP_NOCACHE 0U

#define ARM_MPU_CACHEP_WB_WRA 1U

#define ARM_MPU_CACHEP_WT_NWA 2U

#define ARM_MPU_CACHEP_WB_NWA 3U

typedef struct {
        uint32_t RBAR;
        uint32_t RASR;
} ARM_MPU_Region_t;

__STATIC_INLINE void ARM_MPU_Enable(uint32_t MPU_Control)
{
  MPU->CTRL = MPU_Control | MPU_CTRL_ENABLE_Msk;
#ifdef SCB_SHCSR_MEMFAULTENA_Msk
  SCB->SHCSR |= SCB_SHCSR_MEMFAULTENA_Msk;
#endif
        __DSB();
        __ISB();
}

__STATIC_INLINE void ARM_MPU_Disable(void)
{
        __DMB();
#ifdef SCB_SHCSR_MEMFAULTENA_Msk
  SCB->SHCSR &= ~SCB_SHCSR_MEMFAULTENA_Msk;
#endif
  MPU->CTRL  &= ~MPU_CTRL_ENABLE_Msk;
}

__STATIC_INLINE void ARM_MPU_ClrRegion(uint32_t rnr)
{
  MPU->RNR = rnr;
  MPU->RASR = 0U;
}

__STATIC_INLINE void ARM_MPU_SetRegion(uint32_t rbar, uint32_t rasr)
{
  MPU->RBAR = rbar;
  MPU->RASR = rasr;
}

__STATIC_INLINE void ARM_MPU_SetRegionEx(uint32_t rnr, uint32_t rbar, uint32_t rasr)
{
  MPU->RNR = rnr;
  MPU->RBAR = rbar;
  MPU->RASR = rasr;
}

__STATIC_INLINE void ARM_MPU_OrderedMemcpy(volatile uint32_t* dst, const uint32_t* __RESTRICT src, uint32_t len)
{
        uint32_t i;
        for (i = 0U; i < len; ++i)
        {
    dst[i] = src[i];
        }
}

__STATIC_INLINE void ARM_MPU_Load(ARM_MPU_Region_t const* table, uint32_t cnt)
{
        const uint32_t rowWordSize = sizeof(ARM_MPU_Region_t)/4U;
        while (cnt > MPU_TYPE_RALIASES) {
                ARM_MPU_OrderedMemcpy(&(MPU->RBAR), &(table->RBAR), MPU_TYPE_RALIASES*rowWordSize);
                table += MPU_TYPE_RALIASES;
                cnt -= MPU_TYPE_RALIASES;
        }
        ARM_MPU_OrderedMemcpy(&(MPU->RBAR), &(table->RBAR), cnt*rowWordSize);
}

#endif

#endif

/* ##########################  FPU functions  #################################### */

__STATIC_INLINE uint32_t SCB_GetFPUType(void)
{
        uint32_t mvfr0;

        mvfr0 = FPU->MVFR0;
        if      ((mvfr0 & (FPU_MVFR0_Single_precision_Msk | FPU_MVFR0_Double_precision_Msk)) == 0x020U)
        {
                return 1U;           /* Single precision FPU */
        }
        else
        {
                return 0U;           /* No FPU */
        }
}

/* ##################################    SysTick function  ############################################ */

#if defined (__Vendor_SysTickConfig) && (__Vendor_SysTickConfig == 0U)

__STATIC_INLINE uint32_t SysTick_Config(uint32_t ticks)
{
        if ((ticks - 1UL) > SysTick_LOAD_RELOAD_Msk)
        {
                return (1UL);                                                   /* Reload value impossible */
        }

  SysTick->LOAD  = (uint32_t)(ticks - 1UL);                         /* set reload register */
        NVIC_SetPriority (SysTick_IRQn, (1UL << __NVIC_PRIO_BITS) - 1UL); /* set Priority for Systick Interrupt */
  SysTick->VAL   = 0UL;                                             /* Load the SysTick Counter Value */
  SysTick->CTRL  = SysTick_CTRL_CLKSOURCE_Msk |
                   SysTick_CTRL_TICKINT_Msk   |
                   SysTick_CTRL_ENABLE_Msk;                         /* Enable SysTick IRQ and SysTick Timer */
        return (0UL);                                                     /* Function successful */
}

#endif

/* ##################################### Debug In/Output function ########################################### */

extern volatile int32_t ITM_RxBuffer;    /* External variable to receive characters. */
#define                 ITM_RXBUFFER_EMPTY  ((int32_t)0x5AA55AA5U)    /* Value identifying \ref ITM_RxBuffer is ready for next character. */

__STATIC_INLINE uint32_t ITM_SendChar (uint32_t ch)
{
        if (((ITM->TCR & ITM_TCR_ITMENA_Msk) != 0UL) &&      /* ITM enabled */
      ((ITM->TER & 1UL               ) != 0UL)   )     /* ITM Port #0 enabled */
        {
                while (ITM->PORT[0U].u32 == 0UL)
                {
                        __NOP();
                }
    ITM->PORT[0U].u8 = (uint8_t)ch;
        }
        return (ch);
}

__STATIC_INLINE int32_t ITM_ReceiveChar (void)
{
        int32_t ch = -1;                           /* no character available */

        if (ITM_RxBuffer != ITM_RXBUFFER_EMPTY)
        {
                ch = ITM_RxBuffer;
                ITM_RxBuffer = ITM_RXBUFFER_EMPTY;       /* ready for next character */
        }

        return (ch);
}

__STATIC_INLINE int32_t ITM_CheckChar (void)
{

        if (ITM_RxBuffer == ITM_RXBUFFER_EMPTY)
        {
                return (0);                              /* no character available */
        }
        else
        {
                return (1);                              /*    character available */
        }
}

#ifdef __cplusplus
}
#endif

#endif /* __CORE_CM4_H_DEPENDANT */

#endif /* __CMSIS_GENERIC */
