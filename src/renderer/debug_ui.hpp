#ifndef GF_DEBUG_UI_HPP
#define GF_DEBUG_UI_HPP

#include <GLFW/glfw3.h>
#include <vulkan/vulkan.h>

#include <renderer/core/frame_renderer.hpp>
#include <renderer/core/graphics_context.hpp>
#include <renderer/core/render_settings.hpp>
#include <renderer/core/renderer.hpp>

namespace debug_ui {

/**
 * @brief A draw function for imgui
 * @param [in, out] cmd The command buffer to recieve draw commands.
 * @param [in] image_view
 * @todo Provide more details
 */
void draw_imgui(gs::Renderer& renderer, VkCommandBuffer cmd, VkImageView image_view);

void setup_imgui_frame(gs::GraphicsContext& graphics_context, gs::RenderSettings& render_settings);

/**
 * @brief Initialize IMGUI
 * @param [in] window Windo that IMGUI is attached to.
 */
void init_imgui(gs::GraphicsContext& graphics_context, gs::Renderer& renderer, GLFWwindow* window);

} // namespace debug_ui

#endif
