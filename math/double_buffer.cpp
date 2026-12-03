#include "double_buffer.hpp"
#include <cstdint>

void DoubleBuffer::Init(uint16_t size) {
        size_ = size;
        buffer0.resize(size_);
        buffer1.resize(size_);
}

void DoubleBuffer::Write(uint16_t data) {
        if(!write_) {

        }
}
