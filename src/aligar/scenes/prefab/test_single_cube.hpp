#ifndef PREFAB_TEST_SINGLE_CUBE_HPP
#define PREFAB_TEST_SINGLE_CUBE_HPP

#include <string>

#include <aligar/scenes/scene.hpp>
#include <aligar/scenes/scene_manager.hpp>
#include <renderer/asset_generators/cube.hpp>
#include <renderer/asset_loaders/asset_group.hpp>
#include <renderer/core/graphics_context.hpp>
#include <renderer/managers/asset_managers.hpp>
#include <renderer/materials/mat_metrough.hpp>
#include <renderer/mesh_geometry.hpp>
#include <renderer/transform.hpp>
#include <vulkan_core/descriptors/desc_allocgrow.hpp>
#include <vulkan_core/resources/alloc_buf.hpp>

namespace scenes::prefab {

class TestSingleCube {
  public:
    void load_prefab(gs::GraphicsContext& graphics_context, gs::AssetManagers& asset_managers,
                     SceneManager& scene_manager);

    gs::MeshGeometry geometry{};
    gs::TransformInfo transform_container{};
    gs::TransformInfo transform_light{};
    gs::mat::GLTFMetallic_Roughness::MaterialSpec material{};
    std::string color_image_path = "assets/cube_color.png";
    std::string metallic_roughness_image_path = "assets/cube_metrough.png";
};
} // namespace scenes::prefab

#endif
