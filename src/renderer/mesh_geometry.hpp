#ifndef GS_MESH_GEOMETRY_HPP
#define GS_MESH_GEOMETRY_HPP

#include <stdint.h>
#include <vector>
#include <vulkan_core/types.hpp>

namespace gs {
struct MeshGeometry {

    std::vector<vkc::Vertex> vertices;
    std::vector<uint32_t> indices;
};

void append_geometry(MeshGeometry& dst, const MeshGeometry& src);

MeshGeometry concatenate_geometry(std::span<const MeshGeometry> parts);
} // namespace gs

#endif
