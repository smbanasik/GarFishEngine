#ifndef GS_ASSET_MANAGERS_HPP
#define GS_ASSET_MANAGERS_HPP

#include <common/destructible_manager.hpp>
#include <renderer/managers/default_data.hpp>
#include <renderer/core/graphics_context.hpp>
#include <renderer/managers/image_manager.hpp>
#include <renderer/managers/material_manager.hpp>
#include <renderer/core/pipeline_environment.hpp>
#include <renderer/render_types.hpp>
#include <vulkan_core/graphics_context/imgbuf_alloc.hpp>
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

    gs::ImageManager image_manager;
    vkh_font_manager::FontManager font_manager;
    gs::mat::MaterialManager mat_manager;
    com::DestructibleManager<gs::MeshAsset> mesh_manager;
    com::DestructibleManager<vkc::AllocatedBuffer> buffer_manager;
    com::DestructibleManager<vkc::desc::DescriptorAllocatorGrowable> descriptor_pool_manager;
    gs::DefaultData default_data;
};

} // namespace gs
#endif