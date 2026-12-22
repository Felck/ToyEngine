#include "Scene.hpp"

#include <sys/types.h>

#include "ToyEngine/Renderer/Buffer.hpp"
#include "ToyEngine/Renderer/GraphicsContext.hpp"
#include "glm/ext/matrix_transform.hpp"

namespace TE {

namespace {
constexpr vk::DeviceSize UBO_SLOT_SIZE = sizeof(glm::mat4);
constexpr vk::DeviceSize UBO_BUFFER_SIZE =
    GraphicsContext::MAX_FRAMES_IN_FLIGHT * GraphicsContext::UBO_SLOTS_PER_FRAME * UBO_SLOT_SIZE;
}  // namespace

Scene::Scene() : ubo{Buffer::createUniformBuffer(UBO_BUFFER_SIZE)} {
  auto& ctx = TE::GraphicsContext::get();

  glm::mat4 world = glm::translate(glm::mat4(1.0f), glm::vec3(0.1f, 0.2f, 0.0f));
  ubo.write(&world, UBO_SLOT_SIZE, 0);

  vk::DescriptorBufferInfo buffer_info{
      .buffer = ubo.getBuffer(),
      .offset = 0,
      .range = UBO_BUFFER_SIZE,
  };
  vk::WriteDescriptorSet write_set{
      .dstSet = ctx.getDescriptorSet(),
      .dstBinding = 0,
      .dstArrayElement = 0,
      .descriptorCount = 1,
      .descriptorType = vk::DescriptorType::eUniformBuffer,
      .pBufferInfo = &buffer_info,
  };
  ctx.getDevice().updateDescriptorSets(write_set, nullptr);
}

void Scene::draw() {
  auto& ctx = TE::GraphicsContext::get();
  auto cmd = ctx.getCommandBuffer();
  ctx.beginPass();
  cmd.bindDescriptorSets(vk::PipelineBindPoint::eGraphics, ctx.getPipelineLayout(), 0,
                         ctx.getDescriptorSet(), nullptr);

  for (ObjectHandle object = 0; object < vertex_arrays.size(); object++) {
    DrawParameters draw_parameters{
        .viewProjection = camera.getViewProjection(),
        .world = ctx.uboFrameBase() + object,
    };
    cmd.pushConstants(ctx.getPipelineLayout(), vk::ShaderStageFlagBits::eVertex, 0,
                      sizeof(DrawParameters), &draw_parameters);
    vertex_arrays[object].bind(cmd);
    vertex_arrays[object].draw(cmd);
  }
  ctx.endPass();
}

void Scene::setWorldMatrix(ObjectHandle object, const glm::mat4& matrix) {
  auto& ctx = TE::GraphicsContext::get();
  ubo.write(&matrix, UBO_SLOT_SIZE, (ctx.uboFrameBase() + object) * UBO_SLOT_SIZE);
}
}  // namespace TE
