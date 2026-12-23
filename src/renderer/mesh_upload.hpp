#ifndef GS_MESH_UPLOAD_HPP
#define GS_MESH_UPLOAD_HPP

#include <renderer/core/graphics_context.hpp>
#include <vulkan_core/resources/alloc_buf.hpp>
#include <vulkan_core/types.hpp>

namespace gs {
/**
 * @brief Given some indices and vertices, create a GPUMeshBuffer.
 * @param [in] indices The indices to use for index buffer.
 * @param [in] vertices The vertex data.
 * @returns The buffers with our mesh data, now uploaded to the GPU.
 * @todo Move this function to a more fitting class.
 */
vkc::GPUMeshBuffers upload_mesh(GraphicsContext& graphics_context, std::span<const uint32_t> indices,
                                std::span<const vkc::Vertex> vertices);

} // namespace gs
#endif
