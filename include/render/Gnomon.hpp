#ifndef RENDER_GNOMON_HPP
#define RENDER_GNOMON_HPP

#include <memory>
#include <loguru.hpp>
#include <glm/glm.hpp>
#include <glm/ext.hpp>
#include <glm/ext/matrix_float4x4.hpp>
#include <glm/ext/matrix_transform.hpp>
#include <glm/gtx/string_cast.hpp>
#include "camera/Camera.hpp"
#include "app/WindowConstants.hpp"
#include "util/Shader.h"

namespace render {

// Gnomon.hpp
//
// This class provides a colored axis in
// lower corner of the screen.
// This is a useful reference for the camera position
// Though maybe less useful without panning and zooming.
// This was the first class I wrote for This
// homework, so it was useful for that alone.
// Follows Constructor + render + gen_imgui interface
class Gnomon {
public:
  Gnomon();

  ~Gnomon();

  void render(Shader &shader, camera::Camera const &camera, int width,
              int height);

  void gen_imgui();

protected:
  bool m_draw;
  float m_point_size;

  // Colors for the three gnomon axis
  glm::vec3 m_x_color;
  glm::vec3 m_y_color;
  glm::vec3 m_z_color;

  // Portion of Viewport for each axis;
  float m_axis_proportion;

  // Corner View Details
  int m_view_height;
  int m_view_width;
  float m_view_aspect_ratio;

  float angle = 0.0;

  // vertex buffers
  GLuint m_index_buffer{0U};
  GLuint m_x_vertex_array{0U};
  GLuint m_x_vertex_buffer{0U};
  GLuint m_y_vertex_array{0U};
  GLuint m_y_vertex_buffer{0U};
  GLuint m_z_vertex_array{0U};
  GLuint m_z_vertex_buffer{0U};
};

} // namespace render
#endif
