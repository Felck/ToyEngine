export module TE:SwapChain;

import std;

import GLFW;
import Vulkan;

import :Device;

export namespace TE {

class SwapChain {
 public:
  SwapChain(GLFWwindow* window, const Device& device);
  ~SwapChain();

  void resize();
  void createFramebuffers(vk::RenderPass render_pass);
  void destroyFramebuffers();
  void acquireNextImage(vk::Semaphore acquire_semaphore);
  bool needsResize() const;

  inline vk::SwapchainKHR get() const { return swapchain; }
  inline vk::Format getFormat() const { return format; }
  inline vk::Extent2D getExtent() const { return extent; }
  inline std::uint32_t getImageCount() const { return image_views.size(); }
  inline std::uint32_t getImage() const { return current_image; }
  inline vk::Semaphore getSubmitSemaphore() const { return submit_semaphores[current_image]; }
  inline vk::Framebuffer getFramebuffer() const { return framebuffers[current_image]; }

 private:
  void init();
  void destroy();
  vk::Extent2D computeExtent() const;
  vk::SurfaceFormatKHR selectSurfaceFormat(const std::vector<vk::Format>& preferred);

  GLFWwindow* window;
  const Device& device;
  vk::RenderPass render_pass;
  vk::SwapchainKHR swapchain;
  vk::Format format;
  vk::Extent2D extent;
  std::vector<vk::ImageView> image_views;
  std::vector<vk::Framebuffer> framebuffers;
  std::vector<vk::Semaphore> submit_semaphores;
  std::uint32_t current_image;
};

}  // namespace TE