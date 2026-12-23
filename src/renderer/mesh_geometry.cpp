#include <renderer/mesh_geometry.hpp>

#include <algorithm>
#include <iterator>

void gs::append_geometry(MeshGeometry& dst, const MeshGeometry& src) {
    size_t size = dst.vertices.size();
    std::transform(src.indices.begin(), src.indices.end(), std::back_inserter(dst.indices),
                   [size](size_t x) { return x + size; });
    dst.vertices.insert(dst.vertices.end(), src.vertices.begin(), src.vertices.end());
}

gs::MeshGeometry gs::concatenate_geometry(std::span<const gs::MeshGeometry> parts) {
    MeshGeometry full;
    for (auto p : parts) {
        append_geometry(full, p);
    }
    return full;
}
