#include "renderer/transform.hpp"
#include <aligar/scenes/prefab/test_single_cube.hpp>

#include <common/logger.hpp>
#include <renderer/asset_generators/cube.hpp>
#include <renderer/asset_generators/geometry.hpp>
#include <renderer/asset_generators/material.hpp>
#include <renderer/asset_generators/scene.hpp>
#include <renderer/asset_loaders/asset_group.hpp>
#include <renderer/materials/mat_metrough.hpp>
#include <renderer/render_types.hpp>
#include <vulkan/vulkan_core.h>
#include <vulkan_core/descriptors/desc_allocgrow.hpp>
#include <vulkan_core/images.hpp>
#include <vulkan_core/mat_types.hpp>
#include <vulkan_core/resources/alloc_buf.hpp>
#include <vulkan_core/resources/alloc_img.hpp>

void scenes::prefab::TestSingleCube::load_prefab(gs::GraphicsContext& graphics_context,
                                                 gs::AssetManagers& asset_managers, SceneManager& scene_manager) {

    this->geometry = generators::Cube::generate_cube().to_mesh_geometry();

    this->names[COLOR_CUBE_IDX] = "color_cube";
    this->names[ALBEDO_CUBE_IDX] = "albedo_cube";
    this->names[METROUGH_CUBE_IDX] = "metrough_cube";
    this->names[LIGHT_CUBE_IDX] = "light_cube";

    {
        gs::TransformInfo& transform = this->transforms[COLOR_CUBE_IDX];
        transform.position = {0.f, 0.f, -2.f};
        transform.scale = {2.f, 2.f, 2.f};
    }
    {
        gs::TransformInfo& transform = this->transforms[ALBEDO_CUBE_IDX];
        transform.position = {2.5f, 0.f, -2.f};
        transform.scale = {2.f, 2.f, 2.f};
    }
    {
        gs::TransformInfo& transform = this->transforms[METROUGH_CUBE_IDX];
        transform.position = {5.f, 0.f, -2.f};
        transform.scale = {2.f, 2.f, 2.f};
    }
    {
        gs::TransformInfo& transform = this->transforms[LIGHT_CUBE_IDX];
        transform.position = {3.f, 1.5f, 2.f};
        transform.scale = {1.f, 1.f, 1.f};
    }

    this->color_image_path = graphics_context.path_finder.get_file_path(this->color_image_path);
    this->metallic_roughness_image_path
        = graphics_context.path_finder.get_file_path(this->metallic_roughness_image_path);
    this->normal_image_path = graphics_context.path_finder.get_file_path(this->normal_image_path);

    for (auto& spec : this->material_specs) {
        spec.color_sampler = asset_managers.default_data.default_sampler_linear;
        spec.metal_rough_sampler = asset_managers.default_data.default_sampler_linear;
        spec.pass = vkc::MaterialPass::MainColor;
        spec.normal_sampler = asset_managers.default_data.default_sampler_linear;
    }

    constexpr glm::vec4 DEFAULT_COLOR_FACTOR = {1.f, 1.f, 1.f, 1.f};
    // x and y are metallic and roughness coefficients, respectively.
    constexpr glm::vec4 DEFAULT_METAL_ROUGH_FACTOR = {0.f, 1.f, 1.f, 1.f};
    constexpr glm::vec4 TEXTURED_METAL_ROUGH_FACTOR = {1.f, 1.f, 1.f, 1.f};

    {
        gs::mat::GeneralPBR::MaterialConstants constants;

        constants.color_factors = DEFAULT_COLOR_FACTOR;
        constants.metal_rough_factors = DEFAULT_METAL_ROUGH_FACTOR;
        this->material_specs[COLOR_CUBE_IDX].constants = constants;
    }
    {
        gs::mat::GeneralPBR::MaterialConstants constants;

        constants.color_factors = DEFAULT_COLOR_FACTOR;
        constants.metal_rough_factors = DEFAULT_METAL_ROUGH_FACTOR;
        this->material_specs[ALBEDO_CUBE_IDX].constants = constants;
    }
    {
        gs::mat::GeneralPBR::MaterialConstants constants;

        constants.color_factors = DEFAULT_COLOR_FACTOR;
        constants.metal_rough_factors = TEXTURED_METAL_ROUGH_FACTOR;
        this->material_specs[METROUGH_CUBE_IDX].constants = constants;
    }
    {
        gs::mat::GeneralPBR::MaterialConstants constants;

        constants.color_factors = DEFAULT_COLOR_FACTOR;
        constants.metal_rough_factors = DEFAULT_METAL_ROUGH_FACTOR;
        this->material_specs[LIGHT_CUBE_IDX].constants = constants;
    }

    for (size_t idx = 0; idx < NUM_CUBES; idx++) {
        loader::AssetGroup& asset_group = this->asset_groups[idx];
        std::string& name = this->names[idx];

        asset_group.descriptor_pool_handle = loader::create_descriptor_pool_handle_name(name);

        std::vector<vkc::desc::DescriptorAllocatorGrowable::PoolSizeRatio> sizes
            = {{VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 3},
               {VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER, 3},
               {VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, 1}};

        vkc::desc::DescriptorAllocatorGrowable scene_desc
            = vkc::desc::DescriptorAllocatorGrowable(graphics_context.core.device, 1, sizes);
        asset_managers.descriptor_pool_manager.add_item(asset_group.descriptor_pool_handle, std::move(scene_desc));

        asset_group.buffer_handle = loader::create_buffer_handle_name(name);
        vkc::AllocatedBuffer buffer = graphics_context.gpu_allocator.create_buffer(
            sizeof(gs::mat::GeneralPBR::MaterialConstants) * 1, VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,
            VMA_MEMORY_USAGE_CPU_TO_GPU);

        asset_managers.buffer_manager.add_item(asset_group.buffer_handle, std::move(buffer));
    }

    {
        size_t idx = COLOR_CUBE_IDX;
        this->load_images(graphics_context, asset_managers, idx, "", "", "");
    }
    {
        size_t idx = ALBEDO_CUBE_IDX;
        this->load_images(graphics_context, asset_managers, idx, this->color_image_path, "", "");
    }
    {
        size_t idx = METROUGH_CUBE_IDX;
        this->load_images(graphics_context, asset_managers, idx, this->color_image_path,
                          this->metallic_roughness_image_path, this->normal_image_path);
    }
    {
        size_t idx = LIGHT_CUBE_IDX;
        this->load_images(graphics_context, asset_managers, idx, "", "", "");
    }

    for (size_t idx = 0; idx < NUM_CUBES; idx++) {
        auto& spec = this->material_specs[idx];
        auto& asset_group = this->asset_groups[idx];
        auto& name = this->names[idx];

        vkc::MaterialInstance* material
            = generators::generate_pbr_instance(spec, graphics_context, asset_managers, asset_group, name, "pbr_mat");

        gs::MeshAsset* mesh = generators::generate_simple_mesh_asset(this->geometry, asset_group, graphics_context,
                                                                     asset_managers, name, material);

        scenes::Scene my_scene = generators::generate_simple_scene(asset_group, this->transforms[idx], mesh, name);

        scene_manager.add_scene(name, std::move(my_scene));
    }
}

