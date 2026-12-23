/**
 * @file
 * @author Spencer Banasik
 */
#ifndef T_ALLOC_IMG_HPP
#define T_ALLOC_IMG_HPP

#include <utility>

#include <vk_mem_alloc.h>
#include <vulkan/vulkan.h>

#include <common/refcount.hpp>

namespace vkc {

class ImageBufferAllocator;

/**
 * @struct AllocatedImage
 * @brief Contains all necessary data to allocate an image.
 * @author Spencer Banasik
 * @details A RAII wrapper of an image, it's view, it's allocation,
 * and data with the image. AllocatedImages are reference counted,
 * similar to shared pointers.
 */
struct AllocatedImage {
    VkImage image;
    VkImageView image_view;
    VmaAllocation allocation;
    VkExtent3D image_size;
    VkFormat image_format;
    com::RefCounter counter;
    const ImageBufferAllocator* allocator;

    AllocatedImage()
        : image(VK_NULL_HANDLE), image_view(VK_NULL_HANDLE), allocation(nullptr), image_size(), image_format(),
          counter(), allocator(nullptr) {}
    AllocatedImage(const ImageBufferAllocator& allocator)
        : image(VK_NULL_HANDLE), image_view(VK_NULL_HANDLE), allocation(nullptr), image_size(), image_format(),
          counter(), allocator(&allocator) {}
    AllocatedImage(const AllocatedImage& other);
    AllocatedImage(AllocatedImage&& other) noexcept;
    void swap(AllocatedImage& other) noexcept {
        std::swap(image, other.image);
        std::swap(image_view, other.image_view);
        std::swap(allocation, other.allocation);
        std::swap(image_size, other.image_size);
        std::swap(image_format, other.image_format);
        std::swap(counter, other.counter);
        std::swap(allocator, other.allocator);
    }
    AllocatedImage& operator=(AllocatedImage other) {
        swap(other);
        return *this;
    }
    ~AllocatedImage();
};
} // namespace vkc
#endif
