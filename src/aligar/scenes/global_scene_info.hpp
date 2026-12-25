#ifndef SCENES_GLOBAL_SCENE_INFO_HPP
#define SCENES_GLOBAL_SCENE_INFO_HPP

#include <glm/mat4x4.hpp>
#include <glm/vec4.hpp>

namespace scenes {
struct GlobalSceneInfo {

    /**
     * @brief View matrix for camera
     */
    glm::mat4 view;
    /**
     * @brief Projection matrix for camera
     */
    glm::mat4 proj;
    glm::mat4 viewproj;
    glm::vec4 ambient_color;
    glm::vec4 sunlight_direction;
    glm::vec4 sunlight_color;
    glm::vec4 camera_pos;
    glm::vec4 fog_color;
    float fog_density;
};
} // namespace scenes
#endif
