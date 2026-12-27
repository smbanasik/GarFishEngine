#include <renderer/asset_generators/cube.hpp>

#include <renderer/mesh_geometry.hpp>
#include <renderer/tangents.hpp>

const std::array<generators::Cube::FaceInfo, 6> generators::Cube::default_face_info = {{
    {{1, 0, 0}, {0, 0, -1}, {0, 1, 0}},  // +x
    {{-1, 0, 0}, {0, 0, 1}, {0, 1, 0}},  // -x
    {{0, 1, 0}, {1, 0, 0}, {0, 0, -1}},  // +y
    {{0, -1, 0}, {1, 0, 0}, {0, 0, 1}},  // -y
    {{0, 0, 1}, {1, 0, 0}, {0, 1, 0}},   // +z
    {{0, 0, -1}, {-1, 0, 0}, {0, 1, 0}}, // -z
}};

generators::Cube generators::Cube::generate_cube(float edge_length) {

    Cube cube;
    const float half_length = edge_length * 0.5f;

    for (size_t face = 0; face < Cube::default_face_info.size(); face++) {
        const FaceInfo& f = default_face_info[face];
        const size_t base = face * 4;

        const glm::vec3 position_offsets[4] = {
            -f.x_dir - f.y_dir,
            f.x_dir - f.y_dir,
            f.x_dir + f.y_dir,
            -f.x_dir + f.y_dir,
        };

        for (size_t i = 0; i < 4; i++) {
            vkc::Vertex& vert = cube.verts[base + i];
            vert.position = (f.normal + position_offsets[i]) * half_length;
            vert.normal = f.normal;
            vert.uv_x = (i == 1 || i == 2) ? 1.0f : 0.0f;
            vert.uv_y = (i == 2 || i == 3) ? -1.0f : 0.0f;
            vert.color = {1, 1, 1, 1};
        }

        const uint32_t base_index = static_cast<uint32_t>(base);
        cube.indices[face * 6] = base_index;
        cube.indices[face * 6 + 1] = base_index + 1;
        cube.indices[face * 6 + 2] = base_index + 2;
        cube.indices[face * 6 + 3] = base_index + 2;
        cube.indices[face * 6 + 4] = base_index + 3;
        cube.indices[face * 6 + 5] = base_index;
    }
    return cube;
}

gs::MeshGeometry generators::Cube::to_mesh_geometry() const {

    gs::MeshGeometry mesh_geo;
    mesh_geo.indices.insert(mesh_geo.indices.begin(), this->indices.begin(), this->indices.end());
    mesh_geo.vertices.insert(mesh_geo.vertices.begin(), this->verts.begin(), this->verts.end());
    gs::compute_tangents(mesh_geo);
    return mesh_geo;
}
