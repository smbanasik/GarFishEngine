#ifndef ASSET_GEN_MATERIAL_HPP
#define ASSET_GEN_MATERIAL_HPP

#include <renderer/asset_loaders/asset_group.hpp>
#include <renderer/core/graphics_context.hpp>
#include <renderer/managers/asset_managers.hpp>
#include <renderer/materials/mat_metrough.hpp>
#include <renderer/materials/mat_pbr.hpp>
#include <vulkan_core/mat_types.hpp>

namespace generators {

// Preconditions: requires descriptor allocator and buffer to have been created.
vkc::MaterialInstance* generate_matrough_instance(const gs::mat::GLTFMetallic_Roughness::MaterialSpec& spec,
                                                  gs::GraphicsContext& graphics_context,
                                                  gs::AssetManagers& asset_managers, loader::AssetGroup& asset_group,
                                                  const std::string& name, const std::string& material_name);

vkc::MaterialInstance* generate_pbr_instance(const gs::mat::GeneralPBR::MaterialSpec& spec,
                                             gs::GraphicsContext& graphics_context, gs::AssetManagers& asset_managers,
                                             loader::AssetGroup& asset_group, const std::string& name,
                                             const std::string& material_name);

} // namespace generators

#endif
