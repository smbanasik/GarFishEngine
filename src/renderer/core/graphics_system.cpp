#include <renderer/core/graphics_system.hpp>

#include <chrono>

#include <ft2build.h>
#include FT_FREETYPE_H

#include <renderer/debug_ui.hpp>
#include <renderer/materials/mat_img.hpp>
#include <renderer/materials/mat_metrough.hpp>
#include <renderer/materials/mat_pbr.hpp>
#include <vulkan_core/descriptors/desc_layoutbuilder.hpp>
#include <window_input/wi_manager.hpp>

static FT_Library ft_lib;

gs::GraphicsSystem::GraphicsSystem(const com::PathFinder& path_finder, wi::WIManager& wi_manager,
                                   wi::WInputContext& wi_context)
    : render_target_formats{VK_FORMAT_R16G16B16A16_SFLOAT, VK_FORMAT_D32_SFLOAT},
      graphics_context(path_finder, wi_manager, wi_context),
      asset_managers(graphics_context, {gpu_scene_data_descriptor_layout, render_target_formats}),
      renderer(graphics_context, render_settings, wi_context.window.get_window_dims()),
      frame_renderer(graphics_context, asset_managers, wi_context.window.get_window_dims()) {

    // Init gpu_scene_data descriptor layout
    vkc::desc::DescriptorLayoutBuilder builder;
    builder.add_binding(0, VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER);
    gpu_scene_data_descriptor_layout
        = builder.build(graphics_context.core.device, VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT);
    frame_renderer.gpu_scene_layout_reference = gpu_scene_data_descriptor_layout;

    // Create Materials
    asset_managers.mat_manager.create_material<gs::mat::GLTFMetallic_Roughness>("metal_mat");
    asset_managers.mat_manager.create_material<gs::mat::MaterialImage>("font_mat");
    asset_managers.mat_manager.create_material<gs::mat::GeneralPBR>("pbr_mat");

    // Init freetype for font manager
    FT_Error err = FT_Init_FreeType(&ft_lib);
    assert(err == 0);
    vkh_font_manager::FontManager::ft_lib = &ft_lib;

    is_init = true;
}

gs::GraphicsSystem::~GraphicsSystem() {
    vkDeviceWaitIdle(graphics_context.core.device);

    vkDestroyDescriptorSetLayout(graphics_context.core.device, gpu_scene_data_descriptor_layout, nullptr);

    graphics_context.global_descriptor_allocator.destroy_pools();
    graphics_context.global_deletion_stack.flush();
}

void gs::GraphicsSystem::draw_step(wi::Extent2D dims) {

    auto start = std::chrono::system_clock::now();

    if (!can_render)
        return;

    if (renderer.is_window_resize_requested()) {
        renderer.resize_swapchain(graphics_context.core.device, dims);
    }

    if (render_settings.should_draw_debugui) {
        debug_ui::setup_imgui_frame(this->graphics_context, this->render_settings);
    }

    renderer.render_frame(graphics_context, frame_renderer, render_frame_context);

    auto end = std::chrono::system_clock::now();
    auto elapsed = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
    graphics_context.stats.frametime = elapsed.count() / 1000.f;
}
