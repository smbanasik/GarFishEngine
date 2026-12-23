#ifndef GS_TRANSFORM_HPP
#define GS_TRANSFORM_HPP

#include <glm/mat4x4.hpp>
#include <glm/vec3.hpp>

namespace gs {

struct TransformInfo {
    glm::vec3 position = {0, 0, 0};
    glm::vec3 scale = {1, 1, 1};
    glm::vec3 rotation_degrees = {0, 0, 0};

    glm::mat4 to_matrix() const;
};

} // namespace gs
#endif
