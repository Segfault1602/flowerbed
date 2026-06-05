#include <daisy.h>

extern "C" uint32_t Flowerbed_TriceMs(void)
{
    return daisy::System::GetNow();
}

extern "C" uint16_t Flowerbed_TriceUs16(void)
{
    return static_cast<uint16_t>(daisy::System::GetUs() & 0xFFFFu);
}
