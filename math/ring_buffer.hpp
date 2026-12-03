#pragma once

#include <vector>
#include "algo_define.hpp"

// 环形缓冲区
class RingBuffer {
        public:
                void Init(uint16_t size);

                void Write(uint16_t data);

                uint16_t Read();

                void ClearBuffer();
        private:
                uint16_t data_ = 0;

                uint16_t head_ = 0;

                uint16_t tail_ = 0;

                uint16_t size_ = 0;

                std::vector<uint16_t> ringbuffer;
};