void scenes::prefab::TestSingleCube::load_images(gs::GraphicsContext& graphics_context,
                                                 gs::AssetManagers& asset_managers, size_t idx,
                                                 const std::string& color_image_path,
                                                 const std::string& metrough_image_path,
                                                 const std::string& normal_image_path) {

    loader::AssetGroup& asset_group = this->asset_groups[idx];
    std::string& name = this->names[idx];

    asset_group.image_handles.push_back(loader::create_image_handle_name(name, 0));
    asset_group.image_handles.push_back(loader::create_image_handle_name(name, 1));
    asset_group.image_handles.push_back(loader::create_image_handle_name(name, 2));

    std::optional<vkc::AllocatedImage> color_img
        = vkc::img::load_image_from_path(&graphics_context.gpu_allocator, color_image_path, VK_FORMAT_R8G8B8A8_SRGB);

    if (color_img.has_value()) {
        asset_managers.image_manager.add_texture(asset_group.image_handles[0], std::move(color_img.value()));
        this->material_specs[idx].color_image = asset_managers.image_manager.get_texture(asset_group.image_handles[0]);
    } else {
        this->material_specs[idx].color_image = nullptr;
    }

    std::optional<vkc::AllocatedImage> metrough_img
        = vkc::img::load_image_from_path(&graphics_context.gpu_allocator, metrough_image_path);

    if (metrough_img.has_value()) {
        asset_managers.image_manager.add_texture(asset_group.image_handles[1], std::move(metrough_img.value()));
        this->material_specs[idx].metal_rough_image
            = asset_managers.image_manager.get_texture(asset_group.image_handles[1]);

    } else {
        this->material_specs[idx].metal_rough_image = nullptr;
    }

    std::optional<vkc::AllocatedImage> normal_img
        = vkc::img::load_image_from_path(&graphics_context.gpu_allocator, normal_image_path);

    if (normal_img.has_value()) {
        asset_managers.image_manager.add_texture(asset_group.image_handles[2], std::move(normal_img.value()));
        this->material_specs[idx].normal_image = asset_managers.image_manager.get_texture(asset_group.image_handles[2]);

    } else {
        this->material_specs[idx].normal_image = nullptr;
    }
}
