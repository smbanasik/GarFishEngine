#ifndef GS_FRAME_RENDERER_HPP
#define GS_FRAME_RENDERER_HPP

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

    void draw_background(GraphicsContext& graphics_context, VkCommandBuffer cmd, VkExtent2D draw_size);
    void draw_geometry(GraphicsContext& graphics_context, VkCommandBuffer cmd, vkl_frames::Frame* frame,
                       VkExtent2D draw_size); // TODO: frame_context likely needed.

    void update_scene(GraphicsContext& graphics_context, gf::wi::Extent2D dims);
    bool is_visible(const vkl::RenderObject& obj, const glm::mat4 viewproj);

    void init_temp_data(GraphicsContext& graphics_context, AssetManagers& asset_managers);
    void run_temp_data(GraphicsContext& graphics_context, VkCommandBuffer cmd, VkExtent2D draw_size);
    void destroy_temp_data(GraphicsContext& graphics_context, AssetManagers& asset_managers);

    vkl_res::AllocatedImage draw_image;
    vkl_res::AllocatedImage depth_image;
    VkDescriptorSet draw_image_descriptors;
    VkDescriptorSetLayout draw_image_descriptor_layout;
    VkDescriptorSetLayout
        gpu_scene_layout_reference; // TODO: would like a better alternative here. Set by GraphicsSystem right now.

    vkl::DrawContext main_draw_context;

    vkl::GPUSceneData scene_data;

    // TODO: figure out where this goes.
    gf::Camera camera;

    std::unordered_map<std::string,
                       std::shared_ptr<vkh_render::Node>> temp_loaded_nodes; // TODO: asset manager
    std::unordered_map<std::string,
                       std::shared_ptr<scenes::Scene>> temp_loaded_scenes; // TODO: asset manager
    glm::vec3 temp_transform{};
    float temp_rot_speed{0.f};
    std::vector<vkl::ComputeEffect> temp_background_effects;
    int temp_current_background_effect{0};
    VkPipeline temp_gradient_pipeline;
    VkPipelineLayout temp_gradient_pipeline_layout;
    vkl::MaterialInstance temp_image_mat_data;

  private:
    VkDevice device_handle;
};

} // namespace gs
#endif
