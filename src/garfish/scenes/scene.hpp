#ifndef SCENES_SCENE_HPP
#define SCENES_SCENE_HPP

#include "glm/ext/matrix_transform.hpp"
#include <string>

#include <glm/mat4x4.hpp>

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
    glm::mat4 model_matrix{1.f}; // Translate scene from local space to world space
    std::unordered_map<std::string, std::shared_ptr<vkh_render::Node>> nodes;
    std::vector<std::shared_ptr<vkh_render::Node>> top_nodes;

    void draw(const glm::mat4& top_matrix, vkl::DrawContext& ctx) {
        glm::mat4 parent_matrix = top_matrix * model_matrix;
        for (auto& n : top_nodes) {
            n->draw(parent_matrix, ctx);
        }
    }

    void translate(const glm::vec3& transform) { model_matrix = glm::translate(model_matrix, transform); }
    void rotate(const float degrees, const glm::vec3& rotation_axis) {
        model_matrix = glm::rotate(model_matrix, glm::radians(degrees), rotation_axis);
    }
    void scale(const glm::vec3& transform) { model_matrix = glm::scale(model_matrix, transform); }
};

}; // namespace scenes

#endif
