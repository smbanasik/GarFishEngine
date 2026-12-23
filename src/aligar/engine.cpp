// Spencer Banasik
// Created: 12/14/2024
// Last Modified: 1/6/2025
#include "aligar/scenes/prefab/test_single_cube.hpp"
#include <aligar/engine.hpp>

#include <cassert>
#include <chrono>
#include <cmath>
#include <thread>

#define GLFW_INCLUDE_VULKAN
#include <GLFW/glfw3.h>
#include <VkBootstrap.h>
#include <tracy/Tracy.hpp>
#include <vulkan/vulkan.h>

#include <aligar/scenes/prefab/prefabs.hpp>
#include <common/logger.hpp>
#include <common/paths.hpp>
#include <renderer/debug_ui.hpp>
#include <vulkan_core/images.hpp>
#include <vulkan_core/initializers.hpp>

// TEMPORARY
#include <vulkan/vk_enum_string_helper.h>
#define VK_CHECK(x)                                                                                                    \
    do {                                                                                                               \
        VkResult err = x;                                                                                              \
        if (err) {                                                                                                     \
            std::cout << "Detected Vulkan error: " << string_VkResult(err) << "\n";                                    \
            abort();                                                                                                   \
        }                                                                                                              \
    } while (0)

ag::Engine* ag::Engine::loaded_engine = nullptr;

ag::Engine::Engine()
    : logger(), path_finder(com::PathFinder::executable_dir()), wi_manager(),
      wi_context(wi_manager.create_window(wi::WindowType::WINDOWED, window_dims, title)),
      graphics_system(path_finder, wi_manager, wi_context),
      scene_system(&graphics_system.graphics_context, &graphics_system.asset_managers) {

    assert(loaded_engine == nullptr);
    loaded_engine = this;

    wi_context.window.set_callback_window_resize([this](wi::WInputContext* context) {
        this->graphics_system.request_window_resize();
        wi::Extent2D dims = context->window.get_window_dims();
        this->window_dims.height = dims.height;
        this->window_dims.width = dims.width;

        if (dims.height == 0 || dims.width == 0)
            this->graphics_system.set_can_render(false);
        else
            this->graphics_system.set_can_render(true);
    });

    // TODO: input setup function
    wi_context.key.set_key_mapping(GLFW_KEY_W, Camera::glfw_camera_callback);
    wi_context.key.set_key_mapping(GLFW_KEY_S, Camera::glfw_camera_callback);
    wi_context.key.set_key_mapping(GLFW_KEY_A, Camera::glfw_camera_callback);
    wi_context.key.set_key_mapping(GLFW_KEY_D, Camera::glfw_camera_callback);
    wi_context.key.set_key_mapping(GLFW_KEY_LEFT_ALT, Camera::mouse_swap);

    wi_context.mouse.disable_cursor();
    wi_context.mouse.enable_raw_mouse();
    wi_context.mouse.set_callback_mouse_movement(Camera::glfw_camera_mouse);

    camera.position = glm::vec3(0.f, 0.f, 1.f);

    if (!graphics_system.is_initialized()) {
        logger.error("CRITICAL: GRAPHICS SYSTEM IS NOT INITIALIZED");
        return;
    }

    graphics_system.set_can_render(true);
    debug_ui::init_imgui(graphics_system.graphics_context, graphics_system.renderer,
                         wi_manager.get_window(&wi_context));
    std::string structurePath = path_finder.get_file_path("assets/structure.glb").string();
    // scene_system.create_scene("structure", {"structure", structurePath});
    scenes::prefab::TestSingleCube single_cube;
    single_cube.load_prefab(graphics_system.graphics_context, graphics_system.asset_managers, scene_system);
}

ag::Engine::~Engine() {
    // I love RAII.
}

ag::Engine& ag::Engine::get() {
    return *loaded_engine;
}

void ag::Engine::run() {

    while (should_kill_game == false) {

        glfwPollEvents();
        should_kill_game = wi_context.window.should_window_close();
        camera.update();
        if (graphics_system.get_can_render() == false) {
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
            continue;
        }

        scene_system.update_scenes(wi_context.window.get_window_dims(), camera);
        graphics_system.clear_draw_context();
        scene_system.draw_scenes(graphics_system.render_frame_context.draw_context);
        scene_system.fill_scene_info(graphics_system.render_frame_context.gpu_scene_data);
        graphics_system.draw_step(wi_context.window.get_window_dims());
    }
}
