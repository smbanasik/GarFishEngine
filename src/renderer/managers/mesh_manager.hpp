#ifndef VKH_MESH_MANAGER_HPP
#define VKH_MESH_MANAGER_HPP

#include <string>
#include <unordered_map>

#include <renderer/render_types.hpp>

namespace gs {
class MeshManager {
  public:
    MeshManager() {};
    ~MeshManager() {};
    MeshManager(const MeshManager& other) = delete;
    MeshManager& operator=(const MeshManager& other) = delete;

    void add_mesh(gs::MeshAsset&& mesh) {
        gs::MeshAsset* slot = &meshes[mesh.name];
        *slot = std::move(mesh);
    }
    gs::MeshAsset* get_mesh(const std::string& name) { return &meshes[name]; }
    void delete_mesh(const std::string& name) { meshes.erase(name); }

  private:
    std::unordered_map<std::string, gs::MeshAsset> meshes;
};

} // namespace gs
#endif