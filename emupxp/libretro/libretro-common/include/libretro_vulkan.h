#ifndef LIBRETRO_VULKAN_H
#define LIBRETRO_VULKAN_H

#include <stdint.h>
#include <stddef.h>

#define RETRO_HW_RENDER_CONTEXT_NEGOTIATION_INTERFACE_VULKAN 1
#define RETRO_HW_RENDER_CONTEXT_NEGOTIATION_INTERFACE_VULKAN_VERSION 1
#define RETRO_HW_RENDER_INTERFACE_VULKAN 1
#define RETRO_HW_RENDER_INTERFACE_VULKAN_VERSION 1

#ifndef VK_DEFINE_HANDLE
typedef struct VkInstance_T *VkInstance;
typedef struct VkPhysicalDevice_T *VkPhysicalDevice;
typedef struct VkDevice_T *VkDevice;
typedef struct VkQueue_T *VkQueue;
typedef struct VkCommandBuffer_T *VkCommandBuffer;
typedef struct VkFormat_T *VkFormat;
typedef struct VkImage_T *VkImage;
typedef struct VkImageView_T *VkImageView;
typedef struct VkSurfaceKHR_T *VkSurfaceKHR;
typedef void (*PFN_vkGetInstanceProcAddr)(void);
typedef void (*PFN_vkGetDeviceProcAddr)(void);
typedef struct VkPhysicalDeviceFeatures VkPhysicalDeviceFeatures;
typedef struct VkApplicationInfo VkApplicationInfo;

typedef struct VkImageViewCreateInfo {
    uint32_t sType;
    const void *pNext;
    uint32_t flags;
    void *image;
    uint32_t viewType;
    uint32_t format;
    struct {
        uint32_t r; uint32_t g; uint32_t b; uint32_t a;
    } components;
    struct {
        uint32_t aspectMask;
        uint32_t baseMipLevel;
        uint32_t levelCount;
        uint32_t baseArrayLayer;
        uint32_t layerCount;
    } subresourceRange;
} VkImageViewCreateInfo;
#endif

typedef struct retro_vulkan_image {
    VkImageView image_view;
    uint32_t image_layout;
    VkImageViewCreateInfo create_info;
} retro_vulkan_image;

typedef struct retro_vulkan_context {
    VkPhysicalDevice gpu;
    VkDevice device;
    VkQueue queue;
    uint32_t queue_family_index;
    VkQueue presentation_queue;
    uint32_t presentation_queue_family_index;
} retro_vulkan_context;

typedef struct retro_hw_render_interface {
    uint32_t interface_type;
    uint32_t interface_version;
    void *handle;
    uint32_t queue_index;
    uint64_t (*get_sync_index_mask)(void *handle);
    void (*set_image)(void *handle, const retro_vulkan_image *image, uint32_t num_semaphores, const void *semaphores, uint32_t queue_index);
    void (*wait_sync_index)(void *handle);
    uint32_t (*get_sync_index)(void *handle);
    void (*lock_queue)(void *handle);
    void (*unlock_queue)(void *handle);
    PFN_vkGetInstanceProcAddr get_instance_proc_addr;
    PFN_vkGetDeviceProcAddr get_device_proc_addr;
} retro_hw_render_interface;

typedef struct retro_hw_render_interface_vulkan {
    uint32_t interface_type;
    uint32_t interface_version;
    void *handle;
    uint32_t queue_index;
    uint64_t (*get_sync_index_mask)(void *handle);
    void (*set_image)(void *handle, const retro_vulkan_image *image, uint32_t num_semaphores, const void *semaphores, uint32_t queue_index);
    void (*wait_sync_index)(void *handle);
    uint32_t (*get_sync_index)(void *handle);
    void (*lock_queue)(void *handle);
    void (*unlock_queue)(void *handle);
    PFN_vkGetInstanceProcAddr get_instance_proc_addr;
    PFN_vkGetDeviceProcAddr get_device_proc_addr;
} retro_hw_render_interface_vulkan;

typedef const VkApplicationInfo* (*retro_vulkan_get_application_info_t)(void);
typedef bool (*retro_vulkan_create_device_t)(retro_vulkan_context *context, VkInstance instance, VkPhysicalDevice gpu, VkSurfaceKHR surface, PFN_vkGetInstanceProcAddr get_instance_proc_addr, const char **required_device_extensions, unsigned num_required_device_extensions, const char **required_device_layers, unsigned num_required_device_layers, const VkPhysicalDeviceFeatures *required_features);
typedef void (*retro_vulkan_destroy_device_t)(void);

typedef struct retro_hw_render_context_negotiation_interface_vulkan {
    uint32_t interface_type;
    uint32_t interface_version;
    retro_vulkan_get_application_info_t get_application_info;
    retro_vulkan_create_device_t create_device;
    retro_vulkan_destroy_device_t destroy_device;
} retro_hw_render_context_negotiation_interface_vulkan;

#endif
