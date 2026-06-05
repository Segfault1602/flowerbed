#include <daisy_patch.h>

#include "trice.h"

#include "allocator.hpp"
#include "delay.hpp"

using namespace daisy;
using namespace flowerbed;
// ################ Globals ################
daisy::DaisyPatch gPatch;
CpuLoadMeter gCpuLoadMeter;
dsp::Delay gDelay;

// #########################################

// ################ Constants ###############
constexpr size_t kBlockSize = 4;
constexpr size_t kNumChannels = 4;
// ##########################################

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

    // std::span<const float> input_span(in[0], size);
    // std::span<float> output_span(out[0], size);
    // gDelay.Process(input_span, output_span);

    for (auto i = 0u; i < kNumChannels; ++i)
    {
        for (auto j = 0u; j < size; ++j)
        {
            out[i][j] = in[i][j];
        }
    }

    gCpuLoadMeter.OnBlockEnd();

    uint32_t now = daisy::System::GetNow();
    static uint32_t lastUpdate = 0;
    if (now - lastUpdate >= 1000)
    {
        lastUpdate = now;
        TRice(iD(1288), "msg:Cpu usage: %.2f%%\n", aFloat(gCpuLoadMeter.GetAvgCpuLoad()));
    }
}

void HandleUI()
{
}

int main(void)
{
    gPatch.Init();

    TriceInit();

    TRice(iD(7988), "msg:Flowerbed initialized\n");

    auto my_buffer = flowerbed::allocate(32768);

    gDelay.Initialize(my_buffer, 0);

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
