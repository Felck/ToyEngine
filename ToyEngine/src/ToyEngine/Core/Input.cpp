module;

module TE;

import std;

namespace TE {

GLFWwindow* Input::window = nullptr;

void Input::init(GLFWwindow* window) {
  if (Input::window != nullptr) {
    throw std::runtime_error("Input is already initialized.");
  }
  Input::window = window;
}

bool Input::isKeyPressed(KeyCode keyCode) {
  auto state = glfwGetKey(Input::window, keyCode);
  return state == GLFW_PRESS || state == GLFW_REPEAT;
}

bool Input::isMouseButtonPressed(MouseCode button) {
  auto state = glfwGetMouseButton(Input::window, button);
  return state == GLFW_PRESS;
}

std::pair<float, float> Input::getMousePosition() {
  double xpos, ypos;
  glfwGetCursorPos(Input::window, &xpos, &ypos);
  return {static_cast<float>(xpos), static_cast<float>(ypos)};
}

float Input::getMouseX() {
  auto [x, _] = getMousePosition();
  return x;
}

float Input::getMouseY() {
  auto [_, y] = getMousePosition();
  return y;
}

}  // namespace TE