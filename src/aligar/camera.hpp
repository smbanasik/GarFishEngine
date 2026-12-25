#ifndef GF_CAMERA_HPP
#define GF_CAMERA_HPP

#include <glm/mat4x4.hpp>
#include <glm/vec3.hpp>

namespace wi {
class WInputContext;
struct Key;
} // namespace wi

namespace ag {

/**
 * @struct Camera
 * @brief Temporary structure to handle camera.
 */
class Camera {
  public:
    // TODO: these should be member variables, but I may need to update wi_keys to accomodate for member functions.
    // Unsure.
    static glm::vec3 velocity;
    static glm::vec3 position;
    static float pitch;
    static float yaw;
    static bool mouse_enabled;

    glm::mat4 get_view_matrix();
    glm::mat4 get_rotation_matrix();
    glm::vec3 get_position();

    static void glfw_camera_callback(wi::WInputContext* context, wi::Key* key);
    static void glfw_camera_mouse(wi::WInputContext* context);
    static void mouse_swap(wi::WInputContext* context, wi::Key* key);

    void update();
};
} // namespace ag
#endif
