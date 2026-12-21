/**
 * @file
 * @author Spencer Banasik
 * @relates IRenderable
 */
#ifndef T_MESHNODE_HPP
#define T_MESHNODE_HPP

#include <renderer/renderables/node.hpp>

#include <memory>

#include <glm/mat4x4.hpp>

#include <renderer/render_types.hpp>
#include <vulkan_core/types.hpp>

namespace gs {

/**
 * @struct MeshNode
 * @brief A specialized node which has a MeshAsset.
 */
struct MeshNode : public Node {
    gs::MeshAsset* mesh; // TODO: should be a handle, but acceptable while we have unordered maps.
    virtual void draw(const glm::mat4& top_matrix, vkc::DrawContext& ctx);
};
} // namespace gs
#endif
