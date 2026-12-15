#ifndef SCENES_SCENE_HPP
#define SCENES_SCENE_HPP

#include <string>

#include <vulkan_high/asset_loaders/asset_group.hpp>
#include <vulkan_high/renderables/node.hpp>

namespace scenes {

class Scene {
  public:
    struct SceneInfo {
        std::string name;
        std::string file_path;
    };

    loader::AssetGroup assets;
    SceneInfo scene_info;
    std::unordered_map<std::string, std::shared_ptr<vkh_render::Node>> nodes;
    std::vector<std::shared_ptr<vkh_render::Node>> top_nodes;

    void draw(const glm::mat4& top_matrix, vkl::DrawContext& ctx) {
        for (auto& n : top_nodes) {
            n->draw(top_matrix, ctx);
        }
    }
};

}; // namespace scenes

#endif