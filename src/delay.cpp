#include "delay.hpp"

#include <algorithm>
#include <bit>
#include <cassert>
#include <span>

namespace flowerbed::dsp
{
Delay::Delay()
    : write_index_(0)
    , read_index_(0)
    , delay_(0)
    , last_out_(0.0f)
{
}

void Delay::Initialize(std::span<float> buffer, uint32_t delay)
{
    if (!std::has_single_bit(buffer.size()))
    {
        // Only buffers with a size that is a power of 2 are supported.
        assert(false);
    }

    if (delay >= buffer.size())
    {
        assert(false);
    }

    buffer_ = buffer;
    Clear();

    big_mask_ = (buffer_.size() * 2) - 1;
    small_mask_ = buffer_.size() - 1;

    write_index_ = 0;
    last_out_ = 0.0;
    this->SetDelay(delay);
}

void Delay::Clear()
{
    std::ranges::fill(buffer_, 0.0f);
}

uint32_t Delay::GetMaximumDelay() const
{
    return buffer_.size() - 1;
}

void Delay::SetDelay(uint32_t delay)
{
    if (delay == delay_)
    {
        return;
    }

    if (delay > buffer_.size() - 1)
    {
        assert(false);
        return;
    }

    read_index_ = buffer_.size() + write_index_ - delay;
    read_index_ = read_index_ & small_mask_;
    delay_ = delay;
}

float Delay::NextOut() const
{
    return buffer_[read_index_ & small_mask_];
}

float Delay::Tick(float input)
{
    buffer_[write_index_ & small_mask_] = input;
    last_out_ = buffer_[read_index_ & small_mask_];

    write_index_ = (write_index_ + 1) & big_mask_;
    read_index_ = (read_index_ + 1) & big_mask_;
    return last_out_;
}

uint32_t Delay::GetWriteAvailable() const
{
    return buffer_.size() - GetReadAvailable();
}

uint32_t Delay::GetReadAvailable() const
{
    return (read_index_ - write_index_) & big_mask_;
}

uint32_t Delay::GetWriteBuffer(uint32_t size, std::span<float>& buffer1, std::span<float>& buffer2)
{
    auto write_available = GetWriteAvailable();
    write_available = std::min(write_available, size);

    auto write_index = write_index_ & small_mask_;
    if ((write_index + write_available) > buffer_.size())
    {
        auto first_part = buffer_.size() - write_index;
        buffer1 = buffer_.subspan(write_index, first_part);
        buffer2 = buffer_.subspan(0, write_available - first_part);
    }
    else
    {
        buffer1 = buffer_.subspan(write_index, write_available);
        buffer2 = std::span<float>();
    }
    return write_available;
}

uint32_t Delay::GetReadBuffer(uint32_t size, std::span<const float>& buffer1, std::span<const float>& buffer2)
{
    auto read_available = GetReadAvailable();
    read_available = std::min(read_available, size);

    auto read_index = read_index_ & small_mask_;
    if ((read_index + read_available) > buffer_.size())
    {
        auto first_part = buffer_.size() - read_index;
        buffer1 = buffer_.subspan(read_index, first_part);
        buffer2 = buffer_.subspan(0, read_available - first_part);
    }
    else
    {
        buffer1 = buffer_.subspan(read_index, read_available);
        buffer2 = std::span<const float>();
    }
    return read_available;
}

void Delay::Process(std::span<const float> input, std::span<float> output)
{
    if (AddNextInputs(input))
    {
        GetNextOutputs(output);
    }
    else
    {
        // We could not add all input samples at once, so just process samples one by one.
        for (auto i = 0u; i < input.size(); ++i)
        {
            output[i] = Tick(input[i]);
        }
    }
}

bool Delay::AddNextInputs(std::span<const float> input)
{
    if (GetWriteAvailable() < input.size())
    {
        return false;
    }

    std::span<float> buffer1, buffer2;
    GetWriteBuffer(input.size(), buffer1, buffer2);
    if (!buffer2.empty())
    {
        std::ranges::copy(input.subspan(0, buffer1.size()), buffer1.begin());
        std::ranges::copy(input.subspan(buffer1.size()), buffer2.begin());
    }
    else
    {
        std::ranges::copy(input, buffer1.begin());
    }

    write_index_ = (write_index_ + input.size()) & big_mask_;

    return true;
}

bool Delay::GetNextOutputs(std::span<float> output)
{
    if (GetReadAvailable() < output.size())
    {
        return false;
    }

    std::span<const float> buffer1, buffer2;
    GetReadBuffer(output.size(), buffer1, buffer2);
    if (!buffer2.empty())
    {
        std::ranges::copy(buffer1, output.begin());
        std::ranges::copy(buffer2, output.begin() + buffer1.size());
    }
    else
    {
        std::ranges::copy(buffer1, output.begin());
    }
    read_index_ = (read_index_ + output.size()) & big_mask_;
    return true;
}

} // namespace flowerbed::dsp