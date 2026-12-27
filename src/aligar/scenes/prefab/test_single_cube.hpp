#ifndef PREFAB_TEST_SINGLE_CUBE_HPP
#define PREFAB_TEST_SINGLE_CUBE_HPP

#include <array>
#include <string>

#include <aligar/scenes/scene.hpp>
#include <aligar/scenes/scene_manager.hpp>
#include <renderer/asset_generators/cube.hpp>
#include <renderer/asset_loaders/asset_group.hpp>
#include <renderer/core/graphics_context.hpp>
#include <renderer/managers/asset_managers.hpp>
#include <renderer/materials/mat_pbr.hpp>
#include <renderer/mesh_geometry.hpp>
#include <renderer/transform.hpp>
#include <vulkan_core/descriptors/desc_allocgrow.hpp>
#include <vulkan_core/resources/alloc_buf.hpp>

namespace scenes::prefab {

class TestSingleCube {
  public:
    void load_prefab(gs::GraphicsContext& graphics_context, gs::AssetManagers& asset_managers,
                     SceneManager& scene_manager);

    static constexpr size_t COLOR_CUBE_IDX = 0;
    static constexpr size_t ALBEDO_CUBE_IDX = 1;
    static constexpr size_t METROUGH_CUBE_IDX = 2;
    static constexpr size_t LIGHT_CUBE_IDX = 3;

    static constexpr size_t NUM_CUBES = 4;

    gs::MeshGeometry geometry{};
    std::array<gs::TransformInfo, NUM_CUBES> transforms{};
    std::array<gs::mat::GeneralPBR::MaterialSpec, NUM_CUBES> material_specs;
    std::array<std::string, NUM_CUBES> names;
    std::array<loader::AssetGroup, NUM_CUBES> asset_groups;

    std::string color_image_path = "assets/cube_color.png";
    std::string metallic_roughness_image_path = "assets/cube_metallic.png";
    std::string normal_image_path = "assets/cube_normal.png";

  private:
    void load_images(gs::GraphicsContext& graphics_context, gs::AssetManagers& asset_managers, size_t idx,
                     const std::string& color_image_path, const std::string& metrough_image_path,
                     const std::string& normal_image_path);
};
} // namespace scenes::prefab

#endif
