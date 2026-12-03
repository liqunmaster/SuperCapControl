#pragma once

#include <vector>
#include "algo_define.hpp"

// 双缓冲区
class DoubleBuffer {
        public:
                void Init(uint16_t size);

                void Write(uint16_t data);

                uint16_t Read();

                void ClearBuffer1();

                void ClearBuffer2();
        private:
                uint16_t data_;

                uint16_t size_;

                uint8_t write_ = 0;

                uint8_t read_  = 0;

                std::vector<uint16_t> buffer0;

                std::vector<uint16_t> buffer1;
};
