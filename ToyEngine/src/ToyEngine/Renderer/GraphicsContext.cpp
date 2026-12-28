module;

#include <cstddef>

module TE;

import std;

namespace TE {

namespace {
GraphicsPipelineConfig defaultPipelineConfig() {
  GraphicsPipelineConfig config;
  config.vertex_shader = "triangle.vert";
  config.fragment_shader = "triangle.frag";
  config.vertex_bindings = {
      vk::VertexInputBindingDescription{
          .binding = 0,
          .stride = sizeof(VertexArray::VertexType),
          .inputRate = vk::VertexInputRate::eVertex,
      },
  };
  config.vertex_attributes = {
      vk::VertexInputAttributeDescription{
          .location = 0,
          .binding = 0,
          .format = vk::Format::eR32G32Sfloat,
          .offset = offsetof(VertexArray::VertexType, pos),
      },
      vk::VertexInputAttributeDescription{
          .location = 1,
          .binding = 0,
          .format = vk::Format::eR32G32Sfloat,
          .offset = offsetof(VertexArray::VertexType, uv),
      },
  };
  config.push_constant_size = sizeof(DrawParameters);
  config.uniform_buffer_count = GraphicsContext::UNIFORM_BUFFER_COUNT;
  config.storage_buffer_count = GraphicsContext::STORAGE_BUFFER_COUNT;
  config.texture_count = GraphicsContext::TEXTURE_COUNT;
  return config;
}
}  // namespace

GraphicsContext* GraphicsContext::instance = nullptr;

GraphicsContext::GraphicsContext(GLFWwindow* window)
    : window{window},
      device{window},
      allocator{device},
      swapchain{window, device},
      pipeline{device, swapchain.getFormat(), defaultPipelineConfig()} {
  if (instance != nullptr) {
    throw std::runtime_error("GraphicsContext is already initialized.");
  }
  instance = this;

  // transient command pool
  vk::CommandPoolCreateInfo pool_info{
      .flags = vk::CommandPoolCreateFlagBits::eTransient,
      .queueFamilyIndex = device.getGraphicsQueueIndex(),
  };
  transient_command_pool = device.getDevice().createCommandPool(pool_info);

  swapchain.createFramebuffers(pipeline.getRenderPass());
  createFrameData();
}

GraphicsContext::~GraphicsContext() {
  auto device = this->device.getDevice();

  for (auto& frame : frame_data) {
    device.destroySemaphore(frame.acquire_semaphore);
    device.destroyFence(frame.submit_fence);
    device.destroyCommandPool(frame.command_pool);
  }

  if (transient_command_pool) {
    device.destroyCommandPool(transient_command_pool);
  }

  instance = nullptr;
}

bool GraphicsContext::beginFrame() {
  int fb_width, fb_height;
  glfwGetFramebufferSize(window, &fb_width, &fb_height);
  if (fb_width <= 0 || fb_height <= 0) {
    return false;
  }

  if (framebuffer_dirty) {
    framebuffer_dirty = false;
    if (swapchain.needsResize()) {
      swapchain.resize();
    }
  }

  auto device = this->device.getDevice();
  auto& frame = frame_data[current_frame];

  (void)device.waitForFences(frame.submit_fence, true, std::numeric_limits<std::uint64_t>::max());
  swapchain.acquireNextImage(frame.acquire_semaphore);
  device.resetFences(frame.submit_fence);
  device.resetCommandPool(frame.command_pool);

  vk::CommandBufferBeginInfo begin_info{.flags = vk::CommandBufferUsageFlagBits::eOneTimeSubmit};
  frame.command_buffer.begin(begin_info);

  return true;
}

void GraphicsContext::endFrame() {
  auto queue = this->device.getQueue();
  auto& frame = frame_data[current_frame];

  frame.command_buffer.end();

  vk::Semaphore wait_semaphores[] = {frame.acquire_semaphore};
  vk::PipelineStageFlags wait_stages[] = {vk::PipelineStageFlagBits::eColorAttachmentOutput};
  vk::Semaphore signal_semaphores[] = {swapchain.getSubmitSemaphore()};
  vk::SubmitInfo submit_info{
      .waitSemaphoreCount = 1,
      .pWaitSemaphores = wait_semaphores,
      .pWaitDstStageMask = wait_stages,
      .commandBufferCount = 1,
      .pCommandBuffers = &frame.command_buffer,
      .signalSemaphoreCount = 1,
      .pSignalSemaphores = signal_semaphores,
  };
  queue.submit(submit_info, frame.submit_fence);

  vk::SwapchainKHR swc = swapchain.get();
  std::uint32_t image = swapchain.getImage();

  vk::PresentInfoKHR present_info{
      .waitSemaphoreCount = 1,
      .pWaitSemaphores = signal_semaphores,
      .swapchainCount = 1,
      .pSwapchains = &swc,
      .pImageIndices = &image,
  };
  (void)queue.presentKHR(present_info);

  current_frame = (current_frame + 1) % MAX_FRAMES_IN_FLIGHT;
}

void GraphicsContext::beginPass() {
  vk::ClearValue clear_value{{{{0.01f, 0.01f, 0.033f, 1.0f}}}};
  auto extent = swapchain.getExtent();

  vk::Viewport viewport{
      .x = 0.0f,
      .y = 0.0f,
      .width = static_cast<float>(extent.width),
      .height = static_cast<float>(extent.height),
      .minDepth = 0.0f,
      .maxDepth = 1.0f,
  };

  vk::Rect2D scissor{{0, 0}, extent};

  vk::RenderPassBeginInfo render_pass_info{
      .renderPass = pipeline.getRenderPass(),
      .framebuffer = swapchain.getFramebuffer(),
      .renderArea = {{0, 0}, extent},
      .clearValueCount = 1,
      .pClearValues = &clear_value,
  };

  auto& frame = frame_data[current_frame];
  frame.command_buffer.beginRenderPass(render_pass_info, vk::SubpassContents::eInline);
  pipeline.bind(frame.command_buffer);
  frame.command_buffer.setViewport(0, viewport);
  frame.command_buffer.setScissor(0, scissor);
}

void GraphicsContext::endPass() {
  auto& frame = frame_data[current_frame];
  frame.command_buffer.endRenderPass();
}

void GraphicsContext::createFrameData() {
  auto device = this->device.getDevice();

  frame_data.resize(MAX_FRAMES_IN_FLIGHT);

  vk::CommandPoolCreateInfo pool_info{
      .queueFamilyIndex = this->device.getGraphicsQueueIndex(),
  };

  for (auto& frame : frame_data) {
    frame.command_pool = device.createCommandPool(pool_info);
    frame.submit_fence = device.createFence({.flags = vk::FenceCreateFlagBits::eSignaled});
    frame.acquire_semaphore = device.createSemaphore({});

    vk::CommandBufferAllocateInfo alloc_info{
        .commandPool = frame.command_pool,
        .level = vk::CommandBufferLevel::ePrimary,
        .commandBufferCount = 1,
    };
    frame.command_buffer = device.allocateCommandBuffers(alloc_info)[0];
  }
}

vk::CommandBuffer GraphicsContext::beginTransientExecution() const {
  vk::CommandBufferAllocateInfo allocation_info{
      .commandPool = transient_command_pool,
      .level = vk::CommandBufferLevel::ePrimary,
      .commandBufferCount = 1,
  };

  vk::CommandBuffer cmd = device.getDevice().allocateCommandBuffers(allocation_info)[0];

  vk::CommandBufferBeginInfo begin_info{.flags = vk::CommandBufferUsageFlagBits::eOneTimeSubmit};
  cmd.begin(begin_info);

  return cmd;
}

void GraphicsContext::endTransientExecution(vk::CommandBuffer cmd) const {
  cmd.end();

  vk::SubmitInfo submit_info{
      .commandBufferCount = 1,
      .pCommandBuffers = &cmd,
  };

  device.getQueue().submit(submit_info);
  device.getQueue().waitIdle();
  device.getDevice().freeCommandBuffers(transient_command_pool, cmd);
}

}  // namespace TE