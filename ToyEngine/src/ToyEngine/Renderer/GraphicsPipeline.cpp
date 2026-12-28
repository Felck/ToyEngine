module TE;

import std;

namespace TE {

GraphicsPipeline::GraphicsPipeline(const Device& device, vk::Format surface_format,
                                   const GraphicsPipelineConfig& config)
    : device{device}, config{config} {
  createRenderPass(surface_format);
  createDescriptorSetLayout();
  createDescriptorPool();
  createPipeline();
}

GraphicsPipeline::~GraphicsPipeline() { destroy(); }

void GraphicsPipeline::destroy() {
  auto device = this->device.getDevice();

  if (pipeline) {
    device.destroyPipeline(pipeline);
    pipeline = nullptr;
  }
  if (pipeline_layout) {
    device.destroyPipelineLayout(pipeline_layout);
    pipeline_layout = nullptr;
  }
  if (descriptor_pool) {
    device.destroyDescriptorPool(descriptor_pool);
    descriptor_pool = nullptr;
  }
  if (descriptor_set_layout) {
    device.destroyDescriptorSetLayout(descriptor_set_layout);
    descriptor_set_layout = nullptr;
  }
  if (render_pass) {
    device.destroyRenderPass(render_pass);
    render_pass = nullptr;
  }
}

void GraphicsPipeline::bind(vk::CommandBuffer cmd) const {
  cmd.bindPipeline(vk::PipelineBindPoint::eGraphics, pipeline);
}

void GraphicsPipeline::createRenderPass(vk::Format surface_format) {
  vk::AttachmentDescription color_attachment{
      .format = surface_format,
      .samples = vk::SampleCountFlagBits::e1,
      .loadOp = vk::AttachmentLoadOp::eClear,
      .storeOp = vk::AttachmentStoreOp::eStore,
      .stencilLoadOp = vk::AttachmentLoadOp::eDontCare,
      .stencilStoreOp = vk::AttachmentStoreOp::eDontCare,
      .initialLayout = vk::ImageLayout::eUndefined,
      .finalLayout = vk::ImageLayout::ePresentSrcKHR,
  };

  vk::AttachmentReference color_attachment_ref{
      .attachment = 0,
      .layout = vk::ImageLayout::eColorAttachmentOptimal,
  };

  vk::SubpassDescription subpass{
      .pipelineBindPoint = vk::PipelineBindPoint::eGraphics,
      .colorAttachmentCount = 1,
      .pColorAttachments = &color_attachment_ref,
  };

  vk::SubpassDependency dependency{
      .srcSubpass = vk::SubpassExternal,
      .dstSubpass = 0,
      .srcStageMask = vk::PipelineStageFlagBits::eColorAttachmentOutput,
      .dstStageMask = vk::PipelineStageFlagBits::eColorAttachmentOutput,
      .srcAccessMask = vk::AccessFlagBits::eNone,
      .dstAccessMask = vk::AccessFlagBits::eColorAttachmentWrite,
  };

  vk::RenderPassCreateInfo render_pass_info{
      .attachmentCount = 1,
      .pAttachments = &color_attachment,
      .subpassCount = 1,
      .pSubpasses = &subpass,
      .dependencyCount = 1,
      .pDependencies = &dependency,
  };

  render_pass = device.getDevice().createRenderPass(render_pass_info);
}

void GraphicsPipeline::createDescriptorSetLayout() {
  std::array<vk::DescriptorSetLayoutBinding, 3> layout_bindings = {
      vk::DescriptorSetLayoutBinding{
          .binding = 0,
          .descriptorType = vk::DescriptorType::eUniformBuffer,
          .descriptorCount = config.uniform_buffer_count,
          .stageFlags = vk::ShaderStageFlagBits::eAll,
      },
      {
          .binding = 1,
          .descriptorType = vk::DescriptorType::eStorageBuffer,
          .descriptorCount = config.storage_buffer_count,
          .stageFlags = vk::ShaderStageFlagBits::eAll,
      },
      {
          .binding = 2,
          .descriptorType = vk::DescriptorType::eCombinedImageSampler,
          .descriptorCount = config.texture_count,
          .stageFlags = vk::ShaderStageFlagBits::eAll,
      },
  };
  std::array<vk::DescriptorBindingFlags, layout_bindings.size()> layout_flags = {
      vk::DescriptorBindingFlagBits::ePartiallyBound |
          vk::DescriptorBindingFlagBits::eUpdateAfterBind,
      vk::DescriptorBindingFlagBits::ePartiallyBound |
          vk::DescriptorBindingFlagBits::eUpdateAfterBind,
      vk::DescriptorBindingFlagBits::ePartiallyBound |
          vk::DescriptorBindingFlagBits::eUpdateAfterBind,
  };
  vk::DescriptorSetLayoutBindingFlagsCreateInfoEXT binding_flags{
      .bindingCount = static_cast<std::uint32_t>(layout_flags.size()),
      .pBindingFlags = layout_flags.data(),
  };
  vk::DescriptorSetLayoutCreateInfo layout_info{
      .pNext = &binding_flags,
      .flags = vk::DescriptorSetLayoutCreateFlagBits::eUpdateAfterBindPool,
      .bindingCount = static_cast<std::uint32_t>(layout_bindings.size()),
      .pBindings = layout_bindings.data(),
  };
  descriptor_set_layout = device.getDevice().createDescriptorSetLayout(layout_info);
}

void GraphicsPipeline::createDescriptorPool() {
  std::array<vk::DescriptorPoolSize, 3> pool_sizes = {
      vk::DescriptorPoolSize{
          .type = vk::DescriptorType::eUniformBuffer,
          .descriptorCount = config.uniform_buffer_count,
      },
      {
          .type = vk::DescriptorType::eStorageBuffer,
          .descriptorCount = config.storage_buffer_count,
      },
      {
          .type = vk::DescriptorType::eCombinedImageSampler,
          .descriptorCount = config.texture_count,
      },
  };
  vk::DescriptorPoolCreateInfo pool_info{
      .flags = vk::DescriptorPoolCreateFlagBits::eUpdateAfterBind,
      .maxSets = 1,
      .poolSizeCount = static_cast<std::uint32_t>(pool_sizes.size()),
      .pPoolSizes = pool_sizes.data(),
  };
  descriptor_pool = device.getDevice().createDescriptorPool(pool_info);

  vk::DescriptorSetAllocateInfo alloc_info{
      .descriptorPool = descriptor_pool,
      .descriptorSetCount = 1,
      .pSetLayouts = &descriptor_set_layout,
  };
  descriptor_set = device.getDevice().allocateDescriptorSets(alloc_info)[0];
}

void GraphicsPipeline::createPipeline() {
  auto device = this->device.getDevice();

  std::array<vk::DynamicState, 2> dynamic_states{
      vk::DynamicState::eViewport,
      vk::DynamicState::eScissor,
  };
  vk::PipelineDynamicStateCreateInfo dynamic_state{
      .dynamicStateCount = static_cast<std::uint32_t>(dynamic_states.size()),
      .pDynamicStates = dynamic_states.data(),
  };

  vk::PipelineVertexInputStateCreateInfo vertex_input{
      .vertexBindingDescriptionCount = static_cast<std::uint32_t>(config.vertex_bindings.size()),
      .pVertexBindingDescriptions = config.vertex_bindings.data(),
      .vertexAttributeDescriptionCount =
          static_cast<std::uint32_t>(config.vertex_attributes.size()),
      .pVertexAttributeDescriptions = config.vertex_attributes.data(),
  };

  vk::PipelineInputAssemblyStateCreateInfo input_assembly{
      .topology = vk::PrimitiveTopology::eTriangleList,
      .primitiveRestartEnable = vk::False,
  };

  vk::PipelineViewportStateCreateInfo viewport{
      .viewportCount = 1,
      .scissorCount = 1,
  };

  vk::PipelineRasterizationStateCreateInfo rasterization{
      .depthClampEnable = vk::False,
      .rasterizerDiscardEnable = vk::False,
      .polygonMode = vk::PolygonMode::eFill,
      .cullMode = vk::CullModeFlagBits::eBack,
      .frontFace = vk::FrontFace::eClockwise,
      .depthBiasEnable = vk::False,
      .lineWidth = 1.0f,
  };

  vk::PipelineMultisampleStateCreateInfo multisampling{
      .rasterizationSamples = vk::SampleCountFlagBits::e1,
      .sampleShadingEnable = vk::False,
  };

  vk::PipelineDepthStencilStateCreateInfo depth_stencil;

  vk::PipelineColorBlendAttachmentState blend_attachment{
      .blendEnable = vk::False,
      .colorWriteMask = vk::ColorComponentFlagBits::eR | vk::ColorComponentFlagBits::eG |
                        vk::ColorComponentFlagBits::eB | vk::ColorComponentFlagBits::eA,
  };

  vk::PipelineColorBlendStateCreateInfo color_blending{
      .logicOpEnable = vk::False,
      .attachmentCount = 1,
      .pAttachments = &blend_attachment,
  };

  vk::PushConstantRange push_constants{
      .stageFlags = vk::ShaderStageFlagBits::eVertex,
      .offset = 0,
      .size = config.push_constant_size,
  };

  vk::PipelineLayoutCreateInfo pipeline_layout_info{
      .setLayoutCount = 1,
      .pSetLayouts = &descriptor_set_layout,
      .pushConstantRangeCount = 1,
      .pPushConstantRanges = &push_constants,
  };
  pipeline_layout = device.createPipelineLayout(pipeline_layout_info);

  Shader vertex_shader{config.vertex_shader, ShaderType::VERTEX};
  Shader fragment_shader{config.fragment_shader, ShaderType::FRAGMENT};
  std::array<vk::PipelineShaderStageCreateInfo, 2> shader_stages = {
      vertex_shader.getStageCreateInfo(device),
      fragment_shader.getStageCreateInfo(device),
  };

  vk::GraphicsPipelineCreateInfo pipeline_info{
      .stageCount = static_cast<std::uint32_t>(shader_stages.size()),
      .pStages = shader_stages.data(),
      .pVertexInputState = &vertex_input,
      .pInputAssemblyState = &input_assembly,
      .pViewportState = &viewport,
      .pRasterizationState = &rasterization,
      .pMultisampleState = &multisampling,
      .pDepthStencilState = &depth_stencil,
      .pColorBlendState = &color_blending,
      .pDynamicState = &dynamic_state,
      .layout = pipeline_layout,
      .renderPass = render_pass,
      .subpass = 0,
  };

  auto [res, created] = device.createGraphicsPipeline(nullptr, pipeline_info);

  for (auto& stage : shader_stages) {
    device.destroyShaderModule(stage.module);
  }

  if (res != vk::Result::eSuccess && res != vk::Result::ePipelineCompileRequiredEXT) {
    throw std::runtime_error("Failed to create graphics pipeline");
  }
  pipeline = created;
}

}  // namespace TE
