#include <vulkan_high/frame_renderer.hpp>

#include <chrono>

#include <glm/ext/matrix_clip_space.hpp>
#include <glm/ext/matrix_transform.hpp>
#include <glm/glm.hpp>
#include <vk_mem_alloc.h>

#include <vulkan_high/materials/mat_img.hpp>
#include <vulkan_high/mesh_upload.hpp>
#include <vulkan_high/renderables/node_text.hpp>
#include <vulkan_low/descriptors/desc_layoutbuilder.hpp>
#include <vulkan_low/descriptors/desc_writer.hpp>
#include <vulkan_low/initializers.hpp>
#include <vulkan_low/pipelines.hpp>
#include <vulkan_text/font_manager.hpp>
#include <vulkan_text/text_generate.hpp>
#include <vulkan_text/types_text.hpp>

gs::FrameRenderer::FrameRenderer(GraphicsContext& graphics_context, AssetManagers& asset_managers,
                                 gf::wi::Extent2D dims)
    : device_handle(graphics_context.core.device) {
    VkExtent3D image_size = {dims.width, dims.height, 1};
    draw_image.image_format = VK_FORMAT_R16G16B16A16_SFLOAT;
    draw_image.image_size = image_size;
    VkImageUsageFlags draw_image_usage{};
    draw_image_usage |= VK_IMAGE_USAGE_TRANSFER_SRC_BIT;
    draw_image_usage |= VK_IMAGE_USAGE_TRANSFER_DST_BIT;
    draw_image_usage |= VK_IMAGE_USAGE_STORAGE_BIT;
    draw_image_usage |= VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT;

    draw_image = graphics_context.gpu_allocator.create_image(image_size, draw_image.image_format, draw_image_usage);

    depth_image.image_format = VK_FORMAT_D32_SFLOAT;
    depth_image.image_size = image_size;
    VkImageUsageFlags depth_usage_flags{};
    depth_usage_flags |= VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT;

    depth_image = graphics_context.gpu_allocator.create_image(image_size, depth_image.image_format, depth_usage_flags);

    {
        vkl_desc::DescriptorLayoutBuilder builder;
        builder.add_binding(0, VK_DESCRIPTOR_TYPE_STORAGE_IMAGE);
        draw_image_descriptor_layout = builder.build(graphics_context.core.device, VK_SHADER_STAGE_COMPUTE_BIT);
        draw_image_descriptors = graphics_context.global_descriptor_allocator.allocate(draw_image_descriptor_layout);
    }

    vkl_desc::DescriptorWriter writer;
    writer.write_image(0, draw_image.image_view, VK_NULL_HANDLE, VK_IMAGE_LAYOUT_GENERAL,
                       VK_DESCRIPTOR_TYPE_STORAGE_IMAGE);
    writer.update_set(graphics_context.core.device, draw_image_descriptors);
}

gs::FrameRenderer::~FrameRenderer() {
    vkDestroyDescriptorSetLayout(device_handle, draw_image_descriptor_layout, nullptr);
}

bool gs::FrameRenderer::is_visible(const vkl::RenderObject& obj, const glm::mat4 viewproj) {
    std::array<glm::vec3, 8> corners{
        glm::vec3{1, 1, 1},  glm::vec3{1, 1, -1},  glm::vec3{1, -1, 1},  glm::vec3{1, -1, -1},
        glm::vec3{-1, 1, 1}, glm::vec3{-1, 1, -1}, glm::vec3{-1, -1, 1}, glm::vec3{-1, -1, -1},
    };

    glm::mat4 matrix = viewproj * obj.transform;

    glm::vec3 min = {1.5, 1.5, 1.5};
    glm::vec3 max = {-1.5, -1.5, -1.5};

    for (int c = 0; c < 8; c++) {
        // project each corner into clip space
        glm::vec4 v = matrix * glm::vec4(obj.bounds.origin + (corners[c] * obj.bounds.extents), 1.f);

        // perspective correction
        v.x = v.x / v.w;
        v.y = v.y / v.w;
        v.z = v.z / v.w;

        min = glm::min(glm::vec3{v.x, v.y, v.z}, min);
        max = glm::max(glm::vec3{v.x, v.y, v.z}, max);
    }

    // check the clip space box is within the view
    if (min.z > 1.f || max.z < 0.f || min.x > 1.f || max.x < -1.f || min.y > 1.f || max.y < -1.f) {
        return false;
    } else {
        return true;
    }
}

void gs::FrameRenderer::draw_background(GraphicsContext& graphics_context, VkCommandBuffer cmd, VkImage image) {
    VkClearColorValue clearValue = {{0.0f, 0.0f, 0.0f, 1.0f}};
    VkImageSubresourceRange clearRange = gf::vk_init::image_subresource_range(VK_IMAGE_ASPECT_COLOR_BIT);
    vkCmdClearColorImage(cmd, image, VK_IMAGE_LAYOUT_GENERAL, &clearValue, 1, &clearRange);
}

