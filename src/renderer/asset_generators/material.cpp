#include "vulkan_core/resources/alloc_buf.hpp"
#include <renderer/asset_generators/material.hpp>

#include <renderer/asset_loaders/asset_group.hpp>
#include <renderer/materials/mat_metrough.hpp>
#include <vulkan_core/descriptors/desc_allocgrow.hpp>
#include <vulkan_core/mat_types.hpp>

vkc::MaterialInstance* generators::generate_matrough_instance(const gs::mat::GLTFMetallic_Roughness::MaterialSpec& spec,
                                                              gs::GraphicsContext& graphics_context,
                                                              gs::AssetManagers& asset_managers,
                                                              loader::AssetGroup& asset_group, const std::string& name,
                                                              const std::string& material_name) {

    vkc::desc::DescriptorAllocatorGrowable* descriptor_allocator
        = asset_managers.descriptor_pool_manager.get_item(asset_group.descriptor_pool_handle);

    gs::mat::GLTFMetallic_Roughness* mat_metrough
        = static_cast<gs::mat::GLTFMetallic_Roughness*>(asset_managers.mat_manager.get_material(material_name));

    vkc::AllocatedBuffer* buffer = asset_managers.buffer_manager.get_item(asset_group.buffer_handle);

    gs::mat::GLTFMetallic_Roughness::MaterialResources resources{graphics_context.gpu_allocator};
    resources.color_image = spec.color_image != nullptr ? *spec.color_image : *asset_managers.default_data.white;
    resources.color_sampler = spec.color_sampler != VK_NULL_HANDLE ? spec.color_sampler
                                                                   : asset_managers.default_data.default_sampler_linear;
    resources.metal_rough_image
        = spec.metal_rough_image != nullptr ? *spec.metal_rough_image : *asset_managers.default_data.white;
    resources.metal_rough_sampler = spec.metal_rough_sampler != VK_NULL_HANDLE
                                      ? spec.metal_rough_sampler
                                      : asset_managers.default_data.default_sampler_linear;
    resources.data_buffer = buffer->buffer;
    resources.data_buffer_offset
        = sizeof(gs::mat::GLTFMetallic_Roughness::MaterialConstants) * asset_group.material_instance_handles.size();

    auto* constants_dst = reinterpret_cast<gs::mat::GLTFMetallic_Roughness::MaterialConstants*>(
        static_cast<char*>(buffer->info.pMappedData) + resources.data_buffer_offset);
    *constants_dst = spec.constants;

    asset_group.material_instance_handles.push_back(
        loader::create_material_instance_handle_name(name, asset_group.material_instance_handles.size()));

    vkc::MaterialInstance instance
        = mat_metrough->write_material(graphics_context.core.device, spec.pass, resources, *descriptor_allocator);
    asset_managers.mat_manager.add_material_instance(asset_group.material_instance_handles.back(), std::move(instance));

    return asset_managers.mat_manager.get_material_instance(asset_group.material_instance_handles.back());
}

vkc::MaterialInstance* generators::generate_pbr_instance(const gs::mat::GeneralPBR::MaterialSpec& spec,
                                                         gs::GraphicsContext& graphics_context,
                                                         gs::AssetManagers& asset_managers,
                                                         loader::AssetGroup& asset_group, const std::string& name,
                                                         const std::string& material_name) {

    vkc::desc::DescriptorAllocatorGrowable* descriptor_allocator
        = asset_managers.descriptor_pool_manager.get_item(asset_group.descriptor_pool_handle);

    gs::mat::GeneralPBR* mat_metrough
        = static_cast<gs::mat::GeneralPBR*>(asset_managers.mat_manager.get_material(material_name));

    vkc::AllocatedBuffer* buffer = asset_managers.buffer_manager.get_item(asset_group.buffer_handle);

    gs::mat::GeneralPBR::MaterialResources resources{graphics_context.gpu_allocator};
    resources.color_image = spec.color_image != nullptr ? *spec.color_image : *asset_managers.default_data.white;
    resources.color_sampler = spec.color_sampler != VK_NULL_HANDLE ? spec.color_sampler
                                                                   : asset_managers.default_data.default_sampler_linear;
    resources.metal_rough_image
        = spec.metal_rough_image != nullptr ? *spec.metal_rough_image : *asset_managers.default_data.white;
    resources.metal_rough_sampler = spec.metal_rough_sampler != VK_NULL_HANDLE
                                      ? spec.metal_rough_sampler
                                      : asset_managers.default_data.default_sampler_linear;
    resources.normal_image = spec.normal_image != nullptr ? *spec.normal_image : *asset_managers.default_data.normal;
    resources.normal_sampler = spec.normal_sampler != VK_NULL_HANDLE
                                 ? spec.normal_sampler
                                 : asset_managers.default_data.default_sampler_linear;
    resources.data_buffer = buffer->buffer;
    resources.data_buffer_offset
        = sizeof(gs::mat::GeneralPBR::MaterialConstants) * asset_group.material_instance_handles.size();

    auto* constants_dst = reinterpret_cast<gs::mat::GeneralPBR::MaterialConstants*>(
        static_cast<char*>(buffer->info.pMappedData) + resources.data_buffer_offset);
    *constants_dst = spec.constants;

    asset_group.material_instance_handles.push_back(
        loader::create_material_instance_handle_name(name, asset_group.material_instance_handles.size()));

    vkc::MaterialInstance instance
        = mat_metrough->write_material(graphics_context.core.device, spec.pass, resources, *descriptor_allocator);
    asset_managers.mat_manager.add_material_instance(asset_group.material_instance_handles.back(), std::move(instance));

    return asset_managers.mat_manager.get_material_instance(asset_group.material_instance_handles.back());
}
