// Spencer Banasik
// Created: 1/1/2025
// Last Modified: 1/1/2025
#include <window_input/wi_manager.hpp>

#include <cassert>

#define GLFW_INCLUDE_VULKAN
#include<GLFW/glfw3.h>

#include <vulkan_core/graphics_context/core.hpp>

wi::WIManager* wi::WIManager::loaded_glfw = nullptr;

wi::WIManager::WIManager() {
    assert(loaded_glfw == nullptr);
    loaded_glfw = this;
    
    if (!glfwInit()) {
        throw;
    }

    is_init = true;
}
wi::WIManager::~WIManager() {
    glfwTerminate();
}
wi::WIManager& wi::WIManager::get() {
    return *loaded_glfw;
}

wi::WInputContext wi::WIManager::create_window(wi::WindowType type, wi::Extent2D window_dims, std::string window_title, GLFWmonitor* monitor) {
    WInputContext context(type, window_dims, window_title, monitor);
    context.window.set_user_pointer(&context);
    return context;
}

void wi::WIManager::create_surface(WInputContext* gl_context, vkc::VKCore* vk_context) {
    glfwCreateWindowSurface(vk_context->instance, gl_context->window.window, NULL, &vk_context->surface);
}