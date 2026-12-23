#ifndef ASSET_GEN_SCENE_HPP
#define ASSET_GEN_SCENE_HPP

#include <aligar/scenes/scene.hpp>
#include <renderer/asset_loaders/asset_group.hpp>
#include <renderer/render_types.hpp>
#include <renderer/transform.hpp>

namespace generators {

// Generate a scene with one mesh node. Requires a completed asset group.
scenes::Scene generate_simple_scene(const loader::AssetGroup& asset_group, const gs::TransformInfo& transform_info,
                                    gs::MeshAsset* mesh_asset, const std::string& name);

} // namespace generators

#endif
