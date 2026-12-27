#ifndef GS_DEFAULT_DATA_HPP
#define GS_DEFAULT_DATA_HPP

#include <vulkan/vulkan.h>

#include <renderer/managers/image_manager.hpp>
#include <vulkan_core/mat_types.hpp>

namespace gs {
class DefaultData {
  public:
    DefaultData(VkDevice device, gs::ImageManager& image_alloc);
    ~DefaultData();

    DefaultData(const DefaultData& other) = delete;
    DefaultData operator=(const DefaultData& other) = delete;

    VkSampler default_sampler_linear;
    VkSampler default_sampler_nearest;

    // TODO: these being owned by the ImageManager is rough, but it's probably fine.
    // We could have these be copies but I don't see much of a reason to right now.
    vkc::AllocatedImage* white;
    vkc::AllocatedImage* gray;
    vkc::AllocatedImage* black;
    vkc::AllocatedImage* magenta;
    vkc::AllocatedImage* error_checkerboard;
    vkc::AllocatedImage* normal;

  private:
    VkDevice device;
};

} // namespace gs

#endif
