#ifndef SCENES_SCENE_LOADER_HPP
#define SCENES_SCENE_LOADER_HPP

#include <renderer/managers/asset_managers.hpp>
#include <renderer/core/graphics_context.hpp>

#include <aligar/scenes/scene.hpp>

namespace scenes {
class SceneLoader {
  public:
    SceneLoader(gs::AssetManagers* assets_handle, gs::GraphicsContext* graphics_context)
        : assets_handle(assets_handle), graphics_context(graphics_context) {};

    Scene load_scene(const Scene::SceneInfo& info);
    void unload_scene(Scene& destroyed);

  private:
    gs::AssetManagers* assets_handle;
    gs::GraphicsContext* graphics_context;
};
} // namespace scenes
#endif
