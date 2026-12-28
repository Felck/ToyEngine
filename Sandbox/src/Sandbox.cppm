export module SandboxApp;

import std;

import TE;

class MainLayer : public TE::Layer {
 public:
  MainLayer(TE::GraphicsContext& ctx) : Layer("Main"), scene(ctx) {
    textures.emplace_back(ctx, "assets/textures/Mona_Lisa.png", 0);

    const std::vector<TE::VertexArray::VertexType> quad{
        {{0.5, -0.5, 0.0}, {1.0, 0.0}},
        {{0.5, 0.5, 0.0}, {1.0, 0.5}},
        {{-0.5, 0.5, 0.0}, {0.0, 0.5}},
        {{-0.5, -0.5, 0.0}, {0.0, 0.0}},
    };
    const std::vector<std::uint16_t> quad_indices{0, 1, 2, 2, 3, 0};

    mona = scene.add(quad, quad_indices);
    mona2 = scene.add(quad, quad_indices);
  }

  void onUpdate(TE::Timestep dt) {
    if (TE::Input::isKeyPressed(TE::Key::Left)) {
      scene.camera.move(-2.0f * dt, 0.0f, 0.0f);
    }
    if (TE::Input::isKeyPressed(TE::Key::Right)) {
      scene.camera.move(2.0 * dt, 0.0f, 0.0f);
    }
    if (TE::Input::isKeyPressed(TE::Key::Up)) {
      scene.camera.move(0.0f, 2.0 * dt, 0.0f);
    }
    if (TE::Input::isKeyPressed(TE::Key::Down)) {
      scene.camera.move(0.0f, -2.0 * dt, 0.0f);
    }

    spin += dt * glm::radians(90.0f);
    scene.setWorldMatrix(mona, makeWorld(spin, {-0.5f, 0.0f, 0.0f}, 0.5f));
    scene.setWorldMatrix(mona2, makeWorld(-spin, {0.5f, 0.0f, 0.0f}, 0.5f));
    scene.draw();
  }

 private:
  static glm::mat4 makeWorld(float angle, glm::vec3 position, float scale) {
    return glm::translate(glm::mat4(1.0f), position) *
           glm::rotate(glm::mat4(1.0f), angle, glm::vec3(0.0f, 0.0f, 1.0f)) *
           glm::scale(glm::mat4(1.0f), glm::vec3(scale));
  }

  TE::Scene scene;
  std::vector<TE::Texture> textures;
  float spin = 0.0f;
  TE::ObjectHandle mona;
  TE::ObjectHandle mona2;
};

class Sandbox : public TE::Application {
 public:
  Sandbox() {
    auto& ctx = getWindow().getGraphicsContext();
    pushLayer(new MainLayer(ctx));
    pushLayer(new TE::ImGuiLayer(ctx));
  }

  ~Sandbox() {}
};

export std::unique_ptr<TE::Application> createApplication() { return std::make_unique<Sandbox>(); }