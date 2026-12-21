/**
 * @file
 * @author Spencer Banasik
 * @relates IRenderable
 */
#ifndef VK_IRENDERABLE_HPP
#define VK_IRENDERABLE_HPP

#include <vulkan_core/types.hpp>

namespace gs {
/**
 * @struct IRenderable
 * @brief Interface for any renderable objects.
 */
struct IRenderable {
    virtual void draw(const glm::mat4& top_matrix, vkc::DrawContext& ctx) = 0;
    virtual ~IRenderable() = default;
};

} // namespace gs
#endif
