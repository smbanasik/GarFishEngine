#include <vulkan_high/graphics_system.hpp>

#include <chrono>

#include <ft2build.h>
#include FT_FREETYPE_H

#include <vulkan_high/materials/mat_img.hpp>
#include <vulkan_high/materials/mat_metrough.hpp>
#include <vulkan_low/descriptors/desc_layoutbuilder.hpp>
#include <window_input/wi_manager.hpp>

static FT_Library ft_lib;

gs::GraphicsSystem::GraphicsSystem(const com::PathFinder& path_finder, gf::wi::WIManager& wi_manager,
                                   gf::wi::WInputContext& wi_context)
    : render_target_formats{VK_FORMAT_R16G16B16A16_SFLOAT, VK_FORMAT_D32_SFLOAT},
      graphics_context(path_finder, wi_manager, wi_context),
      asset_managers(graphics_context, {gpu_scene_data_descriptor_layout, render_target_formats}),
      renderer(graphics_context, wi_context.window.get_window_dims()),
      frame_renderer(graphics_context, asset_managers, wi_context.window.get_window_dims()) {

    // Init gpu_scene_data descriptor layout
    vkl_desc::DescriptorLayoutBuilder builder;
    builder.add_binding(0, VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER);
    gpu_scene_data_descriptor_layout
        = builder.build(graphics_context.core.device, VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT);
    frame_renderer.gpu_scene_layout_reference = gpu_scene_data_descriptor_layout;

    // Create Materials
    asset_managers.mat_manager.create_material<vkh_mat::GLTFMetallic_Roughness>("metal_mat");
    asset_managers.mat_manager.create_material<vkh_mat::MaterialImage>("font_mat");

    // Init freetype for font manager
    FT_Error err = FT_Init_FreeType(&ft_lib);
    assert(err == 0);
    vkh_font_manager::FontManager::ft_lib = &ft_lib;

    renderer.temp_init_debug_ui(graphics_context, wi_manager, wi_context);

    is_init = true;

    frame_renderer.init_temp_data(graphics_context, asset_managers);
}

gs::GraphicsSystem::~GraphicsSystem() {
    vkDeviceWaitIdle(graphics_context.core.device);

    vkDestroyDescriptorSetLayout(graphics_context.core.device, gpu_scene_data_descriptor_layout, nullptr);

    frame_renderer.destroy_temp_data(graphics_context, asset_managers);
    graphics_context.global_descriptor_allocator.destroy_pools();
    graphics_context.global_deletion_stack.flush();
}

void gs::GraphicsSystem::draw_step(gf::wi::Extent2D dims) {

    auto start = std::chrono::system_clock::now();

    if (!should_render)
        return;

    if (renderer.is_window_resize_requested()) {
        renderer.resize_swapchain(graphics_context.core.device, dims);
    }

    renderer.temp_setup_debug_ui_frame(graphics_context, frame_renderer);

    renderer.render_frame(graphics_context, frame_renderer, dims);

    auto end = std::chrono::system_clock::now();
    auto elapsed = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
    graphics_context.stats.frametime = elapsed.count() / 1000.f;
}
