/**
 * @file
 * @brief Contains interface for building materials
 * @author Spencer Banasik
 * @related GLTFMetallic_Roughness
 */
#ifndef MAT_METROUGH_HPP
#define MAT_METROUGH_HPP

#include <renderer/materials/imaterial.hpp>

#include <glm/vec4.hpp>

#include <renderer/core/graphics_context.hpp>
#include <vulkan_core/descriptors/desc_writer.hpp>
#include <vulkan_core/mat_types.hpp>

namespace gs::mat {
struct GLTFMetallic_Roughness : public IBaseMaterial {
  public:
    GLTFMetallic_Roughness();
    GLTFMetallic_Roughness(VkDevice device);
    GLTFMetallic_Roughness(gs::GraphicsContext& graphics_context, const gs::PipelineEnvironment& pipeline_environment);
    GLTFMetallic_Roughness(GLTFMetallic_Roughness& other) = delete;
    GLTFMetallic_Roughness(GLTFMetallic_Roughness&& other) noexcept;
    GLTFMetallic_Roughness& operator=(GLTFMetallic_Roughness& other) = delete;
    GLTFMetallic_Roughness& operator=(GLTFMetallic_Roughness&& other) noexcept {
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
    ~GLTFMetallic_Roughness();

    void set_device(VkDevice device) override { this->device = device; };
    void build_pipelines(gs::GraphicsContext& graphics_context,
                         const gs::PipelineEnvironment& pipeline_environment) override;
    vkc::MaterialInstance write_material(VkDevice device, vkc::MaterialPass pass, const IMaterialResources& resources,
                                         vkc::desc::DescriptorAllocatorGrowable& descriptor_allocator) override;

    struct MaterialConstants {
        glm::vec4 color_factors;
        glm::vec4 metal_rough_factors;
        // padding, we need it anyway for uniform buffers
        glm::vec4 extra[14];
    };

    struct MaterialResources : public IMaterialResources {
        vkc::AllocatedImage color_image;
        VkSampler color_sampler;
        vkc::AllocatedImage metal_rough_image;
        VkSampler metal_rough_sampler;
        VkBuffer data_buffer;
        uint32_t data_buffer_offset;

        MaterialResources(const vkc::ImageBufferAllocator& allocator)
            : color_image(allocator), metal_rough_image(allocator) {
            color_sampler = VK_NULL_HANDLE;
            metal_rough_sampler = VK_NULL_HANDLE;
            data_buffer = VK_NULL_HANDLE;
            data_buffer_offset = 0;
        };
    };

    // Contains everything needed to produce a material instnace for an asset group.
    // The benefit of this class is that it requires no allocation when defining.
    struct MaterialSpec {
        vkc::MaterialPass pass = vkc::MaterialPass::MainColor;
        MaterialConstants constants{};
        vkc::AllocatedImage* color_image = nullptr;
        vkc::AllocatedImage* metal_rough_image = nullptr;
        VkSampler color_sampler = VK_NULL_HANDLE;
        VkSampler metal_rough_sampler = VK_NULL_HANDLE;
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
