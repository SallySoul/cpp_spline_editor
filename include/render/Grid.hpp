#ifndef RENDER_GRID_HPP
#define RENDER_GRID_HPP

#include <memory>
#include "util/Shader.h"
#include "shader/src.hpp"
#include "camera/Camera.hpp"

namespace render {

// Grid.hpp
//
// This class provides an X-Y line grid.
// It utilizes a tesselation shader.
// It follows the a common pattern in this code base,
// Constructor + render + gen_imgui interface

class Grid {
public:
  Grid();

  ~Grid();

  void render(camera::Camera const &camera);

  void gen_imgui();

protected:
  glm::mat4 get_object_transform();

  float m_point_size;

  std::unique_ptr<Shader> m_shader;

  int m_divisions;
  float m_length;
  glm::vec3 m_color;

  GLuint m_index_buffer{0U};
  GLuint m_vertex_array{0U};
  GLuint m_vertex_buffer{0U};

  bool m_draw;
};

} // namespace render
#endif
