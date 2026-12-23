/**
 * @file
 * @author Spencer Banasik
 */
#ifndef T_ALLOC_BUF_HPP
#define T_ALLOC_BUF_HPP

#include <utility>

#include <vk_mem_alloc.h>
#include <vulkan/vulkan.h>

#include <common/refcount.hpp>

namespace vkc {

class ImageBufferAllocator;

/**
 * @struct AllocatedImage
 * @brief Contains all necessary data to allocate a buffer.
 * @author Spencer Banasik
 * @details A RAII wrapper of a buffer, it's allocation,
 * and additional info. AllocatedBuffers are reference counted,
 * similar to shared pointers.
 */
struct AllocatedBuffer {
    VkBuffer buffer;
    VmaAllocation allocation;
    VmaAllocationInfo info;
    com::RefCounter counter;
    const ImageBufferAllocator* allocator;

    AllocatedBuffer() : buffer(VK_NULL_HANDLE), allocation(nullptr), info(), counter(), allocator(nullptr) {}
    AllocatedBuffer(const ImageBufferAllocator& allocator)
        : buffer(VK_NULL_HANDLE), allocation(nullptr), info(), counter(), allocator(&allocator) {}
    AllocatedBuffer(const AllocatedBuffer& other);
    AllocatedBuffer(AllocatedBuffer&& other) noexcept;
    void swap(AllocatedBuffer& other) noexcept {
        std::swap(buffer, other.buffer);
        std::swap(allocation, other.allocation);
        std::swap(info, other.info);
        std::swap(counter, other.counter);
        std::swap(allocator, other.allocator);
    }
    AllocatedBuffer& operator=(AllocatedBuffer other) {
        swap(other);
        return *this;
    }
    ~AllocatedBuffer();
};
} // namespace vkc
#endif
