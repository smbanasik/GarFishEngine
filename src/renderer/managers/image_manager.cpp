// Spencer Banasik
// Created: 1/14/2025
#include <renderer/managers/image_manager.hpp>

#include <vulkan_core/graphics_context/imgbuf_alloc.hpp>

vkc::AllocatedImage* gs::ImageManager::add_texture(const std::string& texture_name,
                                                        vkc::AllocatedImage&& texture) {
    textures[texture_name] = std::move(texture);
    return &textures.at(texture_name);
}
vkc::AllocatedImage* gs::ImageManager::add_texture_from_data(const std::string& texture_name, void* data,
                                                                  VkExtent3D size) {
    textures[texture_name]
        = allocator->create_image(data, size, VK_FORMAT_R8G8B8A8_UNORM, VK_IMAGE_USAGE_SAMPLED_BIT, false);
    return &textures.at(texture_name);
}
vkc::AllocatedImage* gs::ImageManager::add_texture_from_file(const std::string& texture_name,
                                                                  const std::string& file_path) {
    textures[texture_name] = vkc::img::load_image_from_path(allocator, file_path).value();
    return &textures.at(texture_name);
}
vkc::AllocatedImage* gs::ImageManager::get_texture(const std::string& texture_name) {
    return &textures.at(texture_name);
}

void gs::ImageManager::delete_texture(const std::string& texture_name) {
    textures.erase(texture_name);
}