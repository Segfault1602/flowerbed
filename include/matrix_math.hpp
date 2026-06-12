#pragma once

#include "audio_buffer.hpp"

#include <bit>
#include <cmath>
#include <cstdint>

namespace flowerbed::dsp
{

template <uint32_t N>
concept IsPowerOfTwo = std::has_single_bit(N);

template <uint32_t N>
requires IsPowerOfTwo<N>
void FastWalshTransform(std::span<float, N> x)
{
    for (auto h = 1u; h < N; h *= 2)
    {
        for (auto i = 0u; i < N; i += 2 * h)
        {
            for (auto j = 0u; j < h; ++j)
            {
                const float a = x[i + j];
                const float b = x[i + j + h];
                x[i + j] = a + b;
                x[i + j + h] = a - b;
            }
        }
    }

    constexpr float normalization_factor = 1.f / std::sqrt(static_cast<float>(N));
    for (float& i : x)
    {
        i *= normalization_factor;
    }
}

template <uint32_t N, uint32_t block_size>
requires IsPowerOfTwo<N>
void FastWalshTransform(AudioBuffer<N, block_size>& buffer)
{
    std::array<float, N> temp_array;
    for (uint32_t i = 0; i < block_size; ++i)
    {
        for (uint32_t j = 0; j < N; ++j)
        {
            temp_array[j] = buffer[j, i];
        }

        FastWalshTransform<N>(temp_array);

        for (uint32_t j = 0; j < N; ++j)
        {
            buffer[j, i] = temp_array[j];
        }
    }
}
} // namespace flowerbed::dsp