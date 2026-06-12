#include <iostream>

#define DSY_SDRAM_BSS

// #include "fdn.hpp"
#include "matrix_math.hpp"

constexpr uint32_t kBlockSize = 32;

int main()
{
    std::cout << "FDN Test" << std::endl;

    // std::array<float, 8> x{1.f, 0.f, 1.f, 0.f, 1.f, 0.f, 1.f, 0.f};
    flowerbed::dsp::AudioBuffer<4, 2> x;
    x[0, 0] = 1.f;
    x[0, 1] = 0.f;
    x[1, 0] = 0.f;
    x[1, 1] = 0.f;
    x[2, 0] = 0.f;
    x[2, 1] = 0.f;
    x[3, 0] = 0.f;
    x[3, 1] = 1.f;

    flowerbed::dsp::FastWalshTransform(x);

    std::cout << "After Fast Walsh Transform: \n";
    for (size_t i = 0; i < 4; ++i)
    {
        std::cout << x[i, 0] << " " << x[i, 1] << "\n";
    }
    std::cout << std::endl;

    // flowerbed::dsp::FDN<8, kBlockSize> fdn;

    // fdn.Initialize();

    // std::array<float, kBlockSize> input;
    // std::array<float, kBlockSize> output;

    // fdn.Process(input, output);

    // for (size_t i = 0; i < kBlockSize; ++i)
    // {
    //     std::cout << "Input: " << input[i] << ", Output: " << output[i] << std::endl;
    // }

    std::cout << "Exit..." << std::endl;
    return 0;
}