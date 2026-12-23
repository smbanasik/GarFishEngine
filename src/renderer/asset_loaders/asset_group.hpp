#ifndef LOADER_ASSET_GROUP_HPP
#define LOADER_ASSET_GROUP_HPP

#include <string>
#include <vector>

#include <renderer/managers/asset_managers.hpp>
#include <renderer/render_types.hpp>
#include <vulkan/vulkan_core.h>

namespace loader {
struct AssetGroup {

    std::vector<std::string> mesh_handles;
    std::vector<std::string> image_handles;
    std::vector<std::string> material_instance_handles;
    std::vector<VkSampler>
        samplers; // TODO: I'm just going to allow ownership over these for now. Should be in a manager
    std::string descriptor_pool_handle;
    std::string buffer_handle;
};

// TODO: functions below are temporary until handle generation with managers are in place

inline std::string create_descriptor_pool_handle_name(const std::string& scene_name) {
    return scene_name + "_descriptor_pool";
}

inline std::string create_buffer_handle_name(const std::string& scene_name) {
    return scene_name + "_material_data_buffer";
}

inline std::string create_mesh_handle_name(const std::string& scene_name, const size_t idx) {
    return scene_name + "_mesh_asset_" + std::to_string(idx);
}
inline std::string create_image_handle_name(const std::string& scene_name, const size_t idx) {
    return scene_name + "_image_" + std::to_string(idx);
}
inline std::string create_material_instance_handle_name(const std::string& scene_name, const size_t idx) {
    return scene_name + "_material_instance_" + std::to_string(idx);
}

// Destroys an asset group
inline void destroy_assets(gs::AssetManagers& asset_managers, AssetGroup& asset_group,
                           gs::GraphicsContext& graphics_context) {
    // TODO: we'll need to move this when we start doing asset streaming.
    vkDeviceWaitIdle(graphics_context.core.device);

    asset_managers.descriptor_pool_manager.delete_item(asset_group.descriptor_pool_handle);
    for (auto item : asset_group.mesh_handles) {
        asset_managers.mesh_manager.delete_item(item);
    }
    for (auto item : asset_group.image_handles) {
        asset_managers.image_manager.delete_texture(item);
    }
    for (auto item : asset_group.material_instance_handles) {
        asset_managers.mat_manager.delete_material_instance(item);
    }
    for (auto item : asset_group.samplers) {
        vkDestroySampler(graphics_context.core.device, item, nullptr);
    }
    asset_managers.buffer_manager.delete_item(asset_group.buffer_handle);
};

} // namespace loader
#endif
