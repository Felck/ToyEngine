# ToyEngine

file(GLOB_RECURSE TE_SOURCE CONFIGURE_DEPENDS src/*.cpp )
file(GLOB_RECURSE TE_MODULES CONFIGURE_DEPENDS src/*.cppm )
add_library(toyengine STATIC ${TE_SOURCE})

# vulkan

find_package(Vulkan REQUIRED)
target_compile_definitions(toyengine PRIVATE
    VULKAN_HPP_NO_CONSTRUCTORS
    VULKAN_HPP_DISPATCH_LOADER_DYNAMIC=1
    VULKAN_HPP_CXX_MODULE_EXPERIMENTAL_WARNING=
    $<$<CONFIG:Debug>:ENABLE_VALIDATION_LAYERS>
)
target_link_libraries(toyengine Vulkan::Vulkan)

# vma

set_source_files_properties(
  "src/vendor-impl/vma.cpp"
  PROPERTIES
  COMPILE_FLAGS "-w"
)
add_subdirectory(vendor/vma)
target_link_libraries(toyengine GPUOpen::VulkanMemoryAllocator)

# GLFW

set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(GLFW_INSTALL OFF CACHE BOOL  "" FORCE)
set(GLFW_VULKAN_STATIC ON CACHE BOOL  "" FORCE)

target_compile_definitions(toyengine PRIVATE GLFW_INCLUDE_VULKAN)

add_subdirectory(vendor/GLFW)
target_compile_options(glfw PRIVATE -w) # disable warnings for glfw build
target_link_libraries(toyengine glfw)


# ImGui

set(IMGUI_DIR "vendor/ImGui")
file(GLOB IMGUI_SOURCE  ${IMGUI_DIR}/*.cpp)
add_library(imgui STATIC ${IMGUI_SOURCE} ${IMGUI_DIR}/backends/imgui_impl_glfw.cpp ${IMGUI_DIR}/backends/imgui_impl_vulkan.cpp)
target_include_directories(imgui PUBLIC ${IMGUI_DIR})
target_link_libraries(imgui glfw Vulkan::Vulkan)
target_link_libraries(toyengine imgui)

# glm

add_subdirectory(vendor/glm)
target_compile_definitions(toyengine PRIVATE
    GLM_FORCE_DEPTH_ZERO_TO_ONE
    GLM_FORCE_LEFT_HANDED
    GLM_FORCE_DEFAULT_ALIGNED_GENTYPES
    GLM_GTC_INLINE_NAMESPACE
)
target_link_libraries(toyengine glm)

# stb

target_include_directories(toyengine PRIVATE ${CMAKE_CURRENT_LIST_DIR}/vendor/stb)

# C++20 modules

target_sources(toyengine PUBLIC
  FILE_SET cxx_modules
  TYPE CXX_MODULES
  BASE_DIRS ${CMAKE_CURRENT_SOURCE_DIR} ${Vulkan_INCLUDE_DIRS}
  FILES ${TE_MODULES}
        ${Vulkan_INCLUDE_DIRS}/vulkan/vulkan.cppm
        ${CMAKE_CURRENT_SOURCE_DIR}/vendor/glm/glm/glm.cppm
)
