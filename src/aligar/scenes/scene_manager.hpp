#ifndef SCENES_SCENE_MANAGER_HPP
#define SCENES_SCENE_MANAGER_HPP

#include <string>
#include <unordered_map>

#include <aligar/camera.hpp>
#include <aligar/scenes/global_scene_info.hpp>
#include <aligar/scenes/scene.hpp>
#include <aligar/scenes/scene_loader.hpp>
#include <vulkan_core/shader_types.hpp>
#include <vulkan_core/types.hpp>
#include <window_input/wi_types.hpp>

namespace gs {
struct GraphicsContext;
struct AssetManagers;
} // namespace gs

namespace scenes {
class SceneManager {
  public:
    SceneManager(gs::GraphicsContext* graphics_context, gs::AssetManagers* asset_managers)
        : scene_loader(asset_managers, graphics_context), global_scene_info({}) {}
    ~SceneManager() {
        for (auto it : scene_list) {
            scene_loader.unload_scene(it.second);
        }
    }
    SceneManager(SceneManager& other) = delete;
    SceneManager operator=(SceneManager& other) = delete;

    Scene* get_scene(const std::string& name) { return &scene_list[name]; }
    Scene* add_scene(const std::string& name, Scene&& scene) {
        scene_list[name] = std::move(scene);
        return &scene_list[name];
    };
    Scene* create_scene(const std::string& name, const Scene::SceneInfo& scene) {
        return &scene_list.insert({name, scene_loader.load_scene(scene)}).first->second;
    }
    // TODO: may be wise for scenes to have a pointer to manager for destruction. RAII.
    void delete_scene(const std::string& name) {
        scene_loader.unload_scene(scene_list[name]);
        scene_list.erase(name);
    }

    void update_scenes(wi::Extent2D dims, ag::Camera& camera);
    void draw_scenes(vkc::DrawContext& draw_cxt);
    void fill_scene_info(vkc::GPUSceneData& gpu_scene_data);

    GlobalSceneInfo global_scene_info;
    SceneLoader scene_loader;
    std::unordered_map<std::string, Scene> scene_list;

  private:
};
} // namespace scenes
#endif
