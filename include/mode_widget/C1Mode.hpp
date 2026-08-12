#ifndef MODE_WIDGET_C1MODE_HPP
#define MODE_WIDGET_C1MODE_HPP

#include "mode_widget/Mode.hpp"
#include "util/Shader.h"
#include <memory>

namespace mode_widget {

// C1 Mode
//
// This mode implements problem 3 from the homework.
// To be honest, this file is basicly a copy-paste of C2Mode.cpp,
// I was hoping to pull out a common base class but I ran out of time.
// There are minor changes around
//  * Rendering (different spline shader / patch construction)
//  * User input checks

enum class C1InputState {
  // We're accepting mouse input
  IDLE,

  // Camera is accepting mouse clicks,
  // so we shouldn't here
  CAMERA_LOCK,

  // User is hovering over a point
  HOVER,

  // User is dragging a control point
  DRAGGING,
};
std::string input_state_to_string(C1InputState state);

enum class C1State {
  // We are still adding control points
  ADD_CONTROL_POINTS,

  // Input has been finalized
  FINALIZED_WAITING,
};
std::string c2_state_to_string(C1State state);

class C1Mode : public Mode {
public:
  C1Mode(camera::Camera const &camera);

  ~C1Mode();

  void cursor_pos_callback() override;

  void mouse_button_callback(int button, int action) override;

  void key_callback(int key, int scancode, int action) override;

  void gen_imgui() override;

  void render() override;

  void reset() override;

  void add_point(glm::vec3 pos);

  void save_to_file();

  void load_file();

protected:
  camera::Camera const &m_camera;

  // State machine stuff
  C1InputState m_input_state;
  C1State m_state;
  glm::vec3 m_prev_target_point;
  glm::vec3 m_prev_point;
  int m_selected;
  int m_hover;
  std::string m_error;
  bool m_draw_points;
  bool m_draw_control_line;
  bool m_insert_pressed;
  bool m_delete_pressed;
  bool m_ctrl_pressed;

  // Rendering things
  float m_point_size;
  float m_curve_size;
  float m_line_size;
  int m_divisions;
  glm::vec3 m_default_color;
  glm::vec3 m_select_color;
  glm::vec3 m_hover_color;
  glm::vec3 m_spline_color;
  glm::vec3 m_line_color;
  std::unique_ptr<Shader> m_line_shader;
  std::unique_ptr<Shader> m_control_point_shader;
  std::unique_ptr<Shader> m_catmullrom_shader;
  std::vector<ControlPoint> m_vertices;
  GLuint m_line_index_buffer;
  GLuint m_spline_patch_index_buffer{0U};
  GLuint m_vertex_array{0U};
  GLuint m_vertex_buffer{0U};
};
} // namespace mode_widget
#endif
