/**
 * @file
 * @brief Higher level resource managers.
 * @author Spencer Banasik
 */
#ifndef GF_RESOURCE_MANAGER_HPP
#define GF_RESOURCE_MANAGER_HPP
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

#include <vulkan_core/images.hpp>

// TODO: convert to destructible_manager and move creation functions into helpers

namespace gs {
class VkManager;

class ImageManager {
  public:
    ImageManager(vkc::ImageBufferAllocator& allocator) : textures(), allocator(&allocator) {}
    ImageManager(const ImageManager& other) = delete;
    ImageManager& operator=(const ImageManager& other) = delete;
    ~ImageManager() {};

    vkc::AllocatedImage* add_texture(const std::string& texture_name, const vkc::AllocatedImage& texture);
    vkc::AllocatedImage* add_texture_from_data(const std::string& texture_name, void* data, VkExtent3D size);
    vkc::AllocatedImage* add_texture_from_file(const std::string& texture_name, const std::string& file_path);
    vkc::AllocatedImage* get_texture(const std::string& texture_name);
    void delete_texture(const std::string& texture_name);

  private:
    vkc::ImageBufferAllocator* allocator;
    std::unordered_map<std::string, vkc::AllocatedImage> textures;
};
} // namespace gs
#endif