#ifndef VK_RENDERER_HPP
#define VK_RENDERER_HPP

#include <stdint.h>

#include <vulkan/vulkan.h>

#include <renderer/managers/asset_managers.hpp>
#include <renderer/core/frame_renderer.hpp>
#include <renderer/core/graphics_context.hpp>
#include <renderer/core/render_frame_context.hpp>
#include <renderer/core/render_settings.hpp>
#include <vulkan_core/framedata.hpp>
#include <vulkan_core/graphics_context/core.hpp>
#include <vulkan_core/graphics_context/imgbuf_alloc.hpp>
#include <vulkan_core/imm_frame.hpp>
#include <vulkan_core/swapchain.hpp>
#include <window_input/wi_types.hpp>

namespace gs {

class Renderer {
  public:
    Renderer(gs::GraphicsContext& graphics_context, RenderSettings& render_settings, wi::Extent2D dims);

    /**
     * @brief Update the swapchain.
     * @param [in] width New width.
     * @param [in] height New height.
     * @returns Whether the resize occured or not.
     */
    void resize_swapchain(VkDevice device, wi::Extent2D dims);

    void render_frame(gs::GraphicsContext& graphics_context, FrameRenderer& frame_renderer,
                      const RenderFrameContext& render_frame_context);

    bool is_window_resize_requested() { return window_resize_requested; }
    void request_window_resize() { window_resize_requested = true; }
    uint64_t get_frame_number() { return frame_number; }
    vkc::frames::Frame& get_current_frame() {
        return frame_data.active_frames[frame_number % vkc::frames::FRAME_OVERLAP];
    }

    vkc::frames::SwapChain swapchain;
    vkc::frames::FrameData frame_data;
    uint64_t frame_number;

    void temp_run_debug_ui_frame(VkCommandBuffer cmd, VkImageView image_view);

  private:
    bool window_resize_requested = false;
    RenderSettings* render_settings_ref;
};

} // namespace gs
#endif
