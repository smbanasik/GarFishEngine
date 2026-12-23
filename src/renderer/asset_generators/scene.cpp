#include "renderer/render_types.hpp"
#include <memory>
#include <renderer/asset_generators/scene.hpp>

#include <renderer/renderables/meshnode.hpp>

scenes::Scene generators::generate_simple_scene(const loader::AssetGroup& asset_group,
                                                const gs::TransformInfo& transform_info, gs::MeshAsset* mesh_asset,
                                                const std::string& name) {

    scenes::Scene new_scene;
    new_scene.scene_info.name = name;
    new_scene.scene_info.file_path = "\0";
    new_scene.assets = asset_group;
    new_scene.model_matrix = transform_info.to_matrix();

    std::shared_ptr<gs::MeshNode> node = std::make_shared<gs::MeshNode>();
    node->mesh = mesh_asset;
    node->local_transform = {1.f};
    node->refresh_transform(glm::mat4{1.f});
    new_scene.nodes["mesh_node"] = node;
    new_scene.top_nodes.push_back(node);

    return new_scene;
}
