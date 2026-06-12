#pragma once

#include "allocator.hpp"
#include "audio_buffer.hpp"
#include "delay.hpp"

#include <array>
#include <bit>
#include <ranges>

namespace flowerbed::dsp
{

template <uint32_t channel_count, uint32_t block_size>
class DelayBank
{
  public:
    DelayBank() {};

    void Initialize(std::span<const uint32_t, channel_count> delays)
    {
        for (auto [delay_val, delay] : std::views::zip(delays, delays_))
        {
            auto max_delay = std::bit_ceil(delay_val);
            auto buffer = flowerbed::arena::allocate(max_delay);
            delay.Initialize(buffer, delay_val);
        }
    }

    void SetDelays(std::span<const uint32_t, channel_count> delays)
    {
        for (auto [delay_val, delay] : std::views::zip(delays, delays_))
        {
            delay.SetDelay(delay_val);
        }
    }

    void GetNextOutput(AudioBuffer<channel_count, block_size>& buffer)
    {
        for (auto [channel, delay] : std::views::enumerate(delays_))
        {
            delay.GetNextOutputs(buffer.GetChannel(channel));
        }
    }

    void AddNextInput(const AudioBuffer<channel_count, block_size>& buffer)
    {
        for (auto [channel, delay] : std::views::enumerate(delays_))
        {
            delay.AddNextInputs(buffer.GetChannel(channel));
        }
    }

  private:
    std::array<Delay, channel_count> delays_;
};

} // namespace flowerbed::dsp