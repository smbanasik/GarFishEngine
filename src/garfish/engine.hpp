/**
 * @file
 * @brief Main engine header file.
 * @author Spencer Banasik
 * @details This file holds the main engine class.
 */
#ifndef GF_ENGINE_HPP
#define GF_ENGINE_HPP

#include <stdint.h>
#include <string>

#include <common/logger.hpp>
#include <garfish/scenes/scene_manager.hpp>
#include <vulkan_high/graphics_system.hpp>
#include <window_input/wi_manager.hpp>

namespace gf {

/**
 * @class Engine
 * @brief The main engine class.
 * @author Spencer Banasik
 */
class Engine {
  public:
    Engine();
    ~Engine();

    /**
     * @brief Main loop of engine.
     */
    void run();

    /**
     * @brief Get the singleton.
     * @returns A reference to the singleton.
     */
    static Engine& get();

    /**
     * @brief Return the current frame in use.
     * @returns The current frame.
     */
    vkl_frames::Frame& get_current_frame() { return graphics_system.get_current_frame(); }

    /**
     * @brief Get frame number.
     * @returns The frame number.
     */
    uint64_t get_frame() { return graphics_system.get_frame_number(); }

    /**
     * @brief Get the glfw context with this engine.
     * @returns The glfw context.
     */
    wi::WInputContext* get_glfw_context() { return &wi_context; }

    bool should_render = true;
    // Do not declare these below contexts!
    wi::Extent2D window_dims = {1700, 900};
    std::string title = "Aligar Engine";

  private:
    com::Logger logger;
    com::PathFinder path_finder; // TODO: need to make configurable once we get config reading.

    // ------------------
    // This declaration order cannot be changed
    wi::WIManager wi_manager;
    wi::WInputContext wi_context;
    gs::GraphicsSystem graphics_system;
    scenes::SceneManager scene_system;
    // ------------------

    // TODO: scene manager

    bool should_kill_game = false;

    static Engine* loaded_engine;
    Engine(const Engine& other) = delete;
    Engine& operator=(const Engine& other) = delete;
};
} // namespace gf
#endif
