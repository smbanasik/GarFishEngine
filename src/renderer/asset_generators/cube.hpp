#ifndef GS_ASSET_GEN_CUBE_HPP
#define GS_ASSET_GEN_CUBE_HPP

#include <renderer/mesh_geometry.hpp>
#include <vulkan_core/types.hpp>

namespace generators {
struct Cube {
    std::array<vkc::Vertex, 24> verts;
    std::array<uint32_t, 36> indices;

    static Cube generate_cube(float edge_length = 1.0f);
    gs::MeshGeometry to_mesh_geometry() const;

    struct FaceInfo {
        glm::vec3 normal;
        glm::vec3 x_dir;
        glm::vec3 y_dir;
    };

    static const std::array<FaceInfo, 6> default_face_info;
};
} // namespace generators
#endif
