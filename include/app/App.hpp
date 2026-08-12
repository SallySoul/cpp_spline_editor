#ifndef APP_HPP
#define APP_HPP

#include <memory>
#include <vector>

#include <glm/glm.hpp>

#include "app/Window.h"
#include "util/Shader.h"
#include "mode_widget/Mode.hpp"
#include "render/Gnomon.hpp"
#include "render/Grid.hpp"
#include "camera/Camera.hpp"
#include "mode_widget/Mode.hpp"

class Shader;

class AppMode {
public:
  enum Type {
    C1 = 0,
    C2 = 1,
  };
};
std::string app_mode_to_string(AppMode::Type mode);

// App
//
// This class is our main handle,
// * owns the mode operations
// * callbacks for glfw
// * is the window
class App : private Window {
public:
  App();

  void run();

protected:
  // GLFW callbacks.
  static void framebufferSizeCallback(GLFWwindow *, int, int);
  static void cursorPosCallback(GLFWwindow *, double, double);
  static void keyCallback(GLFWwindow *, int, int, int, int);
  static void mouseButtonCallback(GLFWwindow *, int, int, int);
  static void scrollCallback(GLFWwindow *, double, double);

  // Compute elapsed time
  void perFrameTimeLogic(GLFWwindow *);

  // Generate ImGUI
  // Since this in an immediate mode GUI, this is
  // where we handle GUI user input as well
  void gen_imgui();

  // Get the active mode,
  // Line, Polygon, Ellipse, or Polynomial like in the homework
  mode_widget::Mode &active_mode();

  std::unique_ptr<Shader> m_line_geometry_shader;

  AppMode::Type m_mode;
  std::vector<std::unique_ptr<mode_widget::Mode>> m_mode_widgets;

  // Frontend GUI
  double m_frame_time_elapsed;
  double m_last_frame_time;

  glm::dvec2 m_mouse_pos;

  render::Gnomon m_gnomon;
  render::Grid m_grid;
  camera::Camera m_camera;
};

#endif // APP_H
