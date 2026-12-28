export module TE:GraphicsPipeline;

import std;

import Vulkan;
import :Shader;
import :Device;

export namespace TE {

struct GraphicsPipelineConfig {
  std::string vertex_shader;
  std::string fragment_shader;
  std::vector<vk::VertexInputBindingDescription> vertex_bindings;
  std::vector<vk::VertexInputAttributeDescription> vertex_attributes;
  std::uint32_t push_constant_size;
  std::uint32_t uniform_buffer_count;
  std::uint32_t storage_buffer_count;
  std::uint32_t texture_count;
};

class GraphicsPipeline {
 public:
  GraphicsPipeline(const Device& device, vk::Format surface_format,
                   const GraphicsPipelineConfig& config);
  ~GraphicsPipeline();

  GraphicsPipeline(const GraphicsPipeline&) = delete;
  GraphicsPipeline& operator=(const GraphicsPipeline&) = delete;

  void bind(vk::CommandBuffer cmd) const;
  void destroy();

  inline vk::RenderPass getRenderPass() const { return render_pass; }
  inline vk::Pipeline getPipeline() const { return pipeline; }
  inline vk::PipelineLayout getPipelineLayout() const { return pipeline_layout; }
  inline vk::DescriptorSetLayout getDescriptorSetLayout() const { return descriptor_set_layout; }
  inline vk::DescriptorSet getDescriptorSet() const { return descriptor_set; }

 private:
  void createRenderPass(vk::Format surface_format);
  void createDescriptorSetLayout();
  void createDescriptorPool();
  void createPipeline();

  const Device& device;
  GraphicsPipelineConfig config;

  vk::RenderPass render_pass;
  vk::DescriptorSetLayout descriptor_set_layout;
  vk::DescriptorPool descriptor_pool;
  vk::DescriptorSet descriptor_set;
  vk::PipelineLayout pipeline_layout;
  vk::Pipeline pipeline;
};

}  // namespace TE
