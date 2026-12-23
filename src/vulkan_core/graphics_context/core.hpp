/**
 * @file
 * @brief File that contains the VKCore class.
 * @author Spencer Banasik
 */
#ifndef VKL_CORE_HPP
#define VKL_CORE_HPP

#include <utility>

#include <vulkan/vulkan.h>

namespace wi {
class WIManager;
class WInputContext;
} // namespace wi
namespace vkc {
/**
 * @class VKCore
 * @brief Logical abstraction of many core vulkan objects with RAII.
 * @author Spencer Banasik
 * @details Vulkan has a lot of boilerplate setup. This includes an instance,
 * a physical device, a logical device, graphics queues, the families, and so on.
 * By nature of being a C library, these all have functions for setup and teardown.
 * This class wraps all of that into RAII.
 * @pre Requires some specific graphics card features to be available.
 * @todo Need to consider the speciifcs of this pre condition.
 */
class VKCore {
  public:
    /**
     * @brief Constructos a VKCore with a WInputContext and GLManager.
     * @author Spencer Banasik
     * @details Utilizes vkb to quickly assemble a Vulkan instance and debug messenger.
     * Then uses the gl_manager and the context to provide a surface to the VKCore's instance.
     * Once done, queries the graphics card and configures engine features.
     * Then provides physical and logical devices (gpu and device, respectively).
     * Finally, gets the graphics queue and graphics queue family.
     */
    VKCore(wi::WIManager* wi_manager, wi::WInputContext* wi_context);
    ~VKCore();
    VKCore(VKCore&& other) noexcept;
    VKCore& operator=(VKCore&& other) noexcept {
        instance = std::move(other.instance);
        gpu = std::move(other.gpu);
        device = std::move(other.device);
        surface = std::move(other.surface);
        debug_messenger = std::move(other.debug_messenger);
        graphics_queue = std::move(other.graphics_queue);
        graphics_queue_family = std::move(other.graphics_queue_family);
        other.instance = VK_NULL_HANDLE;
        other.gpu = VK_NULL_HANDLE;
        other.device = VK_NULL_HANDLE;
        other.surface = VK_NULL_HANDLE;
        other.debug_messenger = VK_NULL_HANDLE;
        other.graphics_queue = VK_NULL_HANDLE;
        other.graphics_queue_family = 0;
        return *this;
    }
    VKCore(VKCore& other) = delete;
    VKCore& operator=(VKCore& other) = delete;

    /**
     * @brief Vulkan API context.
     * @details Handles instance extensions, logging, validation layers, and so on.
     * This is the substitute for global state, since Vulkan has none.
     */
    VkInstance instance = VK_NULL_HANDLE;

    /**
     * @brief A representation of a physical GPU.
     * @details With the VKInstance, we can query the system for GPUs.
     * The GPU and it's physical capabilities are present here
     */
    VkPhysicalDevice gpu = VK_NULL_HANDLE;

    /**
     * @brief The driver of the GPU.
     * @details Logical representation of the GPU, specifically it's driver.
     * Created with a list of extensions we're enabling, this is how we actually
     * communicate with the GPU.
     */
    VkDevice device = VK_NULL_HANDLE;

    /**
     * @brief Window surface that Vulkan renders to.
     */
    VkSurfaceKHR surface = VK_NULL_HANDLE;

    VkDebugUtilsMessengerEXT debug_messenger = VK_NULL_HANDLE;

    /**
     * @brief Entrypoint for execution commands on GPU.
     */
    VkQueue graphics_queue = VK_NULL_HANDLE;

    uint32_t graphics_queue_family = 0;
};

} // namespace vkc
#endif
