#include <vulkan_core/descriptors/desc_allocgrow.hpp>

vkc::desc::DescriptorAllocatorGrowable::DescriptorAllocatorGrowable(VkDevice device, uint32_t initial_sets,
                                                                   std::span<PoolSizeRatio> pool_ratios)
    : device_handle(device) {
    for (auto r : pool_ratios)
        ratios.push_back(r);

    VkDescriptorPool new_pool = create_pool(initial_sets, pool_ratios);
    sets_per_pool = initial_sets * 1.5;
    available_pools.push_back(new_pool);
}
vkc::desc::DescriptorAllocatorGrowable::DescriptorAllocatorGrowable(DescriptorAllocatorGrowable&& other) noexcept
    : device_handle(std::exchange(other.device_handle, VK_NULL_HANDLE)), ratios(std::exchange(other.ratios, {})),
      full_pools(std::exchange(other.full_pools, {})), available_pools(std::exchange(other.available_pools, {})),
      sets_per_pool(std::move(other.sets_per_pool)) {}
vkc::desc::DescriptorAllocatorGrowable::~DescriptorAllocatorGrowable() {
    if (device_handle == VK_NULL_HANDLE)
        return;
    destroy_pools();
}

void vkc::desc::DescriptorAllocatorGrowable::init(VkDevice device, uint32_t initial_sets,
                                                 std::span<PoolSizeRatio> pool_ratios) {
    device_handle = device;
    ratios.clear();
    for (auto r : pool_ratios)
        ratios.push_back(r);

    VkDescriptorPool new_pool = create_pool(initial_sets, pool_ratios);
    sets_per_pool = initial_sets * 1.5;
    available_pools.push_back(new_pool);
}
void vkc::desc::DescriptorAllocatorGrowable::clear_pools() {
    for (auto p : available_pools)
        vkResetDescriptorPool(device_handle, p, 0);
    for (auto p : full_pools) {
        vkResetDescriptorPool(device_handle, p, 0);
        available_pools.push_back(p);
    }
    full_pools.clear();
}
void vkc::desc::DescriptorAllocatorGrowable::destroy_pools() {
    for (auto p : available_pools)
        vkDestroyDescriptorPool(device_handle, p, nullptr);
    for (auto p : full_pools) {
        vkDestroyDescriptorPool(device_handle, p, nullptr);
    }
    available_pools.clear();
    full_pools.clear();
}

VkDescriptorSet vkc::desc::DescriptorAllocatorGrowable::allocate(VkDescriptorSetLayout layout) {
    VkDescriptorPool used_pool = get_pool();

    VkDescriptorSetAllocateInfo alloc_info = {.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO};
    alloc_info.pNext = nullptr;
    alloc_info.descriptorPool = used_pool;
    alloc_info.descriptorSetCount = 1;
    alloc_info.pSetLayouts = &layout;

    VkDescriptorSet ds;
    VkResult result = vkAllocateDescriptorSets(device_handle, &alloc_info, &ds);

    if (result == VK_ERROR_OUT_OF_POOL_MEMORY || result == VK_ERROR_FRAGMENTED_POOL) {
        full_pools.push_back(used_pool);

        used_pool = get_pool();
        alloc_info.descriptorPool = used_pool;

        vkAllocateDescriptorSets(device_handle, &alloc_info, &ds);
    }

    available_pools.push_back(used_pool);
    return ds;
}
VkDescriptorPool vkc::desc::DescriptorAllocatorGrowable::get_pool() {
    VkDescriptorPool new_pool;
    if (available_pools.size() != 0) {
        new_pool = available_pools.back();
        available_pools.pop_back();
    } else {
        new_pool = create_pool(sets_per_pool, ratios);
        sets_per_pool = sets_per_pool * 1.5;
        if (sets_per_pool > 4092)
            sets_per_pool = 4092;
    }
    return new_pool;
}
VkDescriptorPool vkc::desc::DescriptorAllocatorGrowable::create_pool(uint32_t set_count,
                                                                    std::span<PoolSizeRatio> pool_ratio) {
    std::vector<VkDescriptorPoolSize> pool_sizes;
    for (PoolSizeRatio ratio : ratios) {
        pool_sizes.push_back(
            VkDescriptorPoolSize{.type = ratio.type, .descriptorCount = uint32_t(ratio.ratio * set_count)});
    }

    VkDescriptorPoolCreateInfo pool_info = {.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO};
    pool_info.flags = 0;
    pool_info.maxSets = set_count;
    pool_info.poolSizeCount = (uint32_t)pool_sizes.size();
    pool_info.pPoolSizes = pool_sizes.data();

    VkDescriptorPool new_pool;
    vkCreateDescriptorPool(device_handle, &pool_info, nullptr, &new_pool);
    return new_pool;
}