#ifndef SCENES_SCENE_LOADER_HPP
#define SCENES_SCENE_LOADER_HPP

#include <vulkan_high/asset_managers.hpp>

#include <garfish/scenes/scene.hpp>

namespace scenes {
class SceneLoader {
  public:
    Scene load_scene(Scene::SceneInfo info);
    void unload_scene(Scene& destroyed);

  private:
    gs::AssetManagers* assets_handle;
};
} // namespace scenes
#endif
