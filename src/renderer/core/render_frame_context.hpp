#ifndef GS_RENDER_FRAME_CONTEXT_HPP
#define GS_RENDER_FRAME_CONTEXT_HPP
#include <vulkan_core/shader_types.hpp>
#include <vulkan_core/types.hpp>
namespace gs {
struct RenderFrameContext {
    vkc::DrawContext draw_context;
    vkc::GPUSceneData gpu_scene_data;
};

} // namespace gs
#endif
