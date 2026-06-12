#include <daisy_patch.h>

#include "allocator.hpp"
#include "array_math.hpp"
#include "delay.hpp"
#include "fdn.hpp"

#include "per/rng.h"
#include "system.h"
#include "trice.h"

using namespace daisy;
using namespace flowerbed;
// ################ Constants ###############
constexpr uint32_t kBlockSize = 32;
constexpr uint32_t kNumChannels = 4;
// ##########################################

// ################ Globals ################
daisy::DaisyPatch gPatch;
CpuLoadMeter gCpuLoadMeter;
dsp::Delay gDelay;
dsp::FDN<8, kBlockSize> gFDN;
// #########################################

/** Function that gets called at a regular interval by the hardware to
 *  process, and/or generate audio signals
 */
void AudioCallback(AudioHandle::InputBuffer in, AudioHandle::OutputBuffer out, size_t size)
{
    gCpuLoadMeter.OnBlockStart();
    float ctrlVal[4];
    for (int i = 0; i < 4; i++)
    {
        // Get the four control values
        ctrlVal[i] = gPatch.controls[i].Process();
    }

    std::span<const float, kBlockSize> input_span(in[0], size);
    std::span<float, kBlockSize> output_span(out[0], size);
    gFDN.Process(input_span, output_span);

    // for (auto i = 0u; i < kNumChannels; ++i)
    // {
    //     for (auto j = 0u; j < size; ++j)
    //     {
    //         out[i][j] = in[i][j];
    //     }
    // }

    gCpuLoadMeter.OnBlockEnd();

    uint32_t now = daisy::System::GetNow();
    static uint32_t lastUpdate = 0;
    if (now - lastUpdate >= 1000)
    {
        lastUpdate = now;
        trice(iD(4383), "msg:Cpu usage: %.2f%%\n", aFloat(gCpuLoadMeter.GetAvgCpuLoad()));
    }
}

void HandleUI()
{
}

int main(void)
{
    gPatch.Init();
    gPatch.SetAudioSampleRate(SaiHandle::Config::SampleRate::SAI_48KHZ);

    TriceInit();

    TRice(iD(7988), "msg:Flowerbed initialized\n");

    gFDN.Initialize();

    TRice(iD(4818), "msg:Memory in use: %zu bytes\n", flowerbed::arena::get_memory_used());

    gPatch.StartAdc();
    gPatch.SetAudioBlockSize(kBlockSize);
    gCpuLoadMeter.Init(gPatch.AudioSampleRate(), gPatch.AudioBlockSize());
    gPatch.StartAudio(AudioCallback);

    while (true)
    {
        // gPatch.DisplayControls(true);

        daisy::Rectangle rect(10, 10, 100, 100);
        gPatch.display.SetCursor(rect.GetX(), rect.GetY());
        gPatch.display.WriteString("Hello", Font_6x8, true);

        gPatch.display.Update();

        gPatch.DelayMs(10);
    };
}
