export module TE:ImGuiLayer;

import std;

import Vulkan;

import :Layer;
import :Timestep;
import :Events;
import :GraphicsContext;

export namespace TE {

class ImGuiLayer : public Layer {
 public:
  ImGuiLayer(GraphicsContext& ctx);
  ~ImGuiLayer() = default;

  virtual void onAttach() override;
  virtual void onDetach() override;
  virtual void onUpdate(Timestep dt) override;
  virtual void onEvent(Event& e) override;

 private:
  void createRenderPass(const GraphicsContext& ctx);

  GraphicsContext& ctx;
  bool block_events = true;
  vk::DescriptorPool descriptor_pool;
  vk::RenderPass render_pass;
};

}  // namespace TE