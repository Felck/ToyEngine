#include "Scene.hpp"

#include <sys/types.h>

#include "ToyEngine/Renderer/Buffer.hpp"
#include "ToyEngine/Renderer/GraphicsContext.hpp"

namespace TE {

namespace {
constexpr vk::DeviceSize UBO_SLOT_SIZE = sizeof(glm::mat4);
constexpr vk::DeviceSize UBO_BUFFER_SIZE =
    GraphicsContext::MAX_FRAMES_IN_FLIGHT * GraphicsContext::UBO_SLOTS_PER_FRAME * UBO_SLOT_SIZE;
}  // namespace

Scene::Scene() : ubo{Buffer::createUniformBuffer(UBO_BUFFER_SIZE)} {
  auto& ctx = TE::GraphicsContext::get();

  std::vector<vk::DescriptorBufferInfo> slot_infos(GraphicsContext::UNIFORM_BUFFER_COUNT);
  for (uint32_t slot = 0; slot < GraphicsContext::UNIFORM_BUFFER_COUNT; slot++) {
    slot_infos[slot] = vk::DescriptorBufferInfo{
        .buffer = ubo.getBuffer(),
        .offset = static_cast<vk::DeviceSize>(slot) * UBO_SLOT_SIZE,
        .range = UBO_SLOT_SIZE,
    };
  }
  vk::WriteDescriptorSet write_set{
      .dstSet = ctx.getDescriptorSet(),
      .dstBinding = 0,
      .dstArrayElement = 0,
      .descriptorCount = static_cast<uint32_t>(slot_infos.size()),
      .descriptorType = vk::DescriptorType::eUniformBuffer,
      .pBufferInfo = slot_infos.data(),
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
