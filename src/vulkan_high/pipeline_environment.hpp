#ifndef GS_PIPELINE_ENVIRONMENT_HPP
#define GS_PIPELINE_ENVIRONMENT_HPP

#include <vulkan/vulkan.h>

#include <vulkan_high/render_targets.hpp>

namespace gs {
struct PipelineEnvironment {
    const VkDescriptorSetLayout& gpu_scene_data_descriptor_layout;
    RenderTargetFormats render_target_formats;
};

} // namespace gs
#endif