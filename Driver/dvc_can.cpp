/**
 * @file dvc_can.cpp
 * @author LiQun (liqunyan1014@gmail.com)
 * @brief 
 * @version 0.1
 * @date 2026-12-01
 * 
 * @copyright Copyright (c) 2026
 * 
 */
#include "dvc_can.hpp"

constexpr uintptr_t ram_base     = SRAMCAN_BASE + (2u * 0x350u);
constexpr uintptr_t RX_FIFO0     = ram_base + 0xB0u;
constexpr uintptr_t TX_FIFO      = ram_base + 0x278u;
constexpr uint32_t  element_size = 72u;
constexpr uint32_t  Extended_ID  = 1u << 30u;
constexpr uint32_t  ID_Mask      = 0x1FFFFFFFu;

Can_Handler& can_callback() {
        static Can_Handler callback = nullptr;
        return callback;
}

void CAN_Config(Can_Handler on_frame) {
        can_callback() = on_frame;

        MODIFY_REG(RCC->CCIPR, RCC_CCIPR_FDCANSEL, RCC_CCIPR_FDCANSEL_1);
        RCC->APB1ENR1 |= RCC_APB1ENR1_FDCANEN;
        (void)RCC->APB1ENR1;

        FDCAN3->CCCR |= FDCAN_CCCR_INIT;
        while ((FDCAN3->CCCR & FDCAN_CCCR_INIT) == 0u) {
        }

        FDCAN3->CCCR  = FDCAN_CCCR_INIT | FDCAN_CCCR_CCE;
        FDCAN3->NBTP  = (9u << FDCAN_NBTP_NBRP_Pos) | (12u << FDCAN_NBTP_NTSEG1_Pos) | (2u << FDCAN_NBTP_NTSEG2_Pos) | (2u << FDCAN_NBTP_NSJW_Pos);
        FDCAN3->RXGFC = FDCAN_RXGFC_RRFE | FDCAN_RXGFC_RRFS;
        FDCAN3->TXBC  = 0u;
        FDCAN3->IR    = FDCAN_IR_RF0N;
        FDCAN3->ILS   = 0u;
        FDCAN3->IE    = FDCAN_IE_RF0NE;
        FDCAN3->ILE   = FDCAN_ILE_EINT0;
        NVIC_EnableIRQ(FDCAN3_IT0_IRQn);

        FDCAN3->CCCR &= ~FDCAN_CCCR_INIT;
        while ((FDCAN3->CCCR & FDCAN_CCCR_INIT) != 0U) {
        }
}

void CAN_Send_Data(const Can_Frame& frame) {
        const uint32_t queue = FDCAN3->TXFQS;
        if ((queue & FDCAN_TXFQS_TFQF) != 0u) {
                return;
        }

        const uint32_t slot = (queue & FDCAN_TXFQS_TFQPI) >> FDCAN_TXFQS_TFQPI_Pos;
        auto* const element = reinterpret_cast<volatile uint32_t*>(TX_FIFO + (slot * element_size));
        const uint32_t length = frame.Length <= 8U ? frame.Length : 8U;
        uint32_t payload[2]{};
        for (uint32_t i = 0U; i < length; ++i) {
                payload[i / 4U] |= static_cast<uint32_t>(frame.Data[i]) << ((i % 4U) * 8U);
        }

        element[0] = frame.Extended ? (Extended_ID | (frame.ID & ID_Mask)) : ((frame.ID & 0x7FFU) << 18U);
        element[1] = length << 16U;
        element[2] = payload[0];
        element[3] = payload[1];
        __DMB();
        FDCAN3->TXBAR = 1U << slot;
}

void CAN_IRQHandler(void) {
        FDCAN3->IR = FDCAN_IR_RF0N;
        while ((FDCAN3->RXF0S & FDCAN_RXF0S_F0FL) != 0U) {
                const uint32_t slot = (FDCAN3->RXF0S & FDCAN_RXF0S_F0GI) >> FDCAN_RXF0S_F0GI_Pos;
                const auto* const element = reinterpret_cast<const volatile uint32_t*>(RX_FIFO0 + (slot * element_size));
                const uint32_t header  = element[0];
                const uint32_t dlc     = (element[1] >> 16U) & 0xFU;
                const uint32_t data[2] = {element[2], element[3]};

                Can_Frame frame{};
                frame.Extended = (header & Extended_ID) != 0U;
                frame.ID       = frame.Extended ? (header & ID_Mask) : ((header >> 18U) & 0x7FFU);
                frame.Length   = static_cast<uint8_t>(dlc <= 8U ? dlc : 8U);
                for (uint32_t i = 0U; i < frame.Length; ++i) {
                        frame.Data[i] = static_cast<uint8_t>(data[i / 4U] >> ((i % 4U) * 8U));
                }

                FDCAN3->RXF0A = slot;
                const auto handler = can_callback();
                if (handler != nullptr) {
                        handler(frame);
                }
        }
}
