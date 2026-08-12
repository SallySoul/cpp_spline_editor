#ifndef MODE_WIDGET_CONTROLPOINT_HPP
#define MODE_WIDGET_CONTROLPOINT_HPP

namespace mode_widget {

// Control Point object we pass to shaders
struct ControlPoint {
  glm::vec3 pos;
  int id;

  ControlPoint(glm::vec3 a_pos, int a_id) : pos(a_pos), id(a_id) {}
};
} // namespace mode_widget

#endif
