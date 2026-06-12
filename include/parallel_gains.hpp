#pragma once

#include <array_math.hpp>
#include <audio_buffer.hpp>

#include <array>
#include <cstdint>
#include <span>

namespace flowerbed::dsp
{
template <uint32_t N, uint32_t block_size>
class ParallelGains
{
  public:
    ParallelGains()
    {
        std::ranges::fill(gains_, 1.0f);
    }

    void SetGains(std::span<const float, N> gains)
    {
        std::ranges::copy(gains, gains_.begin());
    }

    void ProcessSplit(std::span<const float, block_size> input, AudioBuffer<N, block_size>& output)
    {
        for (uint32_t i = 0; i < N; ++i)
        {
            ArrayMath::ScaleAccumulate(input, gains_[i], output.GetChannel(i));
        }
    }

    void ProcessMerge(const AudioBuffer<N, block_size>& input, std::span<float, block_size> output)
    {
        for (uint32_t i = 0; i < N; ++i)
        {
            ArrayMath::ScaleAccumulate(input.GetChannel(i), gains_[i], output);
        }
    }

    void Process(AudioBuffer<N, block_size>& inout)
    {
        for (uint32_t i = 0; i < N; ++i)
        {
            ArrayMath::Scale(inout.GetChannel(i), gains_[i]);
        }
    }

  private:
    std::array<float, N> gains_;
};
} // namespace flowerbed::dsp