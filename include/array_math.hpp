#pragma once

#include <span>

namespace flowerbed::dsp
{
namespace ArrayMath
{
void Scale(std::span<const float> x, float scale, std::span<float> y);

void Scale(std::span<float> x, float scale);

void ScaleAccumulate(std::span<const float> x, float scale, std::span<float> y);

void Add(std::span<const float> x, std::span<const float> y, std::span<float> z);

} // namespace ArrayMath
} // namespace flowerbed::dsp