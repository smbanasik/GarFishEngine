/**
 * @file
 * @brief Related to loading gltf.
 */
#ifndef VKL_GLTF_HPP
#define VKL_GLTF_HPP

#include <filesystem>
#include <memory>
#include <optional>
#include <string>
#include <vector>

#include <vulkan/vulkan.h>

#include <fastgltf/core.hpp>
#include <fastgltf/glm_element_traits.hpp>
#include <fastgltf/tools.hpp>

#include <vulkan_high/asset_managers.hpp>
#include <vulkan_high/graphics_context.hpp>
#include <vulkan_high/render_types.hpp>
#include <vulkan_high/renderables/irenderable.hpp>
#include <vulkan_high/renderables/meshnode.hpp>
#include <vulkan_high/renderables/node.hpp>
#include <vulkan_low/descriptors/desc_allocgrow.hpp>
#include <vulkan_low/images.hpp>
#include <vulkan_low/types.hpp>

namespace gf {
class VkManager;
namespace vk_loader {

/**
 * @struct LoadedGLTF
 * @brief A GLTF scene.
 */
class LoadedGLTF : public vkh_render::IRenderable {
  public:
    std::unordered_map<std::string, std::shared_ptr<vkh_render::MeshAsset>> meshes;
    std::unordered_map<std::string, std::shared_ptr<vkh_render::Node>> nodes;
    std::unordered_map<std::string, vkl_res::AllocatedImage> images;
    std::unordered_map<std::string, std::shared_ptr<vkh_render::GLTFMaterial>> materials;

    std::vector<std::shared_ptr<vkh_render::Node>> top_nodes;
    std::vector<VkSampler> samplers;

    vkl_desc::DescriptorAllocatorGrowable descriptor_pool;
    vkl_res::AllocatedBuffer material_data_buffer;
    VkDevice device{};
    ~LoadedGLTF() { clear_all(); };

    virtual void draw(const glm::mat4& top_matrix, vkl::DrawContext& ctx);

  private:
    void clear_all();
};

std::optional<std::shared_ptr<LoadedGLTF>> load_gltf(gs::GraphicsContext& graphics_context,
                                                     gs::AssetManagers& asset_managers, std::string_view file_path);
VkFilter extract_filter(fastgltf::Filter filter);
VkSamplerMipmapMode extract_mipmap_mode(fastgltf::Filter filter);
std::optional<vkl_res::AllocatedImage> load_image(vkl_res::ImageBufferAllocator* allocator, fastgltf::Asset& asset,
                                                  fastgltf::Image& image);

} // namespace vk_loader
} // namespace gf
#endif
