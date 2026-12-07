#ifndef GS_DEFAULT_DATA_HPP
#define GS_DEFAULT_DATA_HPP

#include <vulkan/vulkan.h>

#include <vulkan_high/image_manager.hpp>
#include <vulkan_low/mat_types.hpp>

namespace gs {
class DefaultData {
  public:
    DefaultData(VkDevice device, vkh::ImageManager& image_alloc);
    ~DefaultData();

    DefaultData(const DefaultData& other) = delete;
    DefaultData operator=(const DefaultData& other) = delete;

    VkSampler default_sampler_linear;
    VkSampler default_sampler_nearest;

    // TODO: these being owned by the ImageManager is rough, but it's probably fine.
    // We could have these be copies but I don't see much of a reason to right now.
    vkl_res::AllocatedImage* white;
    vkl_res::AllocatedImage* gray;
    vkl_res::AllocatedImage* black;
    vkl_res::AllocatedImage* magenta;
    vkl_res::AllocatedImage* error_checkerboard;

  private:
    VkDevice device;
};

} // namespace gs

#endif