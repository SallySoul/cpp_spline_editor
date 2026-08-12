#include "render/Grid.hpp"
#include "imgui.h"
#include <loguru.hpp>
#include <glm/glm.hpp>
#include <glm/ext.hpp>
#include <memory>

namespace render {
Grid::Grid() {
  m_point_size = 1.0;

  m_color = glm::vec3(1.0, 1.0, 0.01);

  m_length = 8.0;

  m_divisions = 10;

  m_draw = true;

  std::vector<glm::vec3> vertices = {
      {0.5, 0.5, 0.0},
      {0.5, -0.5, 0.0},
      {-0.5, 0.5, 0.0},
  };

  std::vector<GLuint> indices = {0, 1, 0, 2};

  // Setup index buffer
  glGenBuffers(1, &m_index_buffer);
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_index_buffer);
  glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(GLuint),
               indices.data(), GL_STATIC_DRAW);

  // Setup vertices
  glGenVertexArrays(1, &m_vertex_array);
  glGenBuffers(1, &m_vertex_buffer);
  glBindVertexArray(m_vertex_array);
  glBindBuffer(GL_ARRAY_BUFFER, m_vertex_buffer);
  glEnableVertexAttribArray(0);
  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(glm::vec3),
                        reinterpret_cast<void *>(0));
  glBufferData(GL_ARRAY_BUFFER,
               static_cast<GLsizei>(vertices.size() * sizeof(glm::vec3)),
               vertices.data(), GL_STATIC_DRAW);

  // Unbind buffers
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
  glBindBuffer(GL_ARRAY_BUFFER, 0);
  glBindVertexArray(0);

  // Setup Shader
  try {
    m_shader = std::make_unique<Shader>(
        shader_src::GRID_VERT, shader_src::GRID_TESC, shader_src::GRID_TESE,
        shader_src::LINE_GEOMETRY_FRAG);
  } catch (std::runtime_error e) {
    LOG_S(ERROR) << "ERROR COMPILING GRID SHADER: " << e.what();
    exit(1);
  }
}

Grid::~Grid() {
  glDeleteBuffers(1, &m_index_buffer);
  m_index_buffer = 0U;
  glDeleteVertexArrays(1, &m_vertex_array);
  m_vertex_array = 0U;
  glDeleteBuffers(1, &m_vertex_buffer);
  m_vertex_buffer = 0U;
}

void Grid::render(camera::Camera const &camera) {
  if (!m_draw) {
    return;
  }

  glm::mat4 camera_transform = camera.get_world_to_clipspace_transform();
  glm::mat4 object_transform = get_object_transform();
  glm::mat4 transform = camera_transform * object_transform;

  m_shader->use();
  m_shader->setMat4("transform", transform);
  m_shader->setVec3("color", m_color);
  m_shader->setInt("divisions", m_divisions);

  glPointSize(m_point_size);

  glPatchParameteri(GL_PATCH_VERTICES, 2);

  glBindVertexArray(m_vertex_array);
  glBindBuffer(GL_ARRAY_BUFFER, m_vertex_buffer);
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_index_buffer);
  glDrawElements(GL_PATCHES, 4, GL_UNSIGNED_INT, nullptr);

  glBindVertexArray(0);
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
  glBindBuffer(GL_ARRAY_BUFFER, 0);
}

void Grid::gen_imgui() {
  if (ImGui::CollapsingHeader("Grid Settings")) {
    ImGui::Checkbox("Draw##Grid", &m_draw);
    ImGui::SliderInt("Grid Divisions", &m_divisions, 2, 70);
    ImGui::SliderFloat("Grid Length", &m_length, 1.0, 100.0);
    ImGui::SliderFloat("Stroke Width##Grid", &m_point_size, 1.0, 10.0);
  }
}

glm::mat4 Grid::get_object_transform() {
  return glm::scale(glm::vec3(m_length, m_length, 0.0));
}
} // namespace render
