#include "mode_widget/C2Mode.hpp"
#include "app/WindowConstants.hpp"
#include "imgui.h"
#include "shader/src.hpp"
#include <loguru.hpp>
#include <glm/glm.hpp>
#include <glm/ext.hpp>
#include <GLFW/glfw3.h>

namespace mode_widget {

std::string input_state_to_string(C2InputState state) {
  switch (state) {
  case C2InputState::IDLE:
    return "IDLE";
  case C2InputState::CAMERA_LOCK:
    return "CAMERA_LOCK";
  case C2InputState::HOVER:
    return "HOVER";
  case C2InputState::DRAGGING:
    return "DRAGGING";
  }
}

std::string c2_state_to_string(C2State state) {
  switch (state) {
  case C2State::ADD_CONTROL_POINTS:
    return "ADD_CONTROL_POINTS";
  case C2State::FINALIZED_WAITING:
    return "FINALIZED_WAITING";
  }
}

C2Mode::C2Mode(camera::Camera const &camera) : m_camera(camera) {
  m_input_state = C2InputState::IDLE;
  m_state = C2State::ADD_CONTROL_POINTS;
  m_point_size = 9.0;
  m_curve_size = 7.0;
  m_line_size = 6.0;
  m_draw_points = true;
  m_draw_control_line = true;
  m_selected = -1;
  m_hover = -1;
  m_insert_pressed = false;
  m_delete_pressed = false;
  m_divisions = 30;

  m_default_color = glm::vec3(1.0, 1.0, 1.0);
  m_hover_color = glm::vec3(120.0 / 256.0, 40.0 / 256.0, 46.0 / 256.0);
  m_select_color = glm::vec3(240.0 / 256.0, 56.0 / 256.0, 96.0 / 256.0);
  m_spline_color = glm::vec3(211.0 / 256.0, 17.0 / 256.0, 140.0 / 256.0);
  m_line_color = glm::vec3(27.0 / 256.0, 6.0 / 256.0, 94.0 / 256.0);

  glGenBuffers(1, &m_spline_patch_index_buffer);
  glGenBuffers(1, &m_line_index_buffer);

  // Setup vertices
  glGenVertexArrays(1, &m_vertex_array);
  glGenBuffers(1, &m_vertex_buffer);
  glBindVertexArray(m_vertex_array);
  glBindBuffer(GL_ARRAY_BUFFER, m_vertex_buffer);

  // Pos attribute
  glEnableVertexAttribArray(0);
  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(ControlPoint),
                        reinterpret_cast<void *>(0));

  // id Attribute
  glEnableVertexAttribArray(1);
  glVertexAttribPointer(1, 1, GL_INT, GL_FALSE, sizeof(ControlPoint),
                        reinterpret_cast<void *>(sizeof(glm::vec3)));

  // Unbind buffers
  glBindBuffer(GL_ARRAY_BUFFER, 0);
  glBindVertexArray(0);

  try {
    m_line_shader = std::make_unique<Shader>(shader_src::LINE_GEOMETRY_VERT,
                                             shader_src::LINE_GEOMETRY_FRAG);
  } catch (std::runtime_error e) {
    LOG_S(ERROR) << "ERROR COMPILING LINE SHADER: " << e.what();
    exit(1);
  }

  try {
    m_control_point_shader = std::make_unique<Shader>(
        shader_src::CONTROL_POINT_VERT, shader_src::CONTROL_POINT_FRAG);
  } catch (std::runtime_error e) {
    LOG_S(ERROR) << "ERROR COMPILING CONTROL POINT SHADER: " << e.what();
    exit(1);
  }

  try {
    m_bezier_shader = std::make_unique<Shader>(
        shader_src::BEZIER_VERT, shader_src::BEZIER_TESC,
        shader_src::BEZIER_TESE, shader_src::LINE_GEOMETRY_FRAG);
  } catch (std::runtime_error e) {
    LOG_S(ERROR) << "ERROR COMPILING BEZIER SHADER: " << e.what();
    exit(1);
  }
}

C2Mode::~C2Mode() {
  glDeleteBuffers(1, &m_spline_patch_index_buffer);
  m_spline_patch_index_buffer = 0U;
  glDeleteVertexArrays(1, &m_vertex_array);
  m_vertex_array = 0U;
  glDeleteBuffers(1, &m_vertex_buffer);
  m_vertex_buffer = 0U;
}

