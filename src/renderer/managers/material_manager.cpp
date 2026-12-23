#include <renderer/managers/material_manager.hpp>

gs::mat::Material* gs::mat::MaterialManager::add_material(const std::string& material_name,
                                                          std::unique_ptr<Material> sacrifice) {
    materials[material_name] = std::move(sacrifice);
    return materials.at(material_name).get();
}
gs::mat::Material* gs::mat::MaterialManager::get_material(const std::string& material_name) {
    return materials.at(material_name).get();
}

vkc::MaterialInstance* gs::mat::MaterialManager::add_material_instance(const std::string& material_instance_name,
                                                                       vkc::MaterialInstance&& instance) {
    material_instances[material_instance_name] = std::make_unique<vkc::MaterialInstance>(std::move(instance));
    return material_instances.at(material_instance_name).get();
}

vkc::MaterialInstance* gs::mat::MaterialManager::get_material_instance(const std::string& material_instance_name) {
    return material_instances.at(material_instance_name).get();
}

void gs::mat::MaterialManager::delete_material_instance(const std::string& material_instance_name) {
    material_instances.erase(material_instance_name);
}
