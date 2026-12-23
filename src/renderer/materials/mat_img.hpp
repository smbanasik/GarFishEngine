/**
 * @file
 * @brief Contains interface for building materials
 * @author Spencer Banasik
 * @related MaterialImage
 */
#ifndef MAT_IMG_HPP
#define MAT_IMG_HPP

#include <renderer/materials/imaterial.hpp>
#include <vulkan_core/descriptors/desc_writer.hpp>
#include <vulkan_core/mat_types.hpp>

namespace gs::mat {
struct MaterialImage : public IBaseMaterial {
  public:
    MaterialImage();
    MaterialImage(VkDevice device);
    MaterialImage(gs::GraphicsContext& graphics_context, const gs::PipelineEnvironment& pipeline_environment);
    MaterialImage(MaterialImage& other) = delete;
    MaterialImage(MaterialImage&& other) noexcept;
    MaterialImage& operator=(MaterialImage& other) = delete;
    MaterialImage& operator=(MaterialImage&& other) noexcept {
        if (this == &other)
            return *this;
        opaque_pipeline = std::move(other.opaque_pipeline);
        transparent_pipeline = std::move(other.transparent_pipeline);
        material_layout = std::move(other.material_layout);
        writer = std::move(other.writer);
        device = std::move(other.device);
        other.device = VK_NULL_HANDLE;
        return *this;
    }
    ~MaterialImage();

    void set_device(VkDevice device) override { this->device = device; };
    void build_pipelines(gs::GraphicsContext& graphics_context,
                         const gs::PipelineEnvironment& pipeline_environment) override;
    vkc::MaterialInstance write_material(VkDevice device, vkc::MaterialPass pass, const IMaterialResources& resources,
                                         vkc::desc::DescriptorAllocatorGrowable& descriptor_allocator) override;

    struct MaterialResources : public IMaterialResources {
        vkc::AllocatedImage color_image;
        VkSampler color_sampler;

        MaterialResources(const vkc::ImageBufferAllocator& allocator) : color_image(allocator) {
            color_sampler = VK_NULL_HANDLE;
        };
    };

    vkc::MaterialPipeline opaque_pipeline;
    vkc::MaterialPipeline transparent_pipeline;
    VkDescriptorSetLayout material_layout;
    vkc::desc::DescriptorWriter writer;

  private:
    void clear_resources(VkDevice device) override;
    VkDevice device;
};
} // namespace gs::mat
#endif
