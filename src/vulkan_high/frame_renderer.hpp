#ifndef GS_FRAME_RENDERER_HPP
#define GS_FRAME_RENDERER_HPP

#include "vulkan_high/render_frame_context.hpp"
#include <vulkan/vulkan.h>

#include <glm/glm.hpp>

#include <garfish/camera.hpp>
#include <vulkan_high/graphics_context.hpp>
#include <vulkan_low/framedata.hpp>
#include <vulkan_low/graphics_context/imgbuf_alloc.hpp>
#include <vulkan_low/images.hpp>
#include <vulkan_low/shader_types.hpp>
#include <vulkan_low/types.hpp>
#include <window_input/wi_types.hpp>

// Temp data
#include <garfish/scenes/scene.hpp>
#include <vulkan_high/asset_loaders/gltf_loader.hpp>
#include <vulkan_high/asset_managers.hpp>
#include <vulkan_high/renderables/node.hpp>

namespace gs {
class FrameRenderer {
  public:
    FrameRenderer(GraphicsContext& graphics_context, AssetManagers& asset_managers, gf::wi::Extent2D dims);
    ~FrameRenderer();

    FrameRenderer(const FrameRenderer& other) = delete;
    FrameRenderer operator=(const FrameRenderer& other) = delete;

    void draw_background(GraphicsContext& graphics_context, VkCommandBuffer cmd, VkImage image);
    void draw_geometry(GraphicsContext& graphics_context, const RenderFrameContext& render_frame_context,
                       VkCommandBuffer cmd, vkl_frames::Frame* frame, VkExtent2D draw_size);

    bool is_visible(const vkl::RenderObject& obj, const glm::mat4 viewproj);

    vkl_res::AllocatedImage draw_image;
    vkl_res::AllocatedImage depth_image;
    VkDescriptorSet draw_image_descriptors;
    VkDescriptorSetLayout draw_image_descriptor_layout;
    VkDescriptorSetLayout
        gpu_scene_layout_reference; // TODO: would like a better alternative here. Set by GraphicsSystem right now.

  private:
    VkDevice device_handle;
};

} // namespace gs
#endif
