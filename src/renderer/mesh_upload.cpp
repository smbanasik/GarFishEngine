#include <renderer/mesh_upload.hpp>

#define VMA_IMPLEMENTATION
#include <vk_mem_alloc.h>

vkc::GPUMeshBuffers gs::upload_mesh(GraphicsContext& graphics_context, std::span<const uint32_t> indices,
                                    std::span<const vkc::Vertex> vertices) {
    const size_t index_buffer_size = indices.size() * sizeof(uint32_t);
    const size_t vertex_buffer_size = vertices.size() * sizeof(vkc::Vertex);

    vkc::GPUMeshBuffers new_mesh;
    new_mesh.vertex_buffer = graphics_context.gpu_allocator.create_buffer(
        vertex_buffer_size,
        VK_BUFFER_USAGE_STORAGE_BUFFER_BIT | VK_BUFFER_USAGE_TRANSFER_DST_BIT
            | VK_BUFFER_USAGE_SHADER_DEVICE_ADDRESS_BIT,
        VMA_MEMORY_USAGE_GPU_ONLY);
    new_mesh.index_buffer = graphics_context.gpu_allocator.create_buffer(
        index_buffer_size, VK_BUFFER_USAGE_INDEX_BUFFER_BIT | VK_BUFFER_USAGE_TRANSFER_DST_BIT,
        VMA_MEMORY_USAGE_GPU_ONLY);
    VkBufferDeviceAddressInfo device_address_info{.sType = VK_STRUCTURE_TYPE_BUFFER_DEVICE_ADDRESS_INFO,
                                                  .buffer = new_mesh.vertex_buffer.buffer};
    new_mesh.vertex_buffer_address = vkGetBufferDeviceAddress(graphics_context.core.device, &device_address_info);

    vkc::AllocatedBuffer staging_buffer = graphics_context.gpu_allocator.create_buffer(
        vertex_buffer_size + index_buffer_size, VK_BUFFER_USAGE_TRANSFER_SRC_BIT, VMA_MEMORY_USAGE_CPU_ONLY);
    void* data = staging_buffer.allocation->GetMappedData();
    memcpy(data, vertices.data(), vertex_buffer_size);
    memcpy((char*)data + vertex_buffer_size, indices.data(), index_buffer_size);

    graphics_context.imm_frame.immediate_submit([&](VkCommandBuffer cmd) {
        VkBufferCopy vertex_copy{0};
        vertex_copy.dstOffset = 0;
        vertex_copy.srcOffset = 0;
        vertex_copy.size = vertex_buffer_size;
        vkCmdCopyBuffer(cmd, staging_buffer.buffer, new_mesh.vertex_buffer.buffer, 1, &vertex_copy);

        VkBufferCopy index_copy{0};
        index_copy.dstOffset = 0;
        index_copy.srcOffset = vertex_buffer_size;
        index_copy.size = index_buffer_size;
        vkCmdCopyBuffer(cmd, staging_buffer.buffer, new_mesh.index_buffer.buffer, 1, &index_copy);
    });

    return new_mesh;
}
