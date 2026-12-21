// Spencer Banasik
// Created: 12/14/2024
// Last Modified: 1/6/2025
#include <garfish/engine.hpp>

#include <cassert>
#include <chrono>
#include <cmath>
#include <iostream>
#include <stdint.h>
#include <thread>

#define GLFW_INCLUDE_VULKAN
#include <GLFW/glfw3.h>
#include <VkBootstrap.h>
#include <tracy/Tracy.hpp>
#include <vulkan/vulkan.h>

#include <common/logger.hpp>
#include <common/paths.hpp>
#include <vulkan_high/debug_ui.hpp>
#include <vulkan_low/images.hpp>
#include <vulkan_low/initializers.hpp>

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

gf::Engine* gf::Engine::loaded_engine = nullptr;

gf::Engine::Engine()
    : logger(), path_finder(com::PathFinder::executable_dir()), wi_manager(),
      wi_context(wi_manager.create_window(gf::wi::WindowType::WINDOWED, window_dims, title)),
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
            this->graphics_system.set_should_render(false);
        else
            this->graphics_system.set_should_render(true);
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

    if (graphics_system.is_initialized()) {
        graphics_system.set_should_render(true);
        // TODO: load structure scene.
        // Hm. How does the debug_ui modify this?
    }
}

gf::Engine::~Engine() {
    // I love RAII.
}

gf::Engine& gf::Engine::get() {
    return *loaded_engine;
}

void gf::Engine::run() {

    while (should_kill_game == false) {

        auto start = std::chrono::system_clock::now();

        glfwPollEvents();
        should_kill_game = wi_context.window.should_window_close();

        // TODO: should graphics system own this, or should the engine?
        if (graphics_system.get_should_render() == false) {
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
            continue;
        }

        // TODO: imgui setup frame should be here. Frontend needs to live in Engine.

        // TODO: update scenes here, scene manager should provide this?

        // TODO: need to submit a list of scenes to draw, alongside gpu scene data.
        // TODO: graphics system needs render settings, put render_scale there, and if we should even render the
        // debug_ui.
        graphics_system.draw_step(wi_context.window.get_window_dims());
    }
}
