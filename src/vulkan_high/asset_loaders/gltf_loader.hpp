#ifndef LOADER_GLTF_HPP
#define LOADER_GLTF_HPP

#include <memory>
#include <optional>

#include <fastgltf/core.hpp>
#include <fastgltf/glm_element_traits.hpp>
#include <fastgltf/tools.hpp>
#include <vulkan/vulkan.h>

#include <garfish/scenes/scene.hpp>
#include <vulkan_high/asset_managers.hpp>
#include <vulkan_high/graphics_context.hpp>
#include <vulkan_low/graphics_context/imgbuf_alloc.hpp>
#include <vulkan_low/resources/alloc_img.hpp>

namespace loader {
namespace gltf {

// TODO: as scenes become non owning we should return a scene directly.
std::optional<std::shared_ptr<scenes::Scene>> load_gltf(gs::GraphicsContext& graphics_context,
                                                        gs::AssetManagers& asset_managers,
                                                        const scenes::Scene::SceneInfo& scene_info);
VkFilter extract_filter(fastgltf::Filter filter);
VkSamplerMipmapMode extract_mipmap_mode(fastgltf::Filter filter);
std::optional<vkl_res::AllocatedImage> load_image(vkl_res::ImageBufferAllocator& allocator, fastgltf::Asset& asset,
                                                  fastgltf::Image& image);

} // namespace gltf
} // namespace loader
#endif
