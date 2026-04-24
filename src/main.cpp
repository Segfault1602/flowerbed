#include <daisy_patch.h>

using namespace daisy;

// ################ Globals ################
daisy::DaisyPatch gPatch;
// #########################################

// ################ Constants ###############
constexpr size_t kBlockSize = 48;
constexpr size_t kNumChannels = 4;
// ##########################################

/** Function that gets called at a regular interval by the hardware to
 *  process, and/or generate audio signals
 */
void AudioCallback(AudioHandle::InputBuffer in, AudioHandle::OutputBuffer out, size_t size)
{
    float ctrlVal[4];
    for (int i = 0; i < 4; i++)
    {
        // Get the four control values
        ctrlVal[i] = gPatch.controls[i].Process();
    }

    for (size_t n = 0; n < kNumChannels; n++)
    {
        for (size_t i = 0; i < size; i++)
        {
            out[n][i] = in[n][i];
        }
    }
}

void HandleUI()
{
}

int main(void)
{
    gPatch.Init();

    gPatch.StartAdc();
    gPatch.SetAudioBlockSize(kBlockSize);

    gPatch.StartAudio(AudioCallback);

    while (true)
    {
        gPatch.DisplayControls(false);

        gPatch.DelayMs(10);
    };
}
