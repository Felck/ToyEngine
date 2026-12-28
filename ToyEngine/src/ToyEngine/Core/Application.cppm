export module TE:Application;

import std;

import :Window;
import :LayerStack;
import :Layer;
import :Events;
import :Timestep;

export namespace TE {

class Application {
 public:
  Application();
  virtual ~Application();

  void run();
  void onEvent(Event& e);
  void pushLayer(Layer* layer);
  void pushOverlay(Layer* layer);

  inline Window& getWindow() { return window; }

 private:
  bool onWindowClose(WindowCloseEvent& e);
  bool onFramebufferResize(FramebufferResizeEvent& e);

  Window window;
  LayerStack layerStack;
  bool running = true;
  Timestep lastFrameTime = 0.0f;
};

}  // namespace TE