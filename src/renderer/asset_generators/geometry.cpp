#include <renderer/asset_generators/geometry.hpp>

#include <renderer/asset_loaders/asset_group.hpp>
#include <renderer/mesh_upload.hpp>
#include <renderer/render_types.hpp>
#include <vulkan_core/types.hpp>

vkc::Bounds generators::compute_bounds(const gs::MeshGeometry& geometry) {

    glm::vec3 minp = geometry.vertices[0].position;
    glm::vec3 maxp = minp;
    for (const auto& v : geometry.vertices) {
        minp = glm::min(minp, v.position);
        maxp = glm::max(maxp, v.position);
    }
    vkc::Bounds bounds;
    bounds.origin = (maxp + minp) * 0.5f;
    bounds.extents = (maxp - minp) * 0.5f;
    bounds.sphereRadius = glm::length(bounds.extents);
    return bounds;
}

gs::MeshAsset* generators::generate_simple_mesh_asset(const gs::MeshGeometry& geometry, loader::AssetGroup& asset_group,
                                                      gs::GraphicsContext& graphics_context,
                                                      gs::AssetManagers& asset_managers, const std::string& name,
                                                      vkc::MaterialInstance* mat_instance) {

    asset_group.mesh_handles.push_back(loader::create_mesh_handle_name(name, asset_group.mesh_handles.size()));

    vkc::GPUMeshBuffers buffers = gs::upload_mesh(graphics_context, geometry.indices, geometry.vertices);

    gs::GeoSurface surface;
    surface.count = geometry.indices.size();
    surface.start_idx = 0;
    surface.bounds = compute_bounds(geometry);
    surface.material = mat_instance;

    gs::MeshAsset new_mesh;
    new_mesh.mesh_buffers = buffers;
    new_mesh.name = asset_group.mesh_handles.back();
    new_mesh.surfaces.push_back(surface);

    return asset_managers.mesh_manager.add_item(new_mesh.name, std::move(new_mesh));
}