void C2Mode::reset() {
  m_vertices.clear();
  if (m_input_state != C2InputState::CAMERA_LOCK) {
    m_input_state = C2InputState::IDLE;
  }
  m_state = C2State::ADD_CONTROL_POINTS;
  m_error = "";
  m_selected = -1;
  m_hover = -1;
  m_draw_points = true;
  m_draw_control_line = true;
  m_divisions = 30;
}

void C2Mode::gen_imgui() {
  ImGui::Text("C2 Mode");
  ImGui::Text("Input state: %s", input_state_to_string(m_input_state).c_str());
  ImGui::Text("Curve state: %s", c2_state_to_string(m_state).c_str());

  if (m_state == C2State::ADD_CONTROL_POINTS) {
    ImGui::Text("Left click to add point");
    ImGui::Text("Right click to add final point");
  }
  if (m_vertices.size() > 0) {
    ImGui::Text("Left click-and-drag to move point");
  }

  if (!m_error.empty()) {
    ImGui::Text("%s", m_error.c_str());
  }

  if (ImGui::Button("Reset##C2")) {
    reset();
  }

  ImGui::SameLine();

  if (ImGui::Button("Save##C2")) {
    save_to_file();
  }

  ImGui::SameLine();

  if (ImGui::Button("Load##C2")) {
    load_file();
  }

  if (ImGui::CollapsingHeader("C2 Settings")) {
    ImGui::Checkbox("Draw Points##C2", &m_draw_points);
    ImGui::Checkbox("Draw Control Line##C2", &m_draw_control_line);
    ImGui::SliderInt("Divisions##C2", &m_divisions, 3, 50);
    ImGui::SliderFloat("Point Size##C2", &m_point_size, 1.0, 20.0);
    ImGui::SliderFloat("Curve Size##C2", &m_curve_size, 1.0, 20.0);
    ImGui::SliderFloat("Line Size##C2", &m_line_size, 1.0, 20.0);

    if (ImGui::CollapsingHeader("C2 Debug")) {
      if (m_selected >= 0) {
        ImGui::Text("Vertex Selected: %d", m_selected);
      } else {
        ImGui::Text("No Vertex Selected");
      }

      if (m_hover >= 0) {
        ImGui::Text("Vertex hovered: %d", m_hover);
      } else {
        ImGui::Text("No Vertex Hovered");
      }

      ImGui::Text("Ins / I Pressed: %s", m_insert_pressed ? "true" : "false");
      ImGui::Text("Delete Pressed: %s", m_delete_pressed ? "true" : "false");
      ImGui::Text("CTRL Pressed: %s", m_ctrl_pressed ? "true" : "false");
    }
  }
}

void C2Mode::key_callback(int key, int scancode, int action) {
  // Camera Lock
  if (key == GLFW_KEY_SPACE && action == GLFW_PRESS) {
    m_input_state = C2InputState::CAMERA_LOCK;
  }
  if (key == GLFW_KEY_SPACE && action == GLFW_RELEASE) {
    m_input_state = C2InputState::IDLE;
  }

  // Insert Key
  if ((key == GLFW_KEY_INSERT || key == GLFW_KEY_I) && action == GLFW_PRESS) {
    m_insert_pressed = true;
  }
  if ((key == GLFW_KEY_INSERT || key == GLFW_KEY_I) && action == GLFW_RELEASE) {
    m_insert_pressed = false;
  }

  // Del Key
  if ((key == GLFW_KEY_DELETE || key == GLFW_KEY_BACKSPACE) &&
      action == GLFW_PRESS) {
    m_delete_pressed = true;
  }
  if ((key == GLFW_KEY_DELETE || key == GLFW_KEY_BACKSPACE) &&
      action == GLFW_RELEASE) {
    m_delete_pressed = false;
  }

  if ((key == GLFW_KEY_LEFT_CONTROL || key == GLFW_KEY_RIGHT_CONTROL) &&
      action == GLFW_PRESS) {
    m_ctrl_pressed = true;
  }
  if ((key == GLFW_KEY_LEFT_CONTROL || key == GLFW_KEY_RIGHT_CONTROL) &&
      action == GLFW_RELEASE) {
    m_ctrl_pressed = false;
  }
  if (key == GLFW_KEY_S && action == GLFW_PRESS && m_ctrl_pressed) {
    save_to_file();
  }
  if (key == GLFW_KEY_L && action == GLFW_PRESS && m_ctrl_pressed) {
    load_file();
  }
};

