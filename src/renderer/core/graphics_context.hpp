#ifndef GS_GRAPHICS_CONTEXT_HPP
#define GS_GRAPHICS_CONTEXT_HPP

#include <common/delstack.hpp>
#include <common/paths.hpp>
#include <aligar/stats.hpp>
#include <vulkan/vulkan_core.h>
#include <vulkan_core/descriptors/desc_allocgrow.hpp>
#include <vulkan_core/graphics_context/alloc.hpp>
#include <vulkan_core/graphics_context/core.hpp>
#include <vulkan_core/graphics_context/imgbuf_alloc.hpp>
#include <vulkan_core/imm_frame.hpp>

namespace gs {
struct GraphicsContext {

    GraphicsContext(const com::PathFinder& path_finder, wi::WIManager& wi_manager,
                    wi::WInputContext& wi_context)
        : stats(), path_finder(path_finder), core(&wi_manager, &wi_context),
          alloc(core.instance, core.gpu, core.device), imm_frame(&core), gpu_allocator(&core, &alloc, &imm_frame) {

        // TODO: messy to put here.
        std::vector<vkc::desc::DescriptorAllocatorGrowable::PoolSizeRatio> sizes
            = {{VK_DESCRIPTOR_TYPE_STORAGE_IMAGE, 0.75}, {VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 0.25}};
        global_descriptor_allocator.init(core.device, 10, sizes);
    };
    GraphicsContext(const GraphicsContext& other) = delete;
    GraphicsContext& operator=(const GraphicsContext& other) = delete;
    GraphicsContext(const GraphicsContext&& other) = delete;
    GraphicsContext& operator=(const GraphicsContext&& other) = delete;

    const com::PathFinder& path_finder;
    com::DeletionStack global_deletion_stack;
    vkc::VKCore core;
    vkc::VMAAllocWrapper alloc;
    vkc::frames::ImmediateFrame imm_frame;
    vkc::desc::DescriptorAllocatorGrowable global_descriptor_allocator;
    vkc::ImageBufferAllocator gpu_allocator;
    ag::EngineStats stats;
};
} // namespace gs
#endif
