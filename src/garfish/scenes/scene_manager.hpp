#ifndef SCENES_SCENE_MANAGER_HPP
#define SCENES_SCENE_MANAGER_HPP

#include <string>
#include <unordered_map>

#include <garfish/scenes/scene.hpp>

namespace scenes {
class SceneManager {
  public:
    // TODO: global scene data
    // The global scene data is meant to provide information like desired background color and directional lighting
    // angles. Will also be used for fog.

    // TODO: scene loader
    // The scene loader's job is to have contacts to the asset managers and graphics context
    // and, given files, create scenes from loaders

    std::unordered_map<std::string, Scene> scene_list;

  private:
};
} // namespace scenes
#endif