void C2Mode::cursor_pos_callback() {
  // Camera is using mouse right now
  if (m_input_state == C2InputState::CAMERA_LOCK) {
    return;
  }

  // User is dragging a point,
  // so we have to update its position,
  // then propagate those changes
  if (m_input_state == C2InputState::DRAGGING) {
    if (m_vertices.size() > 4 && ((m_vertices.size() - 1) % 3 != 0)) {
      m_error = "ERROR: Not enough nodes for repositioning";
      return;
    }
    glm::vec3 target_point = m_camera.mouse_to_target_plane();
    glm::vec3 offset = target_point - m_prev_target_point;
    m_vertices.at(m_selected).pos = m_prev_point + offset;
    int patch_start = vertex_patch_start_index(m_selected);
    if (m_vertices.size() > 1) {
      propagate_patch(patch_start);
    }
    return;
  }

  // Otherwise we do a brute force check
  // for whether the user hovering over a control point
  else {
    m_input_state = C2InputState::IDLE;
    glm::mat4 camera_transform = m_camera.get_world_to_clipspace_transform();
    glm::vec2 mouse_screen_pos = m_camera.mouse_to_screen();
    if (m_hover >= 0 && m_selected != m_hover) {
      m_vertices.at(m_hover).id = 0;
    }

    // Ensures the "radius" for each point is scaled to both
    // * point size
    // * window size
    float rad = (m_point_size + 1.0) / (window_constants::WIDTH);

    // Find NDC coords for each control point,
    // check if its within rad of mouse NCD coords
    for (int i = 0; i < m_vertices.size(); i++) {
      auto &v = m_vertices.at(i);
      glm::vec4 clipspace_point = (camera_transform * glm::vec4(v.pos, 1.0));

      // Divide by w?
      // clipspace transform wasn't doing what I thought it should
      // and this fixed it.
      // Something something clip space and NDC
      glm::vec2 point_screen_pos =
          glm::vec2(clipspace_point.x, clipspace_point.y) / clipspace_point.w;

      // We are hovering a point, update state
      if (glm::length(mouse_screen_pos - point_screen_pos) < rad) {
        // Don't want to change color for already selected vertex
        if (i != m_selected) {
          v.id = 1.0;
        }
        m_hover = i;
        m_input_state = C2InputState::HOVER;
        break;
      }
    }

    // I don't understand it, but this wouldn't work withot this
    if (m_input_state == C2InputState::IDLE) {
      m_hover = -1;
    }
  }
}

void C2Mode::mouse_button_callback(int button, int action) {
  if (m_input_state == C2InputState::CAMERA_LOCK) {
    return;
  }

  if (m_input_state == C2InputState::HOVER &&
      button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_PRESS) {
    if (m_insert_pressed) {
      // Next position;
      glm::vec3 new_pos;
      if (m_hover == 0) {
        if (m_vertices.size() == 1) {
          new_pos = glm::vec3(0.0);
        } else {
          new_pos = (m_vertices[0].pos - m_vertices[1].pos) + m_vertices[0].pos;
        }
      } else {
        new_pos = (m_vertices[m_hover].pos + m_vertices[m_hover - 1].pos) / 2.0;
      }

      m_vertices.emplace(m_vertices.begin() + m_hover, new_pos, -1);

      // Not sure how to interpret new point, just start at P0 and ensure
      // c2 continuity
      propagate_patch(0);
      return;
    }

    if (m_delete_pressed) {
      m_vertices.erase(m_vertices.begin() + m_hover);
      m_input_state = C2InputState::IDLE;
      m_hover = -1;
      return;
    }

    if (m_selected >= 0) {
      m_vertices.at(m_selected).id = 0.0;
    }

    m_selected = m_hover;
    m_hover = -1;
    m_vertices.at(m_selected).id = 2;
    m_input_state = C2InputState::DRAGGING;
    m_prev_point = m_vertices.at(m_selected).pos;
    m_prev_target_point = m_camera.mouse_to_target_plane();
    m_error = "";
    return;
  }

  if (m_input_state == C2InputState::DRAGGING &&
      button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_RELEASE) {
    m_input_state = C2InputState::IDLE;
    return;
  }

  if (m_state == C2State::ADD_CONTROL_POINTS) {
    if (m_input_state == C2InputState::IDLE &&
        button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_PRESS) {
      glm::vec3 target_point = m_camera.mouse_to_target_plane();
      add_segment(target_point);
      m_error = "";
      return;
    }

    if (m_input_state == C2InputState::IDLE &&
        button == GLFW_MOUSE_BUTTON_RIGHT && action == GLFW_PRESS) {
      glm::vec3 target_point = m_camera.mouse_to_target_plane();
      add_point(target_point);
      if ((m_vertices.size() - 1) % 3 != 0 && m_vertices.size() != 1) {
        m_error = "ERROR: Not enough points to finalize";
      } else {
        m_error = "";
        m_state = C2State::FINALIZED_WAITING;
      }
      return;
    }
  }
}

