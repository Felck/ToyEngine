export module TE:Input;

import std;

import GLFW;

import :KeyCodes;

export namespace TE {

class Input {
 public:
  static void init(GLFWwindow* window);
  static bool isKeyPressed(KeyCode keyCode);
  static bool isMouseButtonPressed(MouseCode button);
  static std::pair<float, float> getMousePosition();
  static float getMouseX();
  static float getMouseY();

 private:
  static GLFWwindow* window;
};

}  // namespace TE