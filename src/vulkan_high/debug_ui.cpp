#include "vulkan_high/frame_renderer.hpp"
#include <vulkan_high/debug_ui.hpp>

#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_vulkan.h>

#include <vulkan_low/initializers.hpp>

void gf::debug_ui::draw_imgui(gs::Renderer& renderer, VkCommandBuffer cmd, VkImageView target_image_view) {
    VkRenderingAttachmentInfo color_attachment
        = vk_init::attachment_info(target_image_view, nullptr, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL);
    VkRenderingInfo render_info
        = vk_init::rendering_info(renderer.swapchain.swapchain_extent, &color_attachment, nullptr);

    vkCmdBeginRendering(cmd, &render_info);

    ImGui_ImplVulkan_RenderDrawData(ImGui::GetDrawData(), cmd);

    vkCmdEndRendering(cmd);
}

void gf::debug_ui::setup_imgui_frame(gs::GraphicsContext& graphics_context, gs::Renderer& renderer,
                                     gs::FrameRenderer& frame_renderer) {
    ImGui_ImplVulkan_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();

    // ImGui::ShowDemoWindow();
    if (ImGui::Begin("background")) {
        ImGui::SliderFloat("Render Scale", &renderer.render_scale, 0.3f, 1.0f);
        ImGui::InputFloat3("Translate", (float*)&frame_renderer.temp_transform);
        ImGui::SliderFloat("Rotation Speed", &frame_renderer.temp_rot_speed, 0.01f, 1.0f);
    }
    if (ImGui::Begin("Stats")) {
        ImGui::Text("frametime %f ms", graphics_context.stats.frametime);
        ImGui::Text("draw time %f ms", graphics_context.stats.mesh_draw_time);
        ImGui::Text("update time %f ms", graphics_context.stats.scene_update_time);
        ImGui::Text("triangles %i", graphics_context.stats.triangle_count);
        ImGui::Text("draws %i", graphics_context.stats.drawcall_count);
        ImGui::End();
    }
    ImGui::End();

    ImGui::Render();
}

void gf::debug_ui::init_imgui(gs::GraphicsContext& graphics_context, gs::Renderer& renderer, GLFWwindow* window) {

    VkDescriptorPoolSize pool_sizes[] = {{VK_DESCRIPTOR_TYPE_SAMPLER, 1000},
                                         {VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 1000},
                                         {VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE, 1000},
                                         {VK_DESCRIPTOR_TYPE_STORAGE_IMAGE, 1000},
                                         {VK_DESCRIPTOR_TYPE_UNIFORM_TEXEL_BUFFER, 1000},
                                         {VK_DESCRIPTOR_TYPE_STORAGE_TEXEL_BUFFER, 1000},
                                         {VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER, 1000},
                                         {VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, 1000},
                                         {VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER_DYNAMIC, 1000},
                                         {VK_DESCRIPTOR_TYPE_STORAGE_BUFFER_DYNAMIC, 1000},
                                         {VK_DESCRIPTOR_TYPE_INPUT_ATTACHMENT, 1000}};

    VkDescriptorPoolCreateInfo pool_info = {};
    pool_info.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO;
    pool_info.flags = VK_DESCRIPTOR_POOL_CREATE_FREE_DESCRIPTOR_SET_BIT;
    pool_info.maxSets = 1000;
    pool_info.poolSizeCount = (uint32_t)std::size(pool_sizes);
    pool_info.pPoolSizes = pool_sizes;

    VkDescriptorPool imguiPool;
    vkCreateDescriptorPool(graphics_context.core.device, &pool_info, nullptr, &imguiPool);

    ImGui::CreateContext();
    ImGui_ImplGlfw_InitForVulkan(window, true);
    ImGui_ImplVulkan_InitInfo init_info = {};
    init_info.Instance = graphics_context.core.instance;
    init_info.PhysicalDevice = graphics_context.core.gpu;
    init_info.Device = graphics_context.core.device;
    init_info.Queue = graphics_context.core.graphics_queue;
    init_info.DescriptorPool = imguiPool;
    init_info.MinImageCount = 3;
    init_info.ImageCount = 3;
    init_info.UseDynamicRendering = true;
    init_info.PipelineRenderingCreateInfo = {.sType = VK_STRUCTURE_TYPE_PIPELINE_RENDERING_CREATE_INFO};
    init_info.PipelineRenderingCreateInfo.colorAttachmentCount = 1;
    init_info.PipelineRenderingCreateInfo.pColorAttachmentFormats = &renderer.swapchain.swapchain_format;
    init_info.MSAASamples = VK_SAMPLE_COUNT_1_BIT;

    ImGui_ImplVulkan_Init(&init_info);
    ImGui_ImplVulkan_CreateFontsTexture();

    VkDevice device = graphics_context.core.device;
    graphics_context.global_deletion_stack.push_function([device, imguiPool]() {
        ImGui_ImplVulkan_Shutdown();
        vkDestroyDescriptorPool(device, imguiPool, nullptr);
    });
}
