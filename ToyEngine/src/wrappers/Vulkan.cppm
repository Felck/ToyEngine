module;

#include <vulkan/vulkan.h>

export module Vulkan;

export import vulkan;

export using VkResult = ::VkResult;
export using VkBuffer = ::VkBuffer;
export using VkImage = ::VkImage;
export using VkDeviceSize = ::VkDeviceSize;
export using VkSurfaceKHR = ::VkSurfaceKHR;
export using VkBufferCreateInfo = ::VkBufferCreateInfo;
export using VkImageCreateInfo = ::VkImageCreateInfo;
export using VkBool32 = ::VkBool32;
export using VkInstance = ::VkInstance;
export using VkPhysicalDevice = ::VkPhysicalDevice;
export using VkDevice = ::VkDevice;
export using VkQueue = ::VkQueue;