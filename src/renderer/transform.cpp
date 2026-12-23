#include <renderer/transform.hpp>

#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/quaternion.hpp>
#include <glm/gtx/transform.hpp>

glm::mat4 gs::TransformInfo::to_matrix() const {

    glm::mat4 tm = glm::translate(glm::mat4(1.f), position);
    glm::mat4 rm = glm::toMat4(glm::quat(glm::radians(rotation_degrees)));
    glm::mat4 sm = glm::scale(glm::mat4(1.f), scale);

    return tm * rm * sm;
}