void C2Mode::render() {
  if (m_vertices.empty()) {
    return;
  }

  glm::mat4 camera_transform = m_camera.get_world_to_clipspace_transform();

  // Move Control points to GPU
  glBindVertexArray(m_vertex_array);
  glBindBuffer(GL_ARRAY_BUFFER, m_vertex_buffer);
  glBufferData(GL_ARRAY_BUFFER,
               static_cast<GLsizei>(m_vertices.size() * sizeof(ControlPoint)),
               m_vertices.data(), GL_STATIC_DRAW);

  // Draw control line
  if (m_draw_control_line && m_vertices.size() >= 2) {
    // Create and load index buffer
    std::vector<GLuint> line_indices;
    for (GLuint i = 0; i < m_vertices.size() - 1; i++) {
      line_indices.push_back(i);
      line_indices.push_back(i + 1);
    }
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_line_index_buffer);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, line_indices.size() * sizeof(GLuint),
                 line_indices.data(), GL_STATIC_DRAW);

    m_line_shader->use();
    m_line_shader->setMat4("transform", camera_transform);
    m_line_shader->setVec3("color", m_line_color);
    glPointSize(m_line_size);
    glDrawElements(GL_LINES, line_indices.size(), GL_UNSIGNED_INT, nullptr);
  }

  // Render Spline Patches
  if (m_vertices.size() >= 4) {
    int n_patches = (m_vertices.size() - 1) / 3;
    int n_vertices = n_patches * 3 + 1;

    // We have a flat array of points
    // So we use index buffer to map those indices to patches
    std::vector<GLuint> patch_indices;
    for (GLuint i = 0; i < n_patches; i++) {
      patch_indices.push_back(0 + i * 3);
      patch_indices.push_back(1 + i * 3);
      patch_indices.push_back(2 + i * 3);
      patch_indices.push_back(3 + i * 3);
    }
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_spline_patch_index_buffer);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, patch_indices.size() * sizeof(GLuint),
                 patch_indices.data(), GL_STATIC_DRAW);

    // Draw call for patches
    m_bezier_shader->use();
    m_bezier_shader->setMat4("transform", camera_transform);
    m_bezier_shader->setVec3("color", m_spline_color);
    m_bezier_shader->setInt("divisions", m_divisions);
    glPointSize(m_curve_size);
    glPatchParameteri(GL_PATCH_VERTICES, 4);
    glDrawElements(GL_PATCHES, n_patches * 4, GL_UNSIGNED_INT, nullptr);
  }

  // Render Control Points
  if (m_draw_points) {
    m_control_point_shader->use();
    m_control_point_shader->setMat4("transform", camera_transform);
    m_control_point_shader->setVec3("default_color", m_default_color);
    m_control_point_shader->setVec3("select_color", m_select_color);
    m_control_point_shader->setVec3("hover_color", m_hover_color);
    glPointSize(m_point_size);
    glDrawArrays(GL_POINTS, 0, m_vertices.size());

    // Unbind buffers
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
  }
}

void C2Mode::add_point(glm::vec3 pos) { m_vertices.emplace_back(pos, -1); }

