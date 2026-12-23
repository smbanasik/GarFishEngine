#include <vulkan_core/resources/alloc_buf.hpp>

#include <vulkan_core/graphics_context/imgbuf_alloc.hpp>

vkc::AllocatedBuffer::AllocatedBuffer(const AllocatedBuffer& other)
    : buffer(other.buffer), allocation(other.allocation), info(other.info), counter(other.counter),
      allocator(other.allocator) {}
vkc::AllocatedBuffer::AllocatedBuffer(AllocatedBuffer&& other) noexcept
    : buffer(std::move(other.buffer)), allocation(std::move(other.allocation)), info(std::move(other.info)),
      counter(std::move(other.counter)), allocator(std::move(other.allocator)) {
    other.buffer = VK_NULL_HANDLE;
    other.allocation = nullptr;
}

vkc::AllocatedBuffer::~AllocatedBuffer() {
    if (allocator && counter.release())
        allocator->destroy_buffer(*this);
}