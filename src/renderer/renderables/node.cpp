#include <renderer/renderables/node.hpp>

void gs::Node::refresh_transform(const glm::mat4& parent_matrix) {
    world_transform = parent_matrix * local_transform;
    for (auto child : children)
        child->refresh_transform(world_transform);
}
void gs::Node::draw(const glm::mat4& top_matrix, vkc::DrawContext& ctx) {
    for (auto child : children)
        child->draw(top_matrix, ctx);
}