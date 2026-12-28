module TE;

import std;

namespace TE {
Buffer::Buffer(GraphicsContext& ctx, vk::DeviceSize size, vk::BufferUsageFlags usage,
               VmaAllocationCreateFlags flags)
    : ctx{ctx}, buffer{nullptr}, allocation{nullptr}, size{size} {
  vk::BufferCreateInfo buffer_info{
      .size = size,
      .usage = usage,
      .sharingMode = vk::SharingMode::eExclusive,
  };

  VmaAllocationCreateInfo alloc_info{};
  alloc_info.usage = VMA::MEMORY_USAGE_AUTO;
  alloc_info.flags = flags;

  auto err = vmaCreateBuffer(ctx.getAllocator(), (VkBufferCreateInfo*)&buffer_info, &alloc_info,
                             &buffer, &allocation, nullptr);
  if (err != VkResult::VK_SUCCESS) {
    throw std::runtime_error("Failed to create buffer");
  }
}

Buffer::Buffer(Buffer&& other) noexcept
    : ctx(other.ctx),
      buffer(std::exchange(other.buffer, nullptr)),
      allocation(std::exchange(other.allocation, nullptr)),
      size(std::exchange(other.size, 0)) {}

Buffer::~Buffer() { destroy(); }

void Buffer::destroy() {
  if (buffer != nullptr) {
    vmaDestroyBuffer(ctx.getAllocator(), buffer, allocation);
    buffer = nullptr;
    allocation = nullptr;
    size = 0;
  }
}

void Buffer::write(const void* data, VkDeviceSize size, VkDeviceSize offset) const {
  auto err = vmaCopyMemoryToAllocation(ctx.getAllocator(), data, allocation, offset, size);
  if (err != VkResult::VK_SUCCESS) {
    throw std::runtime_error("Failed to write to buffer");
  }
}

void Buffer::copyTo(Buffer& dst) {
  ctx.executeTransient([this, &dst](vk::CommandBuffer cmd) {
    vk::BufferCopy copy_region{
        .size = size,
    };

    cmd.copyBuffer(buffer, dst.getBuffer(), 1, &copy_region);
  });
}

}  // namespace TE