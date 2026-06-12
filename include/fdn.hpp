#pragma once

#include "array_math.hpp"
#include "delaybank.hpp"
#include "fdn_config.hpp"
#include "matrix_math.hpp"
#include "parallel_gains.hpp"

#include <algorithm>
#include <array>
#include <cstdint>

#include <trice.h>

namespace
{

constexpr float kDefaultSampleRate = 48000.f;

template <typename T>
T Db2Mag(T x)
{
    return std::pow(static_cast<T>(10), x / static_cast<T>(20));
}

float RT602Slope(float t60, float sr)
{
    return -60.f / (t60 * sr);
}

template <uint32_t N>
std::array<float, N> GetProportionalGains(std::span<const uint32_t, N> delays)
{
    std::array<float, N> gains;
    for (uint32_t i = 0; i < N; ++i)
    {
        gains[i] = Db2Mag(RT602Slope(2.f, kDefaultSampleRate));
        gains[i] = std::pow(gains[i], delays[i]);
    }
    return gains;
}
} // namespace

namespace flowerbed::dsp
{
template <uint32_t N, uint32_t block_size>
class FDN
{
  public:
    FDN()
    {
    }

    void Initialize()
    {
        if constexpr (N == 8)
        {
            input_gains_.SetGains(kFDN8_InputGains);
            output_gains_.SetGains(kFDN8_OutputGains);
            delay_bank_.Initialize(kFDN8_Delays);

            auto gains = GetProportionalGains<8>(kFDN8_Delays);
            filter_bank_.SetGains(gains);
        }
        else
        {
            std::array<float, N> gains;
            std::ranges::fill(gains, 0.5f);

            input_gains_.SetGains(gains);
            output_gains_.SetGains(gains);

            std::ranges::fill(gains, 0.9f);
            filter_bank_.SetGains(gains);

            std::array<uint32_t, N> delays{1123, 1291, 1627, 1741, 1777, 2099, 2341, 2593};
            delay_bank_.Initialize(delays);
        }
    };

    void Process(std::span<const float, block_size> input, std::span<float, block_size> output)
    {
        AudioBuffer<N, block_size> temp;

        temp.Clear();

        delay_bank_.GetNextOutput(temp);

        filter_bank_.Process(temp);

        std::ranges::fill(output, 0.0f);
        output_gains_.ProcessMerge(temp, output);

        FastWalshTransform(temp);

        input_gains_.ProcessSplit(input, temp);

        delay_bank_.AddNextInput(temp);
    }

  private:
    DelayBank<N, block_size> delay_bank_;
    ParallelGains<N, block_size> filter_bank_;
    ParallelGains<N, block_size> input_gains_;
    ParallelGains<N, block_size> output_gains_;
};
} // namespace flowerbed::dsp