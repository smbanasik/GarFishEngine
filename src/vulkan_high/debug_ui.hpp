#ifndef GF_DEBUG_UI_HPP
#define GF_DEBUG_UI_HPP

#include <GLFW/glfw3.h>
#include <vulkan/vulkan.h>

#include <vulkan_high/frame_renderer.hpp>
#include <vulkan_high/graphics_context.hpp>
#include <vulkan_high/renderer.hpp>

namespace gf {
namespace debug_ui {

/**
 * @brief A draw function for imgui
 * @param [in, out] cmd The command buffer to recieve draw commands.
 * @param [in] image_view
 * @todo Provide more details
 */
void draw_imgui(gs::Renderer& renderer, VkCommandBuffer cmd, VkImageView image_view);

void setup_imgui_frame(gs::GraphicsContext& graphics_context, gs::Renderer& renderer,
                       gs::FrameRenderer& frame_renderer);

/**
 * @brief Initialize IMGUI
 * @param [in] window Windo that IMGUI is attached to.
 */
void init_imgui(gs::GraphicsContext& graphics_context, gs::Renderer& renderer, GLFWwindow* window);

} // namespace debug_ui
} // namespace gf

#endif
