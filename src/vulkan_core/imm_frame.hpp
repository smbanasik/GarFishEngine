/**
 * @file
 * @author Spencer Banasik
 */
#ifndef VKL_IMM_FRAME_HPP
#define VKL_IMM_FRAME_HPP

#include <functional>
#include <utility>

#include <vulkan/vulkan.h>

namespace vkc {
class VKCore;
}

namespace vkc::frames {
class ImmediateFrame {
  public:
    ImmediateFrame(vkc::VKCore* core);
    ~ImmediateFrame();
    ImmediateFrame(ImmediateFrame&& other) noexcept;
    ImmediateFrame& operator=(ImmediateFrame&& other) noexcept {
        imm_fence = std::move(other.imm_fence);
        imm_command_buffer = std::move(other.imm_command_buffer);
        imm_command_pool = std::move(other.imm_command_pool);
        other.imm_command_buffer = VK_NULL_HANDLE;
        other.imm_command_pool = VK_NULL_HANDLE;
        other.imm_fence = VK_NULL_HANDLE;
        return *this;
    }
    ImmediateFrame(ImmediateFrame& other) = delete;
    ImmediateFrame& operator=(ImmediateFrame& other) = delete;

    VkFence imm_fence;
    VkCommandBuffer imm_command_buffer;
    VkCommandPool imm_command_pool;

    void immediate_submit(std::function<void(VkCommandBuffer cmd)>&& function);

  private:
    vkc::VKCore* core_handle;
};
} // namespace vkc::frames
#endif
