#ifndef XPILOT_CORE_SHARED_CONSTANTS_HPP
#define XPILOT_CORE_SHARED_CONSTANTS_HPP

#include <cstdint>

namespace XPilot
{
    constexpr static uint16_t TICK_RATE = 20;
    constexpr static uint32_t CHUNK_SIZE = 32;
    constexpr static uint32_t WORLD_SIZE_IN_CHUNKS = 128;
    constexpr static uint32_t CHUNK_COUNT = WORLD_SIZE_IN_CHUNKS * WORLD_SIZE_IN_CHUNKS;
    constexpr static uint32_t WORLD_SIZE = CHUNK_SIZE * WORLD_SIZE_IN_CHUNKS;
    constexpr static uint32_t OBSTACLE_COUNT = 5000000;
    constexpr static uint32_t OBSTACLE_SIZE = 1;
}

#endif //XPILOT_CORE_SHARED_CONSTANTS_HPP
