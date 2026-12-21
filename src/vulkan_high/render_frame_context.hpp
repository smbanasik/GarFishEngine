#ifndef GS_RENDER_FRAME_CONTEXT_HPP
#define GS_RENDER_FRAME_CONTEXT_HPP
#include <vulkan_low/shader_types.hpp>
#include <vulkan_low/types.hpp>
namespace gs {
struct RenderFrameContext {
    vkl::DrawContext draw_context;
    vkl::GPUSceneData gpu_scene_data;
};

} // namespace gs
#endif
