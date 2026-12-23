module;

module TE;

import std;

namespace TE {

Application* Application::instance = nullptr;

Application::Application() {
  instance = this;
  window = Window::create();
  window->setEventCallback([this](Event& e) { onEvent(e); });
  Input::init(window->getNativeWindow());
}

Application::~Application() { GraphicsContext::get().getDevice().waitIdle(); }

void Application::run() {
  while (running) {
    Timestep time = glfwGetTime();
    Timestep delta_time = time - lastFrameTime;
    lastFrameTime = time;

    window->onUpdate();

    GraphicsContext::get().beginFrame();
    for (auto layer : layerStack) {
      layer->onUpdate(delta_time);
    }
    GraphicsContext::get().endFrame();
  }
}

void Application::onEvent(Event& e) {
  e.dispatch<WindowCloseEvent>([this](WindowCloseEvent& e) { return onWindowClose(e); });

  for (auto it = layerStack.rbegin(); it != layerStack.rend(); ++it) {
    if (e.handled) {
      break;
    }
    (*it)->onEvent(e);
  }
}

void Application::pushLayer(Layer* layer) { layerStack.pushLayer(layer); }

void Application::pushOverlay(Layer* layer) { layerStack.pushOverlay(layer); }

bool Application::onWindowClose([[maybe_unused]] WindowCloseEvent& e) {
  running = false;
  return true;
}

}  // namespace TE