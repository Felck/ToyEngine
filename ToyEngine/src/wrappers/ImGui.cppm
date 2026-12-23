module;

#include <GLFW/glfw3.h>
#include <backends/imgui_impl_glfw.h>
#include <backends/imgui_impl_vulkan.h>
#include <imgui.h>
#include <vulkan/vulkan.h>

export module ImGui;

export using ImGuiIO = ::ImGuiIO;
export using ImGuiStyle = ::ImGuiStyle;
export using ImFontAtlas = ::ImFontAtlas;
export using ImGuiContext = ::ImGuiContext;
export using ImDrawData = ::ImDrawData;
export using ImGui_ImplVulkan_InitInfo = ::ImGui_ImplVulkan_InitInfo;

export using ::ImGui_ImplGlfw_InitForVulkan;
export using ::ImGui_ImplGlfw_Shutdown;
export using ::ImGui_ImplGlfw_NewFrame;
export using ::ImGui_ImplVulkan_Init;
export using ::ImGui_ImplVulkan_Shutdown;
export using ::ImGui_ImplVulkan_NewFrame;
export using ::ImGui_ImplVulkan_RenderDrawData;

export namespace ImGui {
using ::ImGui::CreateContext;
using ::ImGui::DestroyContext;
using ::ImGui::GetDrawData;
using ::ImGui::GetIO;
using ::ImGui::NewFrame;
using ::ImGui::Render;
using ::ImGui::ShowDemoWindow;
using ::ImGui::StyleColorsDark;

inline constexpr ImGuiConfigFlags NAV_ENABLE_KEYBOARD = ImGuiConfigFlags_NavEnableKeyboard;
inline constexpr ImGuiConfigFlags DOCKING_ENABLE = ImGuiConfigFlags_DockingEnable;
}  // namespace ImGui