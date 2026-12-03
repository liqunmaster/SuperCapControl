#include "ring_buffer.hpp"

/**
 * @brief 环形缓冲区初始化
 * 
 * @param size 环形缓冲区大小
 */
void RingBuffer::Init(uint16_t size) {
        size_ = size;
        ringbuffer.resize(size_);
}

/**
 * @brief 环形缓冲区写数据
 * 
 * @param data 写入环形缓冲区的数据
 */
void RingBuffer::Write(uint16_t data) {
        (head_ < size_) ? head_ : head_ = 0;
        ringbuffer[head_] = data;
        head_++;
}

/**
 * @brief 环形缓冲区读数据
 * 
 * @return uint16_t 读取的环形缓冲区的数据
 */
uint16_t RingBuffer::Read() {
        (tail_ < size_) ? tail_ : tail_ = 0;
        data_ = ringbuffer[tail_];
        tail_++;
        return data_;
}

/**
 * @brief 清除环形缓冲区的数据
 * 
 */
void RingBuffer::ClearBuffer() {
        head_ = 0;
        tail_ = 0;
}