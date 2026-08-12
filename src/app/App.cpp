#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"

#include <loguru.hpp>

#include "app/App.hpp"
#include "app/WindowConstants.hpp"
#include "shader/src.hpp"
#include "util/Shader.h"
#include "mode_widget/C1Mode.hpp"
#include "mode_widget/C2Mode.hpp"

std::string app_mode_to_string(AppMode::Type mode) {
  switch (mode) {
  case AppMode::C1:
    return "C1";
  case AppMode::C2:
    return "C2";
  }
}

App::App()
    : Window(window_constants::WIDTH, window_constants::HEIGHT, "test", nullptr,
             nullptr) {
  // GLFW boilerplate.
  glfwSetWindowUserPointer(pWindow, this);
  glfwSetCursorPosCallback(pWindow, cursorPosCallback);
  glfwSetFramebufferSizeCallback(pWindow, framebufferSizeCallback);
  glfwSetKeyCallback(pWindow, keyCallback);
  glfwSetMouseButtonCallback(pWindow, mouseButtonCallback);
  glfwSetScrollCallback(pWindow, scrollCallback);

  // Global OpenGL pipeline settings
  glViewport(0, 0, window_constants::WIDTH, window_constants::HEIGHT);
  glPolygonMode(GL_FRONT_AND_BACK, GL_POINT);
  glLineWidth(1.0f);
  glPointSize(1.0f);

  try {
    m_line_geometry_shader = std::make_unique<Shader>(
        shader_src::LINE_GEOMETRY_VERT, shader_src::LINE_GEOMETRY_FRAG);
  } catch (std::runtime_error e) {
    LOG_S(ERROR) << "ERROR COMPILING LINE GEOMETRY SHADER: " << e.what();
    exit(1);
  }

  m_mode = AppMode::C2;
  m_mode_widgets.push_back(std::make_unique<mode_widget::C1Mode>(m_camera));
  m_mode_widgets.push_back(std::make_unique<mode_widget::C2Mode>(m_camera));
}

void App::run() {
  while (!glfwWindowShouldClose(pWindow)) {
    glfwPollEvents();

    // Per-frame logic
    perFrameTimeLogic(pWindow);

    // Handle interface state first
    gen_imgui();

    // Send render commands to OpenGL server
    glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    m_grid.render(m_camera);
    active_mode().render();
    int width;
    int height;
    glfwGetFramebufferSize(pWindow, &width, &height);
    m_gnomon.render(*m_line_geometry_shader, m_camera, width, height);

    // Render imgui last so its on top
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

    // Swap the buffers
    glfwSwapBuffers(pWindow);
  }
}

void App::framebufferSizeCallback(GLFWwindow *, int width, int height) {
  glViewport(0, 0, width, height);
}

void App::cursorPosCallback(GLFWwindow *window, double xpos, double ypos) {
  // Pass event to imgui, if it doesn't want it, continue to our handler
  ImGui_ImplGlfw_CursorPosCallback(window, xpos, ypos);
  ImGuiIO &io = ImGui::GetIO();
  if (io.WantCaptureMouse) {
    return;
  }

  App &app = *reinterpret_cast<App *>(glfwGetWindowUserPointer(window));
  app.m_mouse_pos = {xpos, window_constants::HEIGHT - ypos};
  app.m_camera.cursor_pos_callback(xpos, ypos);
  app.active_mode().cursor_pos_callback();
}

void App::keyCallback(GLFWwindow *window, int key, int scancode, int action,
                      int mods) {
  App &app = *reinterpret_cast<App *>(glfwGetWindowUserPointer(window));

  // Pass event to imgui, if it doesn't want it, continue to our handler
  ImGui_ImplGlfw_KeyCallback(window, key, scancode, action, mods);
  ImGuiIO &io = ImGui::GetIO();
  if (io.WantCaptureMouse) {
    return;
  }
  // Mode switch takes priority
  if (key == GLFW_KEY_1 && action == GLFW_PRESS) {
    app.m_mode = AppMode::C2;
    app.active_mode().reset();
  }

  if (key == GLFW_KEY_3 && action == GLFW_PRESS) {
    app.m_mode = AppMode::C1;
    app.active_mode().reset();
  }

  if (key == GLFW_KEY_4 && action == GLFW_PRESS) {
    app.m_camera.toggle_d();
  }

  app.m_camera.key_callback(key, scancode, action);

  app.active_mode().key_callback(key, scancode, action);
}

void App::mouseButtonCallback(GLFWwindow *window, int button, int action,
                              int mods) {
  // Pass event to imgui, if it doesn't want it, continue to our handler
  ImGui_ImplGlfw_MouseButtonCallback(window, button, action, mods);
  ImGuiIO &io = ImGui::GetIO();
  if (io.WantCaptureMouse) {
    return;
  }

  App &app = *reinterpret_cast<App *>(glfwGetWindowUserPointer(window));
  app.m_camera.mouse_button_callback(button, action, mods);
  app.active_mode().mouse_button_callback(button, action);
}

void App::scrollCallback(GLFWwindow *window, double xoffset, double yoffset) {
  // Pass event to imgui, if it doesn't want it, continue to our handler
  ImGui_ImplGlfw_ScrollCallback(window, xoffset, yoffset);
  ImGuiIO &io = ImGui::GetIO();
  if (io.WantCaptureMouse) {
    return;
  }
}

void App::perFrameTimeLogic(GLFWwindow *) {
  double current_frame = glfwGetTime();
  m_frame_time_elapsed = current_frame - m_last_frame_time;
  m_last_frame_time = current_frame;
}

void App::gen_imgui() {
  ImGui_ImplOpenGL3_NewFrame();
  ImGui_ImplGlfw_NewFrame();
  ImGui::NewFrame();

  ImGui::SetNextWindowPos({0.0, 0.0});
  ImGui::Begin("Homework #2");
  ImGui::Text("Select Mode or Press Number");
  if (ImGui::Button("1: C2")) {
    m_mode = AppMode::C2;
    active_mode().reset();
  }

  ImGui::SameLine();

  if (ImGui::Button("3: C1")) {
    m_mode = AppMode::C1;
    active_mode().reset();
  }
  ImGui::Separator();
  m_camera.gen_imgui();
  ImGui::Separator();
  active_mode().gen_imgui();
  m_camera.gen_settings_imgui();
  m_grid.gen_imgui();
  m_gnomon.gen_imgui();
  if (ImGui::CollapsingHeader("ImGui Settings")) {
    ImGui::Text("IMGUI want mouse capture: %d",
                ImGui::GetIO().WantCaptureMouse);
    ImGui::Text("Mouse Pos: (%f, %f)", m_mouse_pos.x, m_mouse_pos.y);
  }
  ImGui::End();
  ImGui::Render();
}

mode_widget::Mode &App::active_mode() { return *m_mode_widgets[m_mode]; }
