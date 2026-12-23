#include <aligar/scenes/scene_loader.hpp>

#include <renderer/asset_loaders/asset_group.hpp>
#include <renderer/asset_loaders/gltf_loader.hpp>
#include <vulkan/vulkan_core.h>

scenes::Scene scenes::SceneLoader::load_scene(const Scene::SceneInfo& info) {

    // TODO: as we get more asset loaders, we'll need to parse the file type.
    //  For now though, trust that everything we want to load into a scene will be glb.
    return **loader::gltf::load_gltf(*graphics_context, *assets_handle, info);
}
void scenes::SceneLoader::unload_scene(Scene& destroyed) {
    vkDeviceWaitIdle(graphics_context->core.device);
    loader::destroy_assets(*assets_handle, destroyed.assets, *graphics_context);
}
