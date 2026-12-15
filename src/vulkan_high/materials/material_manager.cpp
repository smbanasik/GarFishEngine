#include <vulkan_high/materials/material_manager.hpp>

vkh_mat::Material* vkh_mat::MaterialManager::add_material(const std::string& material_name,
                                                          std::unique_ptr<Material> sacrifice) {
    materials[material_name] = std::move(sacrifice);
    return materials.at(material_name).get();
}
vkh_mat::Material* vkh_mat::MaterialManager::get_material(const std::string& material_name) {
    return materials.at(material_name).get();
}

vkl::MaterialInstance* vkh_mat::MaterialManager::add_material_instance(const std::string& material_instance_name,
                                                                       vkl::MaterialInstance& instance) {
    material_instances[material_instance_name] = std::make_unique<vkl::MaterialInstance>(instance);
    return material_instances.at(material_instance_name).get();
}

vkl::MaterialInstance* vkh_mat::MaterialManager::get_material_instance(const std::string& material_instance_name) {
    return material_instances.at(material_instance_name).get();
}

void vkh_mat::MaterialManager::delete_material_instance(const std::string& material_instance_name) {
    material_instances.erase(material_instance_name);
}
