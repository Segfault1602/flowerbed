#pragma once

#include <array>
#include <cstdint>

namespace flowerbed::dsp
{
constexpr std::array<uint32_t, 8> kFDN8_Delays = {809, 877, 937, 1049, 1151, 1249, 1373, 1499};
constexpr std::array<float, 8> kFDN8_InputGains = {0.15407049655914307, -0.8051307797431946,  0.3356602191925049,
                                                   0.11306368559598923, 0.09114008396863937,  0.3924565017223358,
                                                   0.1976577639579773,  -0.034326713532209396};
constexpr std::array<float, 8> kFDN8_OutputGains = {-0.03225826472043991, -0.086260125041008,   0.1316894292831421,
                                                    0.14148037135601044,  0.026902975514531136, -0.9541043043136597,
                                                    0.05314309149980545,  0.20074066519737244};
} // namespace flowerbed::dsp