// Two splines,
// [P0, P1, P2, P3], [P3, P4, P5, P6]
// C1 continuity: P4 = 2 P3 - P2
// C2 continuity: P5 = P1 + 4(P3 - P2)
void C2Mode::add_segment(glm::vec3 pos) {
  add_point(pos);

  // When we add P_3
  // We also add P_4, P_5
  if (m_vertices.size() > 3) {
    int p3_i = m_vertices.size() - 1;
    glm::vec3 const &p3 = m_vertices.at(p3_i).pos;
    glm::vec3 const &p2 = m_vertices[p3_i - 1].pos;
    glm::vec3 const &p1 = m_vertices[p3_i - 2].pos;
    glm::vec3 p4 = 2.0 * p3 - p2;
    glm::vec3 p5 = p1 + 4.0 * (p3 - p2);
    add_point(p4);
    add_point(p5);
  }
}

// Left handed,
// ie. we prefer the lower patch for data points
int C2Mode::vertex_patch_start_index(int vertex_id) {
  if (vertex_id == m_vertices.size() - 1) {
    return vertex_id - 3;
  }
  int patch = vertex_id / 3;
  int start_index = patch * 3;
  return start_index;
}

void C2Mode::propagate_patch(int start_index) {
  int end_index = start_index + 3;

  // Propagate "up" first
  int p4_i = end_index + 1;
  int j = 0;
  while (p4_i < m_vertices.size() - 2) {
    int p1_i = p4_i - 3;
    int p2_i = p4_i - 2;
    int p3_i = p4_i - 1;
    int p5_i = p4_i + 1;
    glm::vec3 const &p3 = m_vertices.at(p3_i).pos;
    glm::vec3 const &p2 = m_vertices.at(p2_i).pos;
    glm::vec3 const &p1 = m_vertices.at(p1_i).pos;
    glm::vec3 p4 = 2.0 * p3 - p2;
    glm::vec3 p5 = p1 + 4.0 * (p3 - p2);
    m_vertices.at(p4_i).pos = p4;
    m_vertices.at(p5_i).pos = p5;
    p4_i += 3;
    j += 1;
  }

  p4_i = start_index - 1;
  int k = 0;
  while (p4_i > 1) {
    int p1_i = p4_i + 3;
    int p2_i = p4_i + 2;
    int p3_i = p4_i + 1;
    int p5_i = p4_i - 1;
    glm::vec3 const &p3 = m_vertices.at(p3_i).pos;
    glm::vec3 const &p2 = m_vertices.at(p2_i).pos;
    glm::vec3 const &p1 = m_vertices.at(p1_i).pos;
    glm::vec3 p4 = 2.0 * p3 - p2;
    glm::vec3 p5 = p1 + 4.0 * (p3 - p2);
    m_vertices.at(p4_i).pos = p4;
    m_vertices.at(p5_i).pos = p5;
    p4_i -= 3;
    k += 1;
  }
}

void C2Mode::save_to_file() {
  bool is_2d = true;
  if (m_camera.get_state() != "LOCK_2D") {
    is_2d = false;
  }
  LOG_S(INFO) << "Save C2 to file, 2d: " << is_2d;

  std::ofstream ofs("etc/config.txt");
  if (!ofs.is_open()) {
    m_error = "ERROR: Failed to save to etc/config.txt";
    return;
  }
  ofs << (is_2d ? 2 : 3) << " 2 " << m_vertices.size() << "\n";
  for (auto const &v : m_vertices) {
    if (is_2d) {
      ofs << v.pos.x << " " << v.pos.y << "\n";
    } else {
      ofs << v.pos.x << " " << v.pos.y << " " << v.pos.z << "\n";
    }
  }
  ofs.flush();
  ofs.close();
  m_error = "";
}

void C2Mode::load_file() {
  LOG_S(INFO) << "load file";
  std::ifstream ifs("etc/config.txt");
  if (!ifs.is_open()) {
    m_error = "ERROR: Failed to load from etc/config.txt";
    return;
  }

  int d;
  int t;
  int n;
  ifs >> d >> t >> n;

  bool is_2d = true;
  if (d == 3) {
    is_2d = false;
  }

  if (t != 2) {
    m_error = "ERROR: Cannot load C1 spline in C2 Mode";
    ifs.close();
    return;
  }

  reset();
  m_state = C2State::FINALIZED_WAITING;

  for (int i = 0; i < n; i++) {
    if (is_2d) {
      double x, y;
      ifs >> x >> y;
      add_point(glm::vec3(x, y, 0.0));
    } else {
      double x, y, z;
      ifs >> x >> y >> z;
      add_point(glm::vec3(x, y, z));
    }
  }

  ifs.close();
  m_error = "";
}

} // namespace mode_widget
