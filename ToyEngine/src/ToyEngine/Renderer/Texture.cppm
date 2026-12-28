export module TE:Texture;

import std;

import Vulkan;
import VMA;

import :GraphicsContext;

export namespace TE {

class Texture {
 public:
  Texture(GraphicsContext& ctx, const std::string& path, std::uint32_t index);
  ~Texture();

 private:
  GraphicsContext& ctx;
  VkImage image;
  VmaAllocation allocation;
  vk::ImageView img_view;
  vk::Sampler sampler;

  void transitionImageLayout(vk::CommandBuffer cmd, vk::ImageLayout oldLayout,
                             vk::ImageLayout newLayout);
};

}  // namespace TE