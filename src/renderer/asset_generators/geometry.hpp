#ifndef ASSET_GEN_GEOMETRY_HPP
#define ASSET_GEN_GEOMETRY_HPP

#include <string>

#include <renderer/asset_loaders/asset_group.hpp>
#include <renderer/core/graphics_context.hpp>
#include <renderer/managers/asset_managers.hpp>
#include <renderer/mesh_geometry.hpp>
#include <renderer/render_types.hpp>
#include <vulkan_core/mat_types.hpp>
#include <vulkan_core/types.hpp>

namespace generators {

vkc::Bounds compute_bounds(const gs::MeshGeometry& geometry);

// Generate a mesh asset with one surface.
gs::MeshAsset* generate_simple_mesh_asset(const gs::MeshGeometry& geometry, loader::AssetGroup& asset_group,
                                          gs::GraphicsContext& graphics_context, gs::AssetManagers& asset_managers,
                                          const std::string& name, vkc::MaterialInstance* mat_instance);

} // namespace generators
#endif
