#ifndef GS_FRAME_RENDERER_HPP
#define GS_FRAME_RENDERER_HPP

#include "renderer/core/render_frame_context.hpp"
#include <vulkan/vulkan.h>

#include <glm/glm.hpp>

#include <aligar/camera.hpp>
#include <renderer/core/graphics_context.hpp>
#include <vulkan_core/framedata.hpp>
#include <vulkan_core/graphics_context/imgbuf_alloc.hpp>
#include <vulkan_core/images.hpp>
#include <vulkan_core/shader_types.hpp>
#include <vulkan_core/types.hpp>
#include <window_input/wi_types.hpp>

// Temp data
#include <aligar/scenes/scene.hpp>
#include <renderer/asset_loaders/gltf_loader.hpp>
#include <renderer/managers/asset_managers.hpp>
#include <renderer/renderables/node.hpp>

namespace gs {
class FrameRenderer {
  public:
    FrameRenderer(GraphicsContext& graphics_context, AssetManagers& asset_managers, wi::Extent2D dims);
    ~FrameRenderer();

    FrameRenderer(const FrameRenderer& other) = delete;
    FrameRenderer operator=(const FrameRenderer& other) = delete;

    void draw_background(GraphicsContext& graphics_context, VkCommandBuffer cmd, VkImage image);
    void draw_geometry(GraphicsContext& graphics_context, const RenderFrameContext& render_frame_context,
                       VkCommandBuffer cmd, vkc::frames::Frame* frame, VkExtent2D draw_size);

    bool is_visible(const vkc::RenderObject& obj, const glm::mat4 viewproj);

    vkc::AllocatedImage draw_image;
    vkc::AllocatedImage depth_image;
    VkDescriptorSet draw_image_descriptors;
    VkDescriptorSetLayout draw_image_descriptor_layout;
    VkDescriptorSetLayout
        gpu_scene_layout_reference; // TODO: would like a better alternative here. Set by GraphicsSystem right now.

  private:
    VkDevice device_handle;
};

} // namespace gs
#endif
