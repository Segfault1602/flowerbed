#include "array_math.hpp"

#include <cstdint>
#include <span>

namespace flowerbed::dsp
{
namespace ArrayMath
{

void Scale(std::span<const float> x, float scale, std::span<float> y)
{
    for (uint32_t i = 0; i < x.size(); ++i)
    {
        y[i] = x[i] * scale;
    }
}

void Scale(std::span<float> x, float scale)
{
    for (uint32_t i = 0; i < x.size(); ++i)
    {
        x[i] *= scale;
    }
}

void ScaleAccumulate(std::span<const float> x, float scale, std::span<float> y)
{
    for (uint32_t i = 0; i < x.size(); ++i)
    {
        y[i] += x[i] * scale;
    }
}

void Add(std::span<const float> x, std::span<const float> y, std::span<float> z)
{
    for (uint32_t i = 0; i < x.size(); ++i)
    {
        z[i] = x[i] + y[i];
    }
}

} // namespace ArrayMath
} // namespace flowerbed::dsp