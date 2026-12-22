#ifndef GS_ASSET_GEN_QUAD_HPP
#define GS_ASSET_GEN_QUAD_HPP

#include <renderer/mesh_geometry.hpp>
#include <vulkan_core/types.hpp>

namespace generators {

struct Quad {
    std::array<vkc::Vertex, 4> verts;
    std::array<uint32_t, 6> indices = {0, 1, 2, 2, 3, 0};

    static Quad generate_textured_quad(glm::vec4 vert_rect, glm::vec4 texture_rect);
    gs::MeshGeometry to_mesh_geometry() const;
};

} // namespace generators
#endif
