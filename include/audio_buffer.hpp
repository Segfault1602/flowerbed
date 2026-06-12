#pragma once

#include <algorithm>
#include <array>
#include <cstdint>
#include <span>

namespace flowerbed::dsp
{

template <uint32_t channel_count, uint32_t sample_count>
class AudioBuffer
{
  public:
    AudioBuffer()
    {
        // Clear();
    }

    AudioBuffer(const AudioBuffer& other) = delete;
    AudioBuffer& operator=(const AudioBuffer& other) = delete;

    void Clear()
    {
        std::ranges::fill(buffer_, 0.0f);
    }

    constexpr std::span<float, sample_count> GetChannel(std::uint32_t channel)
    {
        return std::span<float, sample_count>(&buffer_[channel * sample_count], sample_count);
    }

    constexpr std::span<const float, sample_count> GetChannel(std::uint32_t channel) const
    {
        return std::span<const float, sample_count>(&buffer_[channel * sample_count], sample_count);
    }

    constexpr float& operator[](std::uint32_t channel, std::uint32_t sample)
    {
        return buffer_[channel * sample_count + sample];
    }

    constexpr const float& operator[](std::uint32_t channel, std::uint32_t sample) const
    {
        return buffer_[channel * sample_count + sample];
    }

  private:
    std::array<float, sample_count * channel_count> buffer_;
};

} // namespace flowerbed::dsp