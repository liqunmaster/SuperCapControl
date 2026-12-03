/**
 * @file algo_define.hpp
 * @author LiQun (liqunyan1014@gmail.com)
 * @brief 
 * @version 0.1
 * @date 2026-12-01
 * 
 * @copyright Copyright (c) 2026
 * 
 */
#pragma once

#include <cmath>
#include <cstdint>

#define PI  3.14159265358979323846f

/**
 * @brief 限幅函数
 * 
 * @param value 输入值
 * @param min 最小值
 * @param max 最大值
 * @return float 限幅值
 */
inline float constrain(float value, float min, float max) {
        return (value < min) ? min : ((value > max) ? max : value);
}