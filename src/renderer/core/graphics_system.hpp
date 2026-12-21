/**
 * @file
 * @brief Vulkan entrypoint for engine, holds everything to render graphics
 * @author Spencer Banasik
 */
#ifndef GS_GRAPHICS_SYSTEM_HPP
#define GS_GRAPHICS_SYSTEM_HPP

#include <common/paths.hpp>
#include <aligar/stats.hpp>
#include <renderer/managers/asset_managers.hpp>
#include <renderer/core/graphics_context.hpp>
#include <renderer/core/render_frame_context.hpp>
#include <renderer/core/render_settings.hpp>
#include <renderer/core/render_targets.hpp>
#include <renderer/core/renderer.hpp>
#include <window_input/wi_types.hpp>

namespace wi {
class WIManager;
class WInputContext;
} // namespace wi

namespace gs {
/**
 * @class GraphicsSystem
 * @brief The main vulkan manager.
 * @details This class owns all of the abstract vulkan constructs and
 * initializes the vulkan library. All of vulkan's setup and concepts are here.
 * @pre Requires a setup WInputContext to function.
 */
class GraphicsSystem {
  public:
    GraphicsSystem(const com::PathFinder& path_finder, wi::WIManager& wi_manager,
                   wi::WInputContext& wi_context);
    ~GraphicsSystem();
    GraphicsSystem(const GraphicsSystem& other) = delete;
    GraphicsSystem& operator=(const GraphicsSystem& other) = delete;

    bool is_initialized() { return is_init; }
    bool get_can_render() { return can_render; }
    void set_can_render(bool can_render) { this->can_render = can_render; }
    void clear_draw_context() {
        render_frame_context.draw_context.opaque_surfaces.clear();
        render_frame_context.draw_context.static_surfaces.clear();
        render_frame_context.draw_context.transparent_surfaces.clear();
    }
    void request_window_resize() { renderer.request_window_resize(); }
    vkc::frames::Frame& get_current_frame() { return renderer.get_current_frame(); }
    uint64_t get_frame_number() { return renderer.get_frame_number(); }

    void draw_step(wi::Extent2D dims);

    VkDescriptorSetLayout gpu_scene_data_descriptor_layout{};
    RenderTargetFormats render_target_formats;
    RenderSettings render_settings{};
    RenderFrameContext render_frame_context;

    GraphicsContext graphics_context;
    AssetManagers asset_managers;

    Renderer renderer;
    FrameRenderer frame_renderer;

  private:
    bool is_init = false;
    bool can_render = false;
};

} // namespace gs
#endif
