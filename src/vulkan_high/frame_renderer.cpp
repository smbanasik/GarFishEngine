#include <vulkan_high/frame_renderer.hpp>

#include <chrono>
#include <iostream>

#include <glm/ext/matrix_clip_space.hpp>
#include <glm/ext/matrix_transform.hpp>
#include <glm/glm.hpp>
#include <vk_mem_alloc.h>

#include <vulkan_high/asset_loaders/gltf.hpp>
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

    // VmaAllocationCreateInfo image_alloc_info = {};
    // image_alloc_info.usage = VMA_MEMORY_USAGE_GPU_ONLY;
    // image_alloc_info.requiredFlags = VkMemoryPropertyFlags(VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);

    // VkImageCreateInfo image_info = gf::vk_init::image_info(draw_image.image_format, image_size, draw_image_usage);
    //  vmaCreateImage(graphics_context.alloc.allocator, &image_info, &image_alloc_info, &draw_image.image,
    //                 &draw_image.allocation, nullptr);
    draw_image = graphics_context.gpu_allocator.create_image(image_size, draw_image.image_format, draw_image_usage);

    // VkImageViewCreateInfo view_info
    //     = gf::vk_init::image_view_info(draw_image.image_format, draw_image.image, VK_IMAGE_ASPECT_COLOR_BIT);
    // vkCreateImageView(graphics_context.core.device, &view_info, nullptr, &draw_image.image_view);

    depth_image.image_format = VK_FORMAT_D32_SFLOAT;
    depth_image.image_size = image_size;
    VkImageUsageFlags depth_usage_flags{};
    depth_usage_flags |= VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT;

    depth_image = graphics_context.gpu_allocator.create_image(image_size, depth_image.image_format, depth_usage_flags);

    // VkImageCreateInfo depth_image_info
    //     = gf::vk_init::image_info(depth_image.image_format, image_size, depth_usage_flags);
    // vmaCreateImage(graphics_context.alloc.allocator, &depth_image_info, &image_alloc_info, &depth_image.image,
    //                &depth_image.allocation, nullptr);
    // VkImageViewCreateInfo depth_view_info
    //     = gf::vk_init::image_view_info(depth_image.image_format, depth_image.image, VK_IMAGE_ASPECT_DEPTH_BIT);
    // vkCreateImageView(graphics_context.core.device, &depth_view_info, nullptr, &depth_image.image_view);

    {
        vkl_desc::DescriptorLayoutBuilder builder;
        builder.add_binding(0, VK_DESCRIPTOR_TYPE_STORAGE_IMAGE);
        draw_image_descriptor_layout = builder.build(graphics_context.core.device, VK_SHADER_STAGE_COMPUTE_BIT);
        draw_image_descriptors = graphics_context.global_descriptor_allocator.allocate(graphics_context.core.device,
                                                                                       draw_image_descriptor_layout);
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

void gs::FrameRenderer::draw_background(GraphicsContext& graphics_context, VkCommandBuffer cmd, VkExtent2D draw_size) {
    run_temp_data(graphics_context, cmd, draw_size);
}

void gs::FrameRenderer::draw_geometry(GraphicsContext& graphics_context, VkCommandBuffer cmd, vkl_frames::Frame* frame,
                                      VkExtent2D draw_size) {
    graphics_context.stats.drawcall_count = 0;
    graphics_context.stats.triangle_count = 0;
    auto start = std::chrono::system_clock::now();

    // Setup for drawing
    vkl_res::AllocatedBuffer gpu_scene_data_buffer = graphics_context.gpu_allocator.create_buffer(
        sizeof(vkl::GPUSceneData), VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT, VMA_MEMORY_USAGE_CPU_TO_GPU);
    frame->deletion_stack.push_function(
        [gpu_scene_data_buffer, this] { gpu_scene_data_buffer.counter.can_delete_resources(); });

    VmaAllocationInfo info;
    vmaGetAllocationInfo(graphics_context.alloc.allocator, gpu_scene_data_buffer.allocation, &info);

    vkl::GPUSceneData* scene_uniform_data = reinterpret_cast<vkl::GPUSceneData*>(info.pMappedData);
    *scene_uniform_data = scene_data;

    VkDescriptorSet global_descriptor
        = frame->frame_descriptors.allocate(graphics_context.core.device, gpu_scene_layout_reference);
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
    for (const vkl::RenderObject& r : main_draw_context.static_surfaces) {
        draw(r);
    }
    for (const vkl::RenderObject& r : main_draw_context.opaque_surfaces) {
        if (is_visible(r, scene_data.viewproj))
            draw(r);
    }
    for (const vkl::RenderObject& r : main_draw_context.transparent_surfaces) {
        if (is_visible(r, scene_data.viewproj))
            draw(r);
    }

    vkCmdEndRendering(cmd);
    auto end = std::chrono::system_clock::now();
    auto elapsed = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
    graphics_context.stats.mesh_draw_time = elapsed.count() / 1000.f;
}

void gs::FrameRenderer::update_scene(GraphicsContext& graphics_context, gf::wi::Extent2D dims) {

    auto start = std::chrono::system_clock::now();
    camera.update();

    main_draw_context.opaque_surfaces.clear();
    main_draw_context.transparent_surfaces.clear();
    main_draw_context.static_surfaces.clear();

    // TODO: temporary
    temp_loaded_scenes["structure"]->draw(glm::mat4{1.f}, main_draw_context);
    temp_loaded_nodes["hello_text"]->draw(glm::mat4{1.f}, main_draw_context);

    scene_data.view = camera.get_view_matrix();
    scene_data.proj = glm::perspective(glm::radians(70.f),
                                       static_cast<float>(dims.width) / static_cast<float>(dims.height), 10000.f, 0.1f);
    scene_data.proj[1][1] *= -1;
    scene_data.viewproj = scene_data.proj * scene_data.view;

    scene_data.ambient_color = glm::vec4(.1f);
    scene_data.sunlight_color = glm::vec4(1.f);
    scene_data.sunlight_direction = glm::vec4(0, 1, 0.5, 1.f);
    auto end = std::chrono::system_clock::now();
    auto elapsed = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
    graphics_context.stats.scene_update_time = elapsed.count() / 1000.f;
}

void gs::FrameRenderer::init_temp_data(GraphicsContext& graphics_context, AssetManagers& asset_managers) {

    VkPipelineLayoutCreateInfo compute_layout{};
    compute_layout.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
    compute_layout.pNext = nullptr;
    compute_layout.pSetLayouts = &draw_image_descriptor_layout;
    compute_layout.setLayoutCount = 1;

    VkPushConstantRange push_constant{};
    push_constant.offset = 0;
    push_constant.size = sizeof(vkl::ComputePushConstants);
    push_constant.stageFlags = VK_SHADER_STAGE_COMPUTE_BIT;

    compute_layout.pPushConstantRanges = &push_constant;
    compute_layout.pushConstantRangeCount = 1;

    vkCreatePipelineLayout(graphics_context.core.device, &compute_layout, nullptr, &temp_gradient_pipeline_layout);

    VkShaderModule gradient_shader;
    if (!gf::vk_pipe::load_shader_module(
            graphics_context.path_finder.get_file_path("shaders/gradient_color.comp.spv").string().c_str(),
            graphics_context.core.device, &gradient_shader))
        std::cout << "| ERROR: compute shader was not built.\n";
    VkShaderModule sky_shader;
    if (!gf::vk_pipe::load_shader_module(
            graphics_context.path_finder.get_file_path("shaders/gradient_color.comp.spv").string().c_str(),
            graphics_context.core.device,
            &sky_shader)) // TEMP CHANGED TO GRADIENT
        std::cout << "| ERROR: compute shader was not built.\n";

    VkPipelineShaderStageCreateInfo stage_info{};
    stage_info.sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
    stage_info.pNext = nullptr;
    stage_info.stage = VK_SHADER_STAGE_COMPUTE_BIT;
    stage_info.module = gradient_shader;
    stage_info.pName = "main";

    VkComputePipelineCreateInfo compute_create_info{};
    compute_create_info.sType = VK_STRUCTURE_TYPE_COMPUTE_PIPELINE_CREATE_INFO;
    compute_create_info.pNext = nullptr;
    compute_create_info.layout = temp_gradient_pipeline_layout;
    compute_create_info.stage = stage_info;

    vkl::ComputeEffect gradient;
    gradient.layout = temp_gradient_pipeline_layout;
    gradient.name = "gradient";
    gradient.data = {};
    gradient.data.data1 = {1, 0, 0, 1};
    gradient.data.data2 = {0, 0.5, 1, 1};

    vkCreateComputePipelines(graphics_context.core.device, VK_NULL_HANDLE, 1, &compute_create_info, nullptr,
                             &gradient.pipeline);

    compute_create_info.stage.module = sky_shader;
    vkl::ComputeEffect sky;
    sky.layout = temp_gradient_pipeline_layout;
    sky.name = "sky";
    sky.data = {};
    sky.data.data1 = {0.1, 0.2, 0.4, 0.97};

    vkCreateComputePipelines(graphics_context.core.device, VK_NULL_HANDLE, 1, &compute_create_info, nullptr,
                             &sky.pipeline);

    temp_background_effects.push_back(gradient);
    temp_background_effects.push_back(sky);

    VkDevice dev = graphics_context.core.device;
    graphics_context.global_deletion_stack.push_function([=]() {
        vkDestroyPipelineLayout(dev, temp_gradient_pipeline_layout, nullptr);
        vkDestroyPipeline(dev, gradient.pipeline, nullptr);
        vkDestroyPipeline(dev, sky.pipeline, nullptr);
    });

    vkDestroyShaderModule(graphics_context.core.device, gradient_shader, nullptr);
    vkDestroyShaderModule(graphics_context.core.device, sky_shader, nullptr);

    asset_managers.mat_manager.create_material<vkh_mat::MaterialImage>("font_mat");

    vkh_font_manager::Font arial = asset_managers.font_manager.load_font(
        "arial", graphics_context.path_finder.get_file_path("assets/arial.ttf").string());
    vk_text::MeshBufferData text_mesh_data = vk_text::generate_text_squares("Hello world!", arial);

    // Normalization for sake of test
    for (int i = 0; i < text_mesh_data.vertices.size(); i++) {
        text_mesh_data.vertices[i].position.x = text_mesh_data.vertices[i].position.x / draw_image.image_size.width;
        text_mesh_data.vertices[i].position.y = text_mesh_data.vertices[i].position.y / draw_image.image_size.height;
    }

    vkh_mat::MaterialImage::MaterialResources image_resources(graphics_context.gpu_allocator);
    image_resources.color_image = *arial.font_image;
    image_resources.color_sampler = asset_managers.default_data.default_sampler_nearest;

    temp_image_mat_data = asset_managers.mat_manager.get_material("font_mat")
                              ->write_material(graphics_context.core.device, vkl::MaterialPass::MainColor,
                                               image_resources, graphics_context.global_descriptor_allocator);

    vk_text::Word word;
    word.start_idx = 0;
    word.bounds = {};
    word.count = text_mesh_data.indices.size();
    word.material = std::make_shared<vk_text::TextMaterial>(temp_image_mat_data);
    std::shared_ptr<vk_text::TextAsset> text_mesh = std::make_shared<vk_text::TextAsset>();
    text_mesh->mesh_buffers = gs::upload_mesh(graphics_context, text_mesh_data.indices, text_mesh_data.vertices);
    text_mesh->name = "hello_text";
    text_mesh->surfaces.push_back(word);
    std::shared_ptr<vk_text::TextNode> sentence = std::make_shared<vk_text::TextNode>();
    sentence->mesh = text_mesh;
    sentence->local_transform = glm::mat4{1.f};
    sentence->world_transform = glm::mat4{1.f};
    temp_loaded_nodes[text_mesh->name] = std::move(sentence);

    std::string structurePath = graphics_context.path_finder.get_file_path("assets/structure.glb").string();
    auto structureFile = gf::vk_loader::load_gltf(graphics_context, asset_managers, structurePath);
    assert(structureFile.has_value());
    temp_loaded_scenes["structure"] = *structureFile;

    camera.position = glm::vec3(0.f, 0.f, 1.f);
}
void gs::FrameRenderer::run_temp_data(GraphicsContext& graphics_context, VkCommandBuffer cmd, VkExtent2D draw_size) {

    vkl::ComputeEffect& effect = temp_background_effects[temp_current_background_effect];
    vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_COMPUTE, effect.pipeline);
    vkCmdBindDescriptorSets(cmd, VK_PIPELINE_BIND_POINT_COMPUTE, temp_gradient_pipeline_layout, 0, 1,
                            &draw_image_descriptors, 0, nullptr);

    vkCmdPushConstants(cmd, temp_gradient_pipeline_layout, VK_SHADER_STAGE_COMPUTE_BIT, 0,
                       sizeof(vkl::ComputePushConstants), &effect.data);
    vkCmdDispatch(cmd, std::ceil(draw_size.width / 16.0), std::ceil(draw_size.height / 16.0), 1);
}
void gs::FrameRenderer::destroy_temp_data(GraphicsContext& graphics_context) {}