export module TE:Shader;

import std;

import Vulkan;

export namespace TE {

enum class ShaderType {
  VERTEX,
  FRAGMENT,
  COMPUTE,
};

class Shader {
 public:
  Shader(const std::string& filename, ShaderType type);

  vk::PipelineShaderStageCreateInfo getStageCreateInfo(vk::Device device) const;

 private:
  std::vector<char> code;
  ShaderType type;
};

}  // namespace TE