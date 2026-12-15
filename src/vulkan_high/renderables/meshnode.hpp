/**
 * @file
 * @author Spencer Banasik
 * @relates IRenderable
 */
#ifndef T_MESHNODE_HPP
#define T_MESHNODE_HPP

#include <vulkan_high/renderables/node.hpp>

#include <memory>

#include <glm/mat4x4.hpp>

#include <vulkan_high/render_types.hpp>
#include <vulkan_low/types.hpp>

namespace vkh_render {

/**
 * @struct MeshNode
 * @brief A specialized node which has a MeshAsset.
 */
struct MeshNode : public Node {
    vkh_render::MeshAsset* mesh; // TODO: should be a handle, but acceptable while we have unordered maps.
    virtual void draw(const glm::mat4& top_matrix, vkl::DrawContext& ctx);
};
} // namespace vkh_render
#endif
