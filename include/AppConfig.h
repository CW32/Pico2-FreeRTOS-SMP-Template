/**
* @file AppConfig.h
* @brief Common variables and settings for the project
* @author Charles Waldron (waldroc1@my.erau.edu)
* @date 12/20/2026
* @version 1.0.0
*/


#pragma once

#include <cstdint>

/**
 * @brief Common settings for the project
 */
namespace AppConfig
{
    // Core affinity
    constexpr uint32_t CORE_0 = 0b01;
    constexpr uint32_t CORE_1 = 0b10;
    constexpr uint32_t ANY_CORE = 0b11;

    // Task configuration
    constexpr uint32_t STACK_SIZE = 1024;
    constexpr uint32_t DEFAULT_PRIORITY = 2;
}