module;

#include <vk_mem_alloc.h>
#include <vulkan/vulkan.h>

export module VMA;

export using VmaAllocator = ::VmaAllocator;
export using VmaAllocation = ::VmaAllocation;
export using VmaAllocationCreateInfo = ::VmaAllocationCreateInfo;
export using VmaAllocatorCreateInfo = ::VmaAllocatorCreateInfo;
export using VmaMemoryUsage = ::VmaMemoryUsage;
export using VmaAllocationCreateFlags = ::VmaAllocationCreateFlags;

export using ::vmaCreateAllocator;
export using ::vmaDestroyAllocator;
export using ::vmaCreateBuffer;
export using ::vmaDestroyBuffer;
export using ::vmaCopyMemoryToAllocation;
export using ::vmaCreateImage;
export using ::vmaDestroyImage;

export namespace VMA {
inline constexpr VmaMemoryUsage MEMORY_USAGE_AUTO = VMA_MEMORY_USAGE_AUTO;
inline constexpr VmaAllocationCreateFlagBits ALLOCATION_CREATE_HOST_ACCESS_SEQUENTIAL_WRITE =
    VMA_ALLOCATION_CREATE_HOST_ACCESS_SEQUENTIAL_WRITE_BIT;
inline constexpr VmaAllocationCreateFlagBits ALLOCATION_CREATE_MAPPED =
    VMA_ALLOCATION_CREATE_MAPPED_BIT;
}  // namespace VMA