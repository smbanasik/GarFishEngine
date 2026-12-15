#ifndef GS_ASSET_MANAGERS_HPP
#define GS_ASSET_MANAGERS_HPP

#include <common/destructible_manager.hpp>
#include <vulkan_high/default_data.hpp>
#include <vulkan_high/graphics_context.hpp>
#include <vulkan_high/image_manager.hpp>
#include <vulkan_high/materials/material_manager.hpp>
#include <vulkan_high/pipeline_environment.hpp>
#include <vulkan_high/render_types.hpp>
#include <vulkan_low/graphics_context/imgbuf_alloc.hpp>
#include <vulkan_text/font_manager.hpp>

namespace gs {
struct AssetManagers {

    AssetManagers(gs::GraphicsContext& graphics_context, const gs::PipelineEnvironment& pipeline_environment)
        : image_manager(graphics_context.gpu_allocator), font_manager(graphics_context.gpu_allocator),
          mat_manager(graphics_context, pipeline_environment), mesh_manager(),
          default_data(graphics_context.core.device, image_manager) {};

    AssetManagers(const AssetManagers& other) = delete;
    AssetManagers& operator=(const AssetManagers& other) = delete;
    AssetManagers(const AssetManagers&& other) = delete;
    AssetManagers& operator=(const AssetManagers&& other) = delete;

    vkh::ImageManager image_manager;
    vkh_font_manager::FontManager font_manager;
    vkh_mat::MaterialManager mat_manager;
    com::DestructibleManager<vkh_render::MeshAsset> mesh_manager;
    com::DestructibleManager<vkl_res::AllocatedBuffer> buffer_manager;
    com::DestructibleManager<vkl_desc::DescriptorAllocatorGrowable> descriptor_pool_manager;
    gs::DefaultData default_data;
};

} // namespace gs
#endif