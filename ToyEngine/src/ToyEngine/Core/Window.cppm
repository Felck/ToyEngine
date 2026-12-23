export module TE:Window;

import std;

import GLFW;

import :Events;
import :GraphicsContext;

export namespace TE {

struct WindowProps {
  std::string Title;
  std::uint32_t Width;
  std::uint32_t Height;

  WindowProps(const std::string& title = "ToyEngine", std::uint32_t width = 1280,
              std::uint32_t height = 720)
      : Title(title), Width(width), Height(height) {}
};

class Window {
 public:
  using EventCallbackFn = std::function<void(Event&)>;

  Window(const WindowProps& props);
  ~Window();

  void onUpdate();

  inline std::uint32_t getWidth() const { return data.width; }
  inline std::uint32_t getHeight() const { return data.height; }

  inline void setEventCallback(const EventCallbackFn& callback) { data.event_callback = callback; }

  inline GLFWwindow* getNativeWindow() const { return window; }

  static std::unique_ptr<Window> create(const WindowProps& props = WindowProps());

 private:
  void init(const WindowProps& props);
  void shutdown();

  struct WindowData {
    std::string title;
    std::uint32_t width, height;

    EventCallbackFn event_callback;
  };

  GLFWwindow* window;
  WindowData data;
  std::unique_ptr<GraphicsContext> graphics_context;
};

}  // namespace TE