/**
 * @file
 * @brief Material manager to simplify material creation.
 * @author Spencer Banasik
 */
#ifndef GF_MAT_MANAGER_HPP
#define GF_MAT_MANAGER_HPP

#include <memory>
#include <unordered_map>

#include <renderer/core/graphics_context.hpp>
#include <renderer/materials/imaterial.hpp>
#include <renderer/core/pipeline_environment.hpp>
#include <vulkan_core/mat_types.hpp>

namespace ag {
class VkManager;
}

namespace gs::mat {

typedef gs::mat::IBaseMaterial Material;

/**
 * @class MaterialManager
 * @brief Used to automatically initialize and build materials.
 * @author Spencer Banasik
 * @details Used to automatically initialize and build materials.
 */
class MaterialManager {
  public:
    MaterialManager(gs::GraphicsContext& graphics_context, const gs::PipelineEnvironment& pipeline_environment)
        : graphics_context(&graphics_context), pipeline_environment(pipeline_environment) {};

    /**
     * @brief Produces an instance of a material from the class.
     * @tparam T The material type.
     * @param [in] material_name The name of the material.
     * @returns A pointer to the initialized material.
     */
    template <class T>
    Material* create_material(const std::string& material_name) {
        T material;
        material.set_device(graphics_context->core.device);
        material.build_pipelines(*graphics_context, pipeline_environment);
        materials[material_name] = std::make_unique<T>(std::move(material));
        return materials.at(material_name).get();
    }

    /**
     * @brief Adds a material to the manager.
     * @param [in] material_name Name of the material.
     * @param [in] sacrifice Material that is consumed by the manager.
     * @returns A pointer to the new material.
     */
    Material* add_material(const std::string& material_name, std::unique_ptr<Material> sacrifice);

    /**
     * @brief Gets the material by name.
     * @param [in] material_name Name of material.
     * @returns A pointer to the material.
     */
    Material* get_material(const std::string& material_name);

    /**
     * @brief Adds a material instance to the manager.
     * @param [in] material_name Name of the material instance.
     * @param [in] sacrifice Material instance that is inserted into the manager.
     * @returns A pointer to the new material instance.
     */
    vkc::MaterialInstance* add_material_instance(const std::string& material_instance_name,
                                                 vkc::MaterialInstance&& instance);

    /**
     * @brief Gets the material instance by name.
     * @param [in] material_name Name of material instance.
     * @returns A pointer to the material instance.
     */
    vkc::MaterialInstance* get_material_instance(const std::string& material_instance_name);

    void delete_material_instance(const std::string& material_instance_name);

  private:
    gs::GraphicsContext* graphics_context;
    gs::PipelineEnvironment pipeline_environment;
    std::unordered_map<std::string, std::unique_ptr<Material>> materials;
    std::unordered_map<std::string, std::unique_ptr<vkc::MaterialInstance>> material_instances;
};
} // namespace gs::mat
#endif