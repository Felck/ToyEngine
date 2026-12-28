module;

#include <GLFW/glfw3.h>
#include <vulkan/vulkan.h>

export module GLFW;

inline constexpr int TE_GLFW_PRESS = GLFW_PRESS;
inline constexpr int TE_GLFW_RELEASE = GLFW_RELEASE;
inline constexpr int TE_GLFW_REPEAT = GLFW_REPEAT;
inline constexpr int TE_GLFW_CLIENT_API = GLFW_CLIENT_API;
inline constexpr int TE_GLFW_NO_API = GLFW_NO_API;
inline constexpr int TE_GLFW_TRUE = GLFW_TRUE;
inline constexpr int TE_GLFW_FALSE = GLFW_FALSE;

#undef GLFW_PRESS
#undef GLFW_RELEASE
#undef GLFW_REPEAT
#undef GLFW_CLIENT_API
#undef GLFW_NO_API
#undef GLFW_TRUE
#undef GLFW_FALSE

export inline constexpr int GLFW_PRESS = TE_GLFW_PRESS;
export inline constexpr int GLFW_RELEASE = TE_GLFW_RELEASE;
export inline constexpr int GLFW_REPEAT = TE_GLFW_REPEAT;
export inline constexpr int GLFW_CLIENT_API = TE_GLFW_CLIENT_API;
export inline constexpr int GLFW_NO_API = TE_GLFW_NO_API;
export inline constexpr int GLFW_TRUE = TE_GLFW_TRUE;
export inline constexpr int GLFW_FALSE = TE_GLFW_FALSE;

export using GLFWwindow = ::GLFWwindow;
export using GLFWerrorfun = ::GLFWerrorfun;
export using GLFWwindowsizefun = ::GLFWwindowsizefun;
export using GLFWframebuffersizefun = ::GLFWframebuffersizefun;
export using GLFWwindowclosefun = ::GLFWwindowclosefun;
export using GLFWkeyfun = ::GLFWkeyfun;
export using GLFWmousebuttonfun = ::GLFWmousebuttonfun;
export using GLFWscrollfun = ::GLFWscrollfun;
export using GLFWcursorposfun = ::GLFWcursorposfun;

export using ::glfwInit;
export using ::glfwTerminate;
export using ::glfwGetTime;
export using ::glfwPollEvents;
export using ::glfwCreateWindow;
export using ::glfwDestroyWindow;
export using ::glfwWindowHint;
export using ::glfwGetRequiredInstanceExtensions;
export using ::glfwCreateWindowSurface;
export using ::glfwSetErrorCallback;
export using ::glfwSetWindowUserPointer;
export using ::glfwGetWindowUserPointer;
export using ::glfwSetWindowSizeCallback;
export using ::glfwSetFramebufferSizeCallback;
export using ::glfwSetWindowCloseCallback;
export using ::glfwSetKeyCallback;
export using ::glfwSetMouseButtonCallback;
export using ::glfwSetScrollCallback;
export using ::glfwSetCursorPosCallback;
export using ::glfwGetKey;
export using ::glfwGetMouseButton;
export using ::glfwGetCursorPos;
export using ::glfwGetFramebufferSize;
