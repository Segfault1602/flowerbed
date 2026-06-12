#pragma once

#include <cstddef>
// #include <daisy_seed.h>

#include <span>

namespace flowerbed
{
namespace alloc_internal
{
// The daisy seed SDRAM is 64 MB
constexpr size_t g_sdram_size = 60 * 1024 * 1024;
static std::byte DSY_SDRAM_BSS g_buffer[g_sdram_size];

static size_t g_ptr = 0;
static size_t g_alloc_counter = 0;
static size_t g_memory_used = 0;
} // namespace alloc_internal

constexpr size_t g_sdram_size()
{
    return alloc_internal::g_sdram_size;
}

namespace arena
{
constexpr size_t get_free_space()
{
    return alloc_internal::g_sdram_size - alloc_internal::g_ptr;
}

constexpr size_t get_memory_used()
{
    return alloc_internal::g_memory_used;
}

constexpr std::span<float> allocate(size_t n)
{
    const size_t byte_size = n * sizeof(float);
    if (byte_size > get_free_space())
    {
        return {};
    }

    ++alloc_internal::g_alloc_counter;
    alloc_internal::g_memory_used += byte_size;

    auto result = std::span<float>(reinterpret_cast<float*>(alloc_internal::g_buffer + alloc_internal::g_ptr), n);
    alloc_internal::g_ptr += byte_size;

    // Ensure g_ptr is always aligned to a 4-byte boundary
    alloc_internal::g_ptr = (alloc_internal::g_ptr + 3) & ~3;

    return result;
}

constexpr void free_all()
{
    alloc_internal::g_ptr = 0;
    alloc_internal::g_alloc_counter = 0;
    alloc_internal::g_memory_used = 0;
}
} // namespace arena
} // namespace flowerbed