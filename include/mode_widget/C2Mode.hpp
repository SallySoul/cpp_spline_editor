#ifndef MODE_WIDGET_C2MODE_HPP
#define MODE_WIDGET_C2MODE_HPP

#include "mode_widget/Mode.hpp"
#include "util/Shader.h"
#include <memory>

namespace mode_widget {

// C2 Mode
//
// This mode implements programming problems 1 and 2 from the assignment
// Its a somewhat complex state machine
//
// First, there's the inputs state which determines how we handle mouse input
// i.e. If the camera is in 3D mode and accepting mouse, we lockout from curve
// editing.
//
// Then there's whether we're adding points still or are finalized
//
// In general, this mode maintains a vector of ControlPoints,
// (See `include/mode_widget/ControlPoint.hpp`)
//
// Every render operation, these control points are moved the gpu.
// This becomes our vertex buffer for
//  * Drawing Points
//  * Drawing Control Line
//  * Drawing Curve
// Index buffers are used to create spline patches, and line segments.

enum class C2InputState {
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
std::string input_state_to_string(C2InputState state);

enum class C2State {
  // We are still adding control points
  ADD_CONTROL_POINTS,

  // Input has been finalized
  FINALIZED_WAITING,
};
std::string c2_state_to_string(C2State state);

class C2Mode : public Mode {
public:
  C2Mode(camera::Camera const &camera);

  ~C2Mode();

  void cursor_pos_callback() override;

  void mouse_button_callback(int button, int action) override;

  void key_callback(int key, int scancode, int action) override;

  void gen_imgui() override;

  void render() override;

  void reset() override;

  void add_point(glm::vec3 pos);

  void add_segment(glm::vec3 pos);

  int vertex_patch_start_index(int vertex_id);

  void propagate_patch(int start_index);

  void save_to_file();

  void load_file();

protected:
  camera::Camera const &m_camera;

  // State machine stuff
  C2InputState m_input_state;
  C2State m_state;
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
  std::unique_ptr<Shader> m_bezier_shader;
  std::vector<ControlPoint> m_vertices;
  GLuint m_line_index_buffer;
  GLuint m_spline_patch_index_buffer{0U};
  GLuint m_vertex_array{0U};
  GLuint m_vertex_buffer{0U};
};
} // namespace mode_widget
#endif
