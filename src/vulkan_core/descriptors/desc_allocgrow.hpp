/**
 * @file
 * @relates DescriptorAllocatorGrowable
 */
#ifndef T_DESC_ALLOCGROW_HPP
#define T_DESC_ALLOCGROW_HPP

#include <span>
#include <vector>

#include <vulkan/vulkan.h>

#include <common/refcount.hpp>

namespace vkc::desc {
/**
 * @struct DescriptorAllocatorGrowable
 * @brief A growable allocator with multiple pools.
 * @todo Update docs here.
 */
struct DescriptorAllocatorGrowable {
    struct PoolSizeRatio {
        VkDescriptorType type;
        float ratio;
    };

    DescriptorAllocatorGrowable() : sets_per_pool(0), device_handle(VK_NULL_HANDLE), ratios({}) {};
    DescriptorAllocatorGrowable(VkDevice device, uint32_t initial_sets, std::span<PoolSizeRatio> pool_ratios);
    DescriptorAllocatorGrowable(const DescriptorAllocatorGrowable& other) = delete;
    DescriptorAllocatorGrowable(DescriptorAllocatorGrowable&& other) noexcept;
    DescriptorAllocatorGrowable& operator=(DescriptorAllocatorGrowable other) {
        std::swap(device_handle, other.device_handle);
        full_pools.swap(other.full_pools);
        available_pools.swap(other.available_pools);
        ratios.swap(other.ratios);
        sets_per_pool = other.sets_per_pool;
        return *this;
    }
    ~DescriptorAllocatorGrowable();

    void init(VkDevice device, uint32_t initial_sets, std::span<PoolSizeRatio> pool_ratios);
    void clear_pools();
    void destroy_pools();

    VkDescriptorSet allocate(VkDescriptorSetLayout layout);

  private:
    VkDescriptorPool get_pool();
    VkDescriptorPool create_pool(uint32_t set_count, std::span<PoolSizeRatio> pool_ratio);

    VkDevice device_handle;
    uint32_t sets_per_pool;
    std::vector<PoolSizeRatio> ratios;
    std::vector<VkDescriptorPool> full_pools;
    std::vector<VkDescriptorPool> available_pools;
};
} // namespace vkc::desc
#endif
