/**
 * @file dvc_uart.cpp
 * @author LiQun (liqunyan1014@gmail.com)
 * @brief 
 * @version 0.1
 * @date 2026-12-01
 * 
 * @copyright Copyright (c) 2026
 * 
 */
#include "dvc_uart.hpp"
#include <errno.h>

struct uart_tx_buffer {
        static constexpr uint16_t capacity = 130u;
        uint8_t data[capacity];
        uint16_t head;
        uint16_t tail;
        uint16_t sending;
};

static uart_tx_buffer& printf_tx_buffer() {
        static uart_tx_buffer buffer{};
        return buffer;
}

static void send_printf_chunk(uart_tx_buffer& buffer) {
        if (buffer.head != buffer.tail) {
                const uint16_t end = buffer.head > buffer.tail ? buffer.head : uart_tx_buffer::capacity;
                buffer.sending = end - buffer.tail;
                UART_Send_DMA(&buffer.data[buffer.tail], buffer.sending);
        }
}

UART_Handler& UART_Callback() {
        static UART_Handler callback = nullptr;
        return callback;
}

void Notify(UART_Event event) {
        const auto handler = UART_Callback();
        if (handler != nullptr) {
                handler(event);
        }
}

void UART_Config(UART_Handler on_event) {
        UART_Callback() = on_event;

        RCC->AHB1ENR  |= RCC_AHB1ENR_DMA1EN | RCC_AHB1ENR_DMAMUX1EN;
        RCC->CCIPR   &= ~RCC_CCIPR_USART3SEL;
        RCC->APB1ENR1 |= RCC_APB1ENR1_USART3EN;
        (void)RCC->APB1ENR1;

        DMAMUX1_Channel1->CCR = 29u; // USART3 TX
        DMAMUX1_Channel2->CCR = 28u; // USART3 RX
        DMA1_Channel2->CPAR = reinterpret_cast<uintptr_t>(&USART3->TDR);
        DMA1_Channel3->CPAR = reinterpret_cast<uintptr_t>(&USART3->RDR);
        DMA1_Channel2->CCR  = DMA_CCR_MINC | DMA_CCR_DIR | DMA_CCR_TCIE;
        DMA1_Channel3->CCR  = DMA_CCR_MINC | DMA_CCR_TCIE;
        DMA1->IFCR = DMA_IFCR_CGIF2 | DMA_IFCR_CGIF3;

        USART3->CR1   = 0u;
        USART3->CR2   = 0u;
        USART3->PRESC = 0u;
        USART3->BRR   = (170000000u + (115200u / 2u)) / 115200u;
        USART3->CR3   = USART_CR3_DMAT;
        USART3->CR1   = USART_CR1_UE | USART_CR1_TE | USART_CR1_RE;

        NVIC_EnableIRQ(DMA1_Channel2_IRQn);
        NVIC_EnableIRQ(DMA1_Channel3_IRQn);
        NVIC_EnableIRQ(USART3_IRQn);
}

void UART_Receive_DMA(uint8_t* data, uint16_t length) {
        USART3->RQR = USART_RQR_RXFRQ;
        DMA1_Channel3->CMAR  = reinterpret_cast<uintptr_t>(data);
        DMA1_Channel3->CNDTR = length;
        DMA1_Channel3->CCR |= DMA_CCR_EN;
        USART3->CR3 |= USART_CR3_DMAR;
}

void UART_Send_DMA(const uint8_t* data, uint16_t length) {
        USART3->ICR = USART_ICR_TCCF;
        DMA1_Channel2->CMAR  = reinterpret_cast<uintptr_t>(data);
        DMA1_Channel2->CNDTR = length;
        DMA1_Channel2->CCR |= DMA_CCR_EN;
}

extern "C" void DMA1_Channel2_IRQHandler(void) {
        const uint32_t flags = DMA1->ISR & DMA_ISR_TCIF2;
        if (flags == 0u) {
                return;
        }

        DMA1_Channel2->CCR &= ~DMA_CCR_EN;
        DMA1->IFCR = DMA_IFCR_CGIF2;

        USART3->CR1 |= USART_CR1_TCIE;
}

extern "C" void DMA1_Channel3_IRQHandler(void) {
        const uint32_t flags = DMA1->ISR & DMA_ISR_TCIF3;
        if (flags == 0u) {
                return;
        }

        USART3->CR3 &= ~USART_CR3_DMAR;
        DMA1_Channel3->CCR &= ~DMA_CCR_EN;
        DMA1->IFCR = DMA_IFCR_CGIF3;

        Notify(UART_Event::Receive_Complete);
}


extern "C" void USART3_IRQHandler(void) {
        const uint32_t status = USART3->ISR;
        if (((status & USART_ISR_TC) != 0u) && ((USART3->CR1 & USART_CR1_TCIE) != 0u)) {
                USART3->CR1 &= ~USART_CR1_TCIE;
                USART3->ICR  =  USART_ICR_TCCF;

                auto& buffer = printf_tx_buffer();
                if (buffer.sending != 0u) {
                        buffer.tail = (buffer.tail + buffer.sending) % uart_tx_buffer::capacity;
                        buffer.sending = 0u;
                        send_printf_chunk(buffer);
                        return;
                }

                Notify(UART_Event::Transmit_Complete);
        }
}

extern "C" int _write(int file, const void* data, int length) {
        if ((file != 1) && (file != 2)) {
                errno = EBADF;
                return -1;
        }

        auto& buffer = printf_tx_buffer();
        const auto* bytes = static_cast<const uint8_t*>(data);
        const uint32_t primask = __get_PRIMASK();
        __disable_irq();

        const int available = (buffer.tail + uart_tx_buffer::capacity - buffer.head - 1U) % uart_tx_buffer::capacity;
        const int accepted  = length < available ? length : available;
        for (int i = 0; i < accepted; ++i) {
                buffer.data[buffer.head] = bytes[i];
                buffer.head = (buffer.head + 1u) % uart_tx_buffer::capacity;
        }

        if (buffer.sending == 0u) {
                send_printf_chunk(buffer);
        }
        __set_PRIMASK(primask);

        if ((accepted == 0) && (length > 0)) {
                errno = EAGAIN;
                return -1;
        }
        return accepted;
}
