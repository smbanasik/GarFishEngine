#include <aligar/scenes/prefab/test_single_cube.hpp>

#include <common/logger.hpp>
#include <renderer/asset_generators/cube.hpp>
#include <renderer/asset_generators/geometry.hpp>
#include <renderer/asset_generators/material.hpp>
#include <renderer/asset_generators/scene.hpp>
#include <renderer/asset_loaders/asset_group.hpp>
#include <renderer/materials/mat_metrough.hpp>
#include <renderer/render_types.hpp>
#include <vulkan_core/descriptors/desc_allocgrow.hpp>
#include <vulkan_core/images.hpp>
#include <vulkan_core/mat_types.hpp>
#include <vulkan_core/resources/alloc_buf.hpp>
#include <vulkan_core/resources/alloc_img.hpp>

void scenes::prefab::TestSingleCube::load_prefab(gs::GraphicsContext& graphics_context,
                                                 gs::AssetManagers& asset_managers, SceneManager& scene_manager) {

    this->geometry = generators::Cube::generate_cube().to_mesh_geometry();
    this->transform_container.position = {0.f, 0.f, -2.f};
    this->transform_container.scale = {2.f, 2.f, 2.f};

    this->transform_light.position = {0.f, 0.f, 3.f};

    this->material.color_sampler = asset_managers.default_data.default_sampler_linear;
    this->material.metal_rough_sampler = asset_managers.default_data.default_sampler_linear;
    this->color_image_path = graphics_context.path_finder.get_file_path(this->color_image_path);
    this->metallic_roughness_image_path
        = graphics_context.path_finder.get_file_path(this->metallic_roughness_image_path);

    this->material.pass = vkc::MaterialPass::MainColor;

    gs::mat::GLTFMetallic_Roughness::MaterialConstants constants;

    constants.color_factors = {1, 1, 0, 1};
    constants.metal_rough_factors = {0, 0.5f, 0, 0};
    this->material.constants = constants;

    loader::AssetGroup asset_group;
    std::string name = "first_test_cube";

    asset_group.image_handles.push_back(loader::create_image_handle_name(name, 0));
    asset_group.image_handles.push_back(loader::create_image_handle_name(name, 1));

    std::optional<vkc::AllocatedImage> color_img
        = vkc::img::load_image_from_path(&graphics_context.gpu_allocator, this->color_image_path);

    if (color_img.has_value()) {
        asset_managers.image_manager.add_texture(asset_group.image_handles[0], std::move(color_img.value()));
        this->material.color_image = asset_managers.image_manager.get_texture(asset_group.image_handles[0]);
    } else {
        this->material.color_image = nullptr;
    }

    std::optional<vkc::AllocatedImage> metrough_img
        = vkc::img::load_image_from_path(&graphics_context.gpu_allocator, this->metallic_roughness_image_path);

    if (metrough_img.has_value()) {
        asset_managers.image_manager.add_texture(asset_group.image_handles[1], std::move(metrough_img.value()));
        this->material.metal_rough_image = asset_managers.image_manager.get_texture(asset_group.image_handles[1]);

    } else {
        this->material.metal_rough_image = nullptr;
    }

    asset_group.descriptor_pool_handle = loader::create_descriptor_pool_handle_name(name);

    std::vector<vkc::desc::DescriptorAllocatorGrowable::PoolSizeRatio> sizes
        = {{VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 3},
           {VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER, 3},
           {VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, 1}};

    vkc::desc::DescriptorAllocatorGrowable scene_desc
        = vkc::desc::DescriptorAllocatorGrowable(graphics_context.core.device, 1, sizes);
    asset_managers.descriptor_pool_manager.add_item(asset_group.descriptor_pool_handle, std::move(scene_desc));

    asset_group.buffer_handle = loader::create_buffer_handle_name(name);
    vkc::AllocatedBuffer buffer
        = graphics_context.gpu_allocator.create_buffer(sizeof(gs::mat::GLTFMetallic_Roughness::MaterialConstants) * 1,
                                                       VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT, VMA_MEMORY_USAGE_CPU_TO_GPU);

    asset_managers.buffer_manager.add_item(asset_group.buffer_handle, std::move(buffer));

    vkc::MaterialInstance* material = generators::generate_matrough_instance(
        this->material, graphics_context, asset_managers, asset_group, name, "metal_mat");

    gs::MeshAsset* mesh = generators::generate_simple_mesh_asset(this->geometry, asset_group, graphics_context,
                                                                 asset_managers, name, material);

    gs::MeshAsset* mesh_light = generators::generate_simple_mesh_asset(this->geometry, asset_group, graphics_context,
                                                                       asset_managers, name, material);

    scenes::Scene my_scene = generators::generate_simple_scene(asset_group, this->transform_container, mesh, name);

    scenes::Scene light_scene
        = generators::generate_simple_scene(asset_group, this->transform_light, mesh, "light_cube");

    scene_manager.add_scene(name, std::move(my_scene));
    scene_manager.add_scene("light_cube", std::move(light_scene));
}
