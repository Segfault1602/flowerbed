#pragma once

#include <cstddef>
#include <daisy_seed.h>

#include <span>

namespace flowerbed
{
namespace alloc_internal
{
// The daisy seed SDRAM is 64 MB
constexpr size_t g_sdram_size = 64 * 1024 * 1024;
static std::byte DSY_SDRAM_BSS g_buffer[g_sdram_size];

static size_t g_ptr = 0;
static size_t g_alloc_counter = 0;
static size_t g_memory_used = 0;

constexpr uint32_t kMagicNumber = 0xAB12CD34;

struct MemoryHeader
{
    uint32_t magic;
    size_t size;
};

static_assert(sizeof(MemoryHeader) == 8, "MemoryHeader must be 8 bytes");

} // namespace alloc_internal

constexpr size_t g_sdram_size()
{
    return alloc_internal::g_sdram_size;
}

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

    const auto header =
        reinterpret_cast<alloc_internal::MemoryHeader*>(alloc_internal::g_buffer + alloc_internal::g_ptr);
    header->magic = alloc_internal::kMagicNumber;
    header->size = byte_size;
    alloc_internal::g_ptr += sizeof(alloc_internal::MemoryHeader);

    auto result = std::span<float>(reinterpret_cast<float*>(alloc_internal::g_buffer + alloc_internal::g_ptr), n);
    alloc_internal::g_ptr += byte_size;

    // Ensure g_ptr is always aligned to a 4-byte boundary
    alloc_internal::g_ptr = (alloc_internal::g_ptr + 3) & ~3;

    return result;
}

constexpr void deallocate(std::span<float> span)
{
    std::ptrdiff_t mem_ptr = reinterpret_cast<std::ptrdiff_t>(span.data()) - sizeof(alloc_internal::MemoryHeader);
    const auto header = reinterpret_cast<alloc_internal::MemoryHeader*>(mem_ptr);
    if (header->magic != alloc_internal::kMagicNumber)
    {
        assert(false && "Invalid memory header");
        return;
    }

    // Don't need to actually free the memory, just keep track of the counter to make sure we don't have any memory
    // leaks.
    --alloc_internal::g_alloc_counter;
    alloc_internal::g_memory_used -= header->size;
}

} // namespace flowerbed