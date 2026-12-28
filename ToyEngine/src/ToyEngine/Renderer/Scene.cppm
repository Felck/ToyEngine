export module TE:Scene;

import std;

import glm;

import :Camera;
import :Buffer;
import :VertexArray;
import :GraphicsContext;

export namespace TE {

struct DrawParameters {
  glm::mat4 viewProjection;
  std::uint32_t world;
};

using ObjectHandle = std::uint32_t;

class Scene {
 public:
  Scene(GraphicsContext& ctx);
  void draw();
  inline ObjectHandle add(const std::span<const VertexArray::VertexType> vertices,
                          const std::span<const VertexArray::IndexType> indices) {
    vertex_arrays.emplace_back(ctx, vertices, indices);
    return static_cast<ObjectHandle>(vertex_arrays.size()) - 1;
  }
  void setWorldMatrix(ObjectHandle object, const glm::mat4& matrix);

  Camera camera{glm::vec3(0.0f, 0.0f, -5.0f), glm::vec3(0.0f, 0.0f, 0.0f)};
  Buffer ubo;

 private:
  GraphicsContext& ctx;
  std::vector<VertexArray> vertex_arrays;
};

}  // namespace TE