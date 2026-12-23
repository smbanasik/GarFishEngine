#include <vulkan_core/resources/alloc_img.hpp>

#include <vulkan_core/graphics_context/imgbuf_alloc.hpp>

vkc::AllocatedImage::AllocatedImage(const AllocatedImage& other)
    : image(other.image), image_view(other.image_view), allocation(other.allocation), image_size(other.image_size),
      image_format(other.image_format), counter(other.counter), allocator(other.allocator) {}
vkc::AllocatedImage::AllocatedImage(AllocatedImage&& other) noexcept
    : image(std::move(other.image)), image_view(std::move(other.image_view)), allocation(std::move(other.allocation)),
      image_size(std::move(other.image_size)), image_format(std::move(other.image_format)),
      counter(std::move(other.counter)), allocator(std::move(other.allocator)) {
    other.image = VK_NULL_HANDLE;
    other.image_view = VK_NULL_HANDLE;
    other.allocation = nullptr;
}

vkc::AllocatedImage::~AllocatedImage() {
    if (allocator && counter.release())
        allocator->destroy_image(*this);
}