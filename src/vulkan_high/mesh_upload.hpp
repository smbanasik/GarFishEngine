#ifndef GS_MESH_UPLOAD_HPP
#define GS_MESH_UPLOAD_HPP

#include <vulkan_high/graphics_context.hpp>
#include <vulkan_low/resources/alloc_buf.hpp>
#include <vulkan_low/types.hpp>

namespace gs {
/**
 * @brief Given some indices and vertices, create a GPUMeshBuffer.
 * @param [in] indices The indices to use for index buffer.
 * @param [in] vertices The vertex data.
 * @returns The buffers with our mesh data, now uploaded to the GPU.
 * @todo Move this function to a more fitting class.
 */
vkl::GPUMeshBuffers upload_mesh(GraphicsContext& graphics_context, std::span<uint32_t> indices,
                                std::span<vkl::Vertex> vertices);

} // namespace gs
#endif