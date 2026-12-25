#include <aligar/scenes/scene_manager.hpp>

#include <glm/ext/matrix_clip_space.hpp>
#include <glm/ext/matrix_transform.hpp>
#include <glm/glm.hpp>

#include <common/logger.hpp>
#include <window_input/wi_types.hpp>

void scenes::SceneManager::update_scenes(wi::Extent2D dims, ag::Camera& camera) {

    global_scene_info.view = camera.get_view_matrix();
    global_scene_info.proj = glm::perspective(
        glm::radians(70.f), static_cast<float>(dims.width) / static_cast<float>(dims.height), 10000.f, 0.1f);
    global_scene_info.proj[1][1] *= -1;
    global_scene_info.viewproj = global_scene_info.proj * global_scene_info.view;

    global_scene_info.ambient_color = glm::vec4(.1f);
    global_scene_info.sunlight_color = glm::vec4(1.f);
    global_scene_info.sunlight_direction = glm::vec4(0.f, 0.5f, 1.f, 1.f);

    global_scene_info.camera_pos = glm::vec4(camera.get_position(), 1.f);
}

void scenes::SceneManager::draw_scenes(vkc::DrawContext& draw_cxt) {

    for (auto& scene : scene_list) {
        scene.second.draw(glm::mat4{1.f}, draw_cxt);
    }
}

void scenes::SceneManager::fill_scene_info(vkc::GPUSceneData& gpu_scene_data) {
    gpu_scene_data.ambient_color = global_scene_info.ambient_color;
    gpu_scene_data.sunlight_color = global_scene_info.sunlight_color;
    gpu_scene_data.sunlight_direction = global_scene_info.sunlight_direction;
    gpu_scene_data.proj = global_scene_info.proj;
    gpu_scene_data.view = global_scene_info.view;
    gpu_scene_data.viewproj = global_scene_info.viewproj;
    gpu_scene_data.camera_pos = global_scene_info.camera_pos;
}
