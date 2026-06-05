#pragma once

#include <cstdint>
#include <span>

namespace flowerbed::dsp
{
class Delay
{
  public:
    /**
     * @brief Constructs a delay line.
     */
    Delay();

    /**
     * @brief Initializes the delay line with a specified delay and maximum delay.
     * @param delay The initial delay in samples.
     * @param max_delay The maximum delay in samples, ie. the size of the internal buffer.
     */
    void Initialize(std::span<float> buffer, uint32_t delay = 0);

    /** @brief Clears the delay line, resetting the internal buffer. The delay value remains unchanged. */
    void Clear();

    /**
     * @brief Gets the maximum delay-line length.
     * @return The maximum delay in samples.
     */
    uint32_t GetMaximumDelay() const;

    /**
     * @brief Sets the delay for the delay line.
     * @param delay The delay in samples.
     */
    void SetDelay(uint32_t delay);

    /** @brief Returns the current delay in samples. */
    uint32_t GetDelay() const
    {
        return delay_;
    };

    /**
     * @brief Returns the last output sample from the delay line.
     * @return The last output sample.
     */
    float LastOut() const
    {
        return last_out_;
    }

    /**
     * @brief Returns the next output sample.
     * @return The next output sample.
     */
    float NextOut() const;

    /**
     * @brief Processes the next input sample.
     * @param input The input sample to process.
     * @return The processed output sample.
     */
    float Tick(float input);

    /**
     * @brief Taps the output of the delay line at a specific point.
     * @param tap The tap point in samples.
     * @return The output sample at the tap point.
     */
    float TapOut(uint32_t tap) const;

    /**
     * @brief Processes a block of input samples.
     * @param input The input audio buffer.
     * @param output The output audio buffer.
     * @note The input and output buffers must have the same sample count and a channel count of 1 (mono).
     * @note The input samples are added to the delay line, and the output samples are read from the delay line.
     */
    void Process(std::span<const float> input, std::span<float> output);

    /**
     * @brief Adds the next input samples to the delay line.
     * @param input The input samples to add.
     * @return True if the samples were added successfully, false otherwise.
     * @note A return value of false indicates that there was not enough space in the internal buffer to write the
     * input samples. In this case, the internal state remains unchanged. When processing audio in blocks, the delay
     * line maximum delay should be set to a value that is larger than the block size.
     */
    bool AddNextInputs(std::span<const float> input);

    /**
     * @brief Gets the next output samples from the delay line.
     * @param output The output samples to fill.
     */
    bool GetNextOutputs(std::span<float> output);

  private:
    uint32_t GetWriteAvailable() const;
    uint32_t GetReadAvailable() const;

    uint32_t GetWriteBuffer(uint32_t size, std::span<float>& buffer1, std::span<float>& buffer2);
    uint32_t GetReadBuffer(uint32_t size, std::span<const float>& buffer1, std::span<const float>& buffer2);

    uint32_t write_index_;
    uint32_t read_index_;
    uint32_t delay_;
    std::span<float> buffer_;
    float last_out_;

    uint32_t big_mask_;
    uint32_t small_mask_;
};
} // namespace flowerbed::dsp