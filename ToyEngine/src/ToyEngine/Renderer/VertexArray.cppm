export module TE:VertexArray;

import std;

import glm;
import Vulkan;

import :Buffer;
import :GraphicsContext;

export namespace TE {

class VertexArray {
 public:
  struct VertexType {
    glm::vec3 pos;
    glm::vec2 uv;
  };
  typedef std::uint16_t IndexType;

  VertexArray(GraphicsContext& ctx, const std::span<const VertexType> vertices,
              const std::span<const IndexType> indices);

  void bind(const vk::CommandBuffer cmd) const;
  void draw(const vk::CommandBuffer cmd) const;

 private:
  Buffer vertex_buffer;
  Buffer index_buffer;
  std::uint32_t index_count;
};

}  // namespace TE