#include "render/Gnomon.hpp"
#include "imgui.h"
#include <loguru.hpp>
#include <glm/glm.hpp>
#include <glm/ext.hpp>
#include <memory>

namespace render {
Gnomon::Gnomon() {
  m_draw = true;
  m_point_size = 4.0;

  m_x_color = {1.0, 0.0, 0.0};
  m_y_color = {0.0, 1.0, 0.0};
  m_z_color = {0.0, 0.0, 1.0};

  m_axis_proportion = 1.0 / 3.0;
  m_view_height = 100;
  m_view_width = 100;
  m_view_aspect_ratio =
      static_cast<float>(m_view_height) / static_cast<float>(m_view_width);

  std::vector<glm::vec3> x_vertices = {
      {0.0, 0.0, 0.0},
      {m_axis_proportion, 0.0, 0.0},
      {1.0, 0.0, 0.0},
      {m_axis_proportion, m_axis_proportion, 0.0},
      {m_axis_proportion, 0.0, m_axis_proportion},
  };

  std::vector<glm::vec3> y_vertices = {
      {0.0, 0.0, 0.0},
      {0.0, m_axis_proportion, 0.0},
      {0.0, 1.0, 0.0},
      {m_axis_proportion, m_axis_proportion, 0.0},
      {0.0, m_axis_proportion, m_axis_proportion},
  };

  std::vector<glm::vec3> z_vertices = {
      {0.0, 0.0, 0.0},
      {0.0, 0.0, m_axis_proportion},
      {0.0, 0.0, 1.0},
      {m_axis_proportion, 0.0, m_axis_proportion},
      {0.0, m_axis_proportion, m_axis_proportion},
  };

  std::vector<GLuint> vertex_indices = {0, 1, 1, 2, 1, 3, 1, 4};

  // Setup index buffer
  glGenBuffers(1, &m_index_buffer);
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_index_buffer);
  glBufferData(GL_ELEMENT_ARRAY_BUFFER, vertex_indices.size() * sizeof(GLuint),
               vertex_indices.data(), GL_STATIC_DRAW);

  // Setup x vertices
  glGenVertexArrays(1, &m_x_vertex_array);
  glGenBuffers(1, &m_x_vertex_buffer);
  glBindVertexArray(m_x_vertex_array);
  glBindBuffer(GL_ARRAY_BUFFER, m_x_vertex_buffer);
  glEnableVertexAttribArray(0);
  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(glm::vec3),
                        reinterpret_cast<void *>(0));
  glBufferData(GL_ARRAY_BUFFER,
               static_cast<GLsizei>(x_vertices.size() * sizeof(glm::vec3)),
               x_vertices.data(), GL_STATIC_DRAW);

  // Setup y vertices
  glGenVertexArrays(1, &m_y_vertex_array);
  glGenBuffers(1, &m_y_vertex_buffer);
  glBindVertexArray(m_y_vertex_array);
  glBindBuffer(GL_ARRAY_BUFFER, m_y_vertex_buffer);
  glEnableVertexAttribArray(0);
  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(glm::vec3),
                        reinterpret_cast<void *>(0));
  glBufferData(GL_ARRAY_BUFFER,
               static_cast<GLsizei>(y_vertices.size() * sizeof(glm::vec3)),
               y_vertices.data(), GL_STATIC_DRAW);

  // Setup z vertices
  glGenVertexArrays(1, &m_z_vertex_array);
  glGenBuffers(1, &m_z_vertex_buffer);
  glBindVertexArray(m_z_vertex_array);
  glBindBuffer(GL_ARRAY_BUFFER, m_z_vertex_buffer);
  glEnableVertexAttribArray(0);
  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(glm::vec3),
                        reinterpret_cast<void *>(0));
  glBufferData(GL_ARRAY_BUFFER,
               static_cast<GLsizei>(z_vertices.size() * sizeof(glm::vec3)),
               z_vertices.data(), GL_STATIC_DRAW);

  // Unbind buffers
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
  glBindBuffer(GL_ARRAY_BUFFER, 0);
  glBindVertexArray(0);
}

Gnomon::~Gnomon() {
  glDeleteBuffers(1, &m_index_buffer);
  m_index_buffer = 0U;
  glDeleteVertexArrays(1, &m_x_vertex_array);
  m_x_vertex_array = 0U;
  glDeleteBuffers(1, &m_x_vertex_buffer);
  m_x_vertex_buffer = 0U;
  glDeleteVertexArrays(1, &m_y_vertex_array);
  m_y_vertex_array = 0U;
  glDeleteBuffers(1, &m_y_vertex_buffer);
  m_y_vertex_buffer = 0U;
  glDeleteVertexArrays(1, &m_z_vertex_array);
  m_z_vertex_array = 0U;
  glDeleteBuffers(1, &m_z_vertex_buffer);
  m_z_vertex_buffer = 0U;
}

// Gnomon messes with viewport size
// so we want to reset that after.
// macOs windows with scaling are funky.
// So refer to glfw for actual buffer size
// But we need the window object, so lets just pass that in
void Gnomon::render(Shader &shader, camera::Camera const &camera, int width,
                    int height) {
  if (!m_draw) {
    return;
  }

  // Make transform
  // glm::mat4 object_transform = glm::translate(glm::mat4(), {0.0, 0.0, 0.5})
  // * glm::scale(glm::mat4(), {0.2, 0.2, 0.2}); glm::mat4 object_transform =
  // glm::mat4(1.0);
  // glm::mat4 object_transform = camera.get_rotation_transform() *
  // glm::scale(glm::mat4(1.0), {0.5, 0.5, 0.5});
  glm::mat4 object_transform = camera.get_rotation_transform();

  // glm::mat4 object_transform = camera.get_world_to_clipspace_transform();

  glViewport(0, 0, m_view_width, m_view_height);

  shader.use();
  shader.setMat4("transform", object_transform);
  shader.setVec3("color", m_x_color);

  glPointSize(m_point_size);

  glBindVertexArray(m_x_vertex_array);
  glBindBuffer(GL_ARRAY_BUFFER, m_x_vertex_buffer);
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_index_buffer);
  glDrawElements(GL_LINES, 8, GL_UNSIGNED_INT, nullptr);

  shader.setVec3("color", m_y_color);
  glBindVertexArray(m_y_vertex_array);
  glBindBuffer(GL_ARRAY_BUFFER, m_y_vertex_buffer);
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_index_buffer);
  glDrawElements(GL_LINES, 8, GL_UNSIGNED_INT, nullptr);

  shader.setVec3("color", m_z_color);
  glBindVertexArray(m_z_vertex_array);
  glBindBuffer(GL_ARRAY_BUFFER, m_z_vertex_buffer);
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_index_buffer);
  glDrawElements(GL_LINES, 8, GL_UNSIGNED_INT, nullptr);

  glBindVertexArray(0);
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
  glBindBuffer(GL_ARRAY_BUFFER, 0);

  glViewport(0, 0, width, height);
}

void Gnomon::gen_imgui() {
  if (ImGui::CollapsingHeader("Gnomon Settings")) {
    ImGui::Checkbox("Draw##Gnomon", &m_draw);
    ImGui::SliderFloat("Stroke Width##Gnomon", &m_point_size, 1.0, 10.0);
  }
}
} // namespace render