void gs::FrameRenderer::draw_geometry(GraphicsContext& graphics_context, const RenderFrameContext& render_frame_context,
                                      VkCommandBuffer cmd, vkl_frames::Frame* frame, VkExtent2D draw_size) {
    graphics_context.stats.drawcall_count = 0;
    graphics_context.stats.triangle_count = 0;
    auto start = std::chrono::system_clock::now();

    // Setup for drawing
    vkl_res::AllocatedBuffer gpu_scene_data_buffer = graphics_context.gpu_allocator.create_buffer(
        sizeof(vkl::GPUSceneData), VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT, VMA_MEMORY_USAGE_CPU_TO_GPU);
    frame->deletion_stack.push_function([gpu_scene_data_buffer, this] {});

    VmaAllocationInfo info;
    vmaGetAllocationInfo(graphics_context.alloc.allocator, gpu_scene_data_buffer.allocation, &info);

    vkl::GPUSceneData* scene_uniform_data = reinterpret_cast<vkl::GPUSceneData*>(info.pMappedData);
    *scene_uniform_data = render_frame_context.gpu_scene_data;

    VkDescriptorSet global_descriptor = frame->frame_descriptors.allocate(gpu_scene_layout_reference);
    vkl_desc::DescriptorWriter writer;
    writer.write_buffer(0, gpu_scene_data_buffer.buffer, sizeof(vkl::GPUSceneData), 0,
                        VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER);
    writer.update_set(graphics_context.core.device, global_descriptor);

    VkRenderingAttachmentInfo color_attachment
        = gf::vk_init::attachment_info(draw_image.image_view, nullptr, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL);
    VkRenderingAttachmentInfo depth_attachment
        = gf::vk_init::depth_attachment_info(depth_image.image_view, VK_IMAGE_LAYOUT_DEPTH_ATTACHMENT_OPTIMAL);
    VkRenderingInfo render_info = gf::vk_init::rendering_info(draw_size, &color_attachment, &depth_attachment);
    vkCmdBeginRendering(cmd, &render_info);

    vkl::MaterialPipeline* last_pipeline = nullptr;
    vkl::MaterialInstance* last_material = nullptr;
    VkBuffer last_index_buffer = VK_NULL_HANDLE;

    // Creation of draw function.
    auto draw = [&](const vkl::RenderObject& rendered) {
        if (rendered.material != last_material) {
            last_material = rendered.material;
            if (rendered.material->pipeline != last_pipeline) {
                last_pipeline = rendered.material->pipeline;
                vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, rendered.material->pipeline->pipeline);
                vkCmdBindDescriptorSets(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, rendered.material->pipeline->layout, 0, 1,
                                        &global_descriptor, 0, nullptr);

                VkViewport viewport = {};
                viewport.x = 0;
                viewport.y = 0;
                viewport.width = draw_size.width;
                viewport.height = draw_size.height;
                viewport.minDepth = 0.f;
                viewport.maxDepth = 1.f;
                vkCmdSetViewport(cmd, 0, 1, &viewport);

                VkRect2D scissor = {};
                scissor.offset.x = 0;
                scissor.offset.y = 0;
                scissor.extent.width = draw_size.width;
                scissor.extent.height = draw_size.height;
                vkCmdSetScissor(cmd, 0, 1, &scissor);
            }
            vkCmdBindDescriptorSets(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, rendered.material->pipeline->layout, 1, 1,
                                    &rendered.material->material_set, 0, nullptr);
        }
        if (rendered.index_buffer != last_index_buffer) {
            last_index_buffer = rendered.index_buffer;
            vkCmdBindIndexBuffer(cmd, rendered.index_buffer, 0, VK_INDEX_TYPE_UINT32);
        }

        vkl::GPUDrawPushConstants push_constants;
        push_constants.vertex_buffer = rendered.vertex_buffer_address;
        push_constants.world_matrix = rendered.transform;
        vkCmdPushConstants(cmd, rendered.material->pipeline->layout, VK_SHADER_STAGE_VERTEX_BIT, 0,
                           sizeof(vkl::GPUDrawPushConstants), &push_constants);
        vkCmdDrawIndexed(cmd, rendered.index_count, 1, rendered.first_index, 0, 0);
        graphics_context.stats.drawcall_count++;
        graphics_context.stats.triangle_count += rendered.index_count / 3;
    };

    // Actual drawing
    for (const vkl::RenderObject& r : render_frame_context.draw_context.static_surfaces) {
        draw(r);
    }
    for (const vkl::RenderObject& r : render_frame_context.draw_context.opaque_surfaces) {
        if (is_visible(r, render_frame_context.gpu_scene_data.viewproj))
            draw(r);
    }
    for (const vkl::RenderObject& r : render_frame_context.draw_context.transparent_surfaces) {
        if (is_visible(r, render_frame_context.gpu_scene_data.viewproj))
            draw(r);
    }

    vkCmdEndRendering(cmd);
    auto end = std::chrono::system_clock::now();
    auto elapsed = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
    graphics_context.stats.mesh_draw_time = elapsed.count() / 1000.f;
}
