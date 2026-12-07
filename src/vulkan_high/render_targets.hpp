#ifndef GS_RENDER_TARGETS_HPP
#define GS_RENDER_TARGETS_HPP

#include <vulkan/vulkan.h>

namespace gs {

struct RenderTargetFormats {
    VkFormat draw{};
    VkFormat depth{};
};

} // namespace gs
#endif