export module TE:Buffer;

import std;

import Vulkan;
import VMA;

import :GraphicsContext;

export namespace TE {

class Buffer {
 public:
  Buffer(GraphicsContext& ctx, vk::DeviceSize size, vk::BufferUsageFlags usage,
         VmaAllocationCreateFlags flags);
  Buffer(const Buffer&) = delete;
  Buffer& operator=(const Buffer&) = delete;
  Buffer(Buffer&& other) noexcept;
  ~Buffer();

  void write(const void* data, VkDeviceSize size, VkDeviceSize offset) const;
  void copyTo(Buffer& dst);

  inline vk::Buffer getBuffer() const { return buffer; };
  inline vk::DeviceSize getSize() const { return size; };

  inline static Buffer createVertexBuffer(GraphicsContext& ctx, vk::DeviceSize size) {
    return Buffer{
        ctx,
        size,
        vk::BufferUsageFlagBits::eVertexBuffer | vk::BufferUsageFlagBits::eTransferDst,
        0,
    };
  }

  inline static Buffer createIndexBuffer(GraphicsContext& ctx, vk::DeviceSize size) {
    return Buffer{
        ctx,
        size,
        vk::BufferUsageFlagBits::eIndexBuffer | vk::BufferUsageFlagBits::eTransferDst,
        0,
    };
  }

  inline static Buffer createUniformBuffer(GraphicsContext& ctx, vk::DeviceSize size) {
    return Buffer{
        ctx,
        size,
        vk::BufferUsageFlagBits::eUniformBuffer | vk::BufferUsageFlagBits::eTransferDst,
        VMA::ALLOCATION_CREATE_HOST_ACCESS_SEQUENTIAL_WRITE | VMA::ALLOCATION_CREATE_MAPPED,
    };
  }

  inline static Buffer createStagingBuffer(GraphicsContext& ctx, vk::DeviceSize size) {
    return Buffer{
        ctx,
        size,
        vk::BufferUsageFlagBits::eTransferSrc,
        VMA::ALLOCATION_CREATE_HOST_ACCESS_SEQUENTIAL_WRITE | VMA::ALLOCATION_CREATE_MAPPED,
    };
  }

 private:
  void destroy();

  GraphicsContext& ctx;
  VkBuffer buffer;
  VmaAllocation allocation;
  vk::DeviceSize size;
};

}  // namespace TE