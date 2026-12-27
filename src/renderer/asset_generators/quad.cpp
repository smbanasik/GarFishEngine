#include <renderer/asset_generators/quad.hpp>

#include <renderer/mesh_geometry.hpp>
#include <renderer/tangents.hpp>

generators::Quad generators::Quad::generate_textured_quad(glm::vec4 vert_rect, glm::vec4 texture_rect) {

    Quad quad;

    for (auto& vert : quad.verts) {
        vert.normal = {0, 0, 1};
        vert.color = {1, 1, 1, 1};
    }

    quad.verts[0].position = {vert_rect.x, vert_rect.y, 0};
    quad.verts[1].position = {vert_rect.x + vert_rect.z, vert_rect.y, 0};
    quad.verts[2].position = {vert_rect.x + vert_rect.z, vert_rect.y + vert_rect.w, 0};
    quad.verts[3].position = {vert_rect.x, vert_rect.y + vert_rect.w, 0};

    quad.verts[0].uv_x = texture_rect.x;
    quad.verts[1].uv_x = texture_rect.x + texture_rect.z;
    quad.verts[2].uv_x = texture_rect.x + texture_rect.z;
    quad.verts[3].uv_x = texture_rect.x;

    quad.verts[0].uv_y = texture_rect.y;
    quad.verts[1].uv_y = texture_rect.y;
    quad.verts[2].uv_y = texture_rect.y + texture_rect.w;
    quad.verts[3].uv_y = texture_rect.y + texture_rect.w;
    return quad;
}

gs::MeshGeometry generators::Quad::to_mesh_geometry() const {
    gs::MeshGeometry mesh_geo;
    mesh_geo.indices.insert(mesh_geo.indices.begin(), this->indices.begin(), this->indices.end());
    mesh_geo.vertices.insert(mesh_geo.vertices.begin(), this->verts.begin(), this->verts.end());
    gs::compute_tangents(mesh_geo);
    return mesh_geo;
}
