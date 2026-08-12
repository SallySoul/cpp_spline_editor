#include "camera/Camera.hpp"
#include "app/WindowConstants.hpp"
#include <GLFW/glfw3.h>
#include <glm/gtx/string_cast.hpp>
#include <glm/ext/quaternion_trigonometric.hpp>
#include <glm/gtx/quaternion.hpp>
#include <loguru.hpp>
#include "imgui.h"

namespace camera {
std::string state_to_string(State state) {
  switch (state) {
  case State::LOCK_2D:
    return "LOCK_2D";
  case State::IDLE_3D:
    return "IDLE_3D";
  case State::INPUT_3D:
    return "INPUT_3D";
  case State::TUMBLE_3D:
    return "TUMBLE_3D";
  }
}

glm::mat4 perspective_transform(float near, float far, float left, float right,
                                float bottom, float top) {
  float r1c1 = (2.0 * near) / (right - left);
  float r1c3 = (right + left) / (right - left);
  float r2c2 = (2.0 * near) / (top - bottom);
  float r2c3 = (top + bottom) / (top - bottom);
  float r3c3 = -(1.0) / (far - near);
  float r3c4 = -near / (far - near);

  // clang-format off
    return glm::mat4(
        r1c1, 0.0,  0.0,  0.0,
        0.0,  r2c2, 0.0,  0.0,
        r1c3, r2c3, r3c3, -1.0,
        0.0,  0.0,  r3c4, 0.0
    );
  // clang-format on
}

glm::mat4 fov_perspective_transform(float field_of_view, float aspect_ratio,
                                    float near, float far) {
  float top = near * tan(field_of_view / 2.0);
  float bottom = -top;
  float right = top * aspect_ratio;
  float left = -right;
  return perspective_transform(near, far, left, right, bottom, top);
}

void mat4_to_imgui_text(glm::mat4 const &m) {
  for (int row = 0; row < 4; row++) {
    ImGui::Text("| %4.2f, %4.2f, %4.2f, %4.2f |", m[0][row], m[1][row],
                m[2][row], m[3][row]);
  }
}

Camera::Camera() {
  set_2d();

  m_window_height = static_cast<float>(window_constants::HEIGHT);
  m_window_width = static_cast<float>(window_constants::WIDTH);
  m_aspect_ratio = m_window_height / m_window_width;

  m_near = 0.1;

  m_far = 400.0;

  m_prev_rotation = {1.0, 1.0, 1.0, 1.0};

  m_target = {0.0, 0.0, 0.0};
}

std::string Camera::get_state() const { return state_to_string(m_state); }

glm::mat3 Camera::get_rotation() const { return glm::mat3_cast(m_rotation); }

glm::vec3 Camera::get_direction() const {
  glm::vec3 distance = {0.0, 0.0, m_distance};
  return (get_rotation() * distance) / glm::length(distance);
}

glm::vec3 Camera::get_position() const {
  glm::vec3 distance = {0.0, 0.0, m_distance};
  return m_target + get_rotation() * distance;
}

glm::vec3 Camera::get_up() const {
  glm::mat4 camera_transform = get_world_to_camera_transform();
  return glm::vec3(camera_transform[0]);
}

glm::vec3 Camera::get_right() const {
  glm::mat4 camera_transform = get_world_to_camera_transform();
  return glm::vec3(camera_transform[1]);
}

glm::mat4 Camera::get_rotation_transform() const {
  glm::fquat inverse = glm::conjugate(m_rotation);
  return glm::toMat4(inverse);
  // return glm::mat4(glm::inverse(get_rotation()));
}

glm::mat4 Camera::get_world_to_camera_transform() const {
  glm::vec3 inverse_position = -get_position();
  glm::mat4 translation =
      glm::translate(glm::identity<glm::mat4>(), inverse_position);
  glm::mat4 rotation = get_rotation_transform();
  return rotation * translation;
}

glm::mat4 Camera::get_world_to_clipspace_transform() const {
  glm::mat4 camera_transform = get_world_to_camera_transform();
  glm::mat4 perspective_transform =
      fov_perspective_transform(m_field_of_view, m_aspect_ratio, m_near, m_far);
  return perspective_transform * camera_transform;
}

// When dealing with mouse input we need to translate the pixel location into
// screenspace. Screenspace is a rectangle, and it must circumscribe the unit
// circle
// When the screen is square, screen space is [-1, 1]^2
glm::vec2 Camera::mouse_to_screen() const {
  // Part of this transfrom is a scaling operation. We can figure this out by
  // figuring out the radius of the circle in pixels that will map to the radius
  // of the unit circle The radius is either half of self.window_width or
  // window_height depending on which is smaller
  float pixel_radius = m_window_width;
  if (m_window_width >= m_window_height) {
    pixel_radius = m_window_height;
  }
  pixel_radius /= 2.0;

  // The other part of the transform is a translation. The origin in mouse
  // coordinates is the top left corner of the screen. In screen space its the
  // center of the screen. So we are going to need to know the screen center in
  // mouse space
  glm::dvec2 screen_center(m_window_width * 0.5, m_window_height * 0.5);

  // Translate point then scale
  glm::dvec2 screen_point =
      (m_current_mouse_pos - screen_center) / static_cast<double>(pixel_radius);

  // The last part of the transform is inverting the y-axis, since the mouse
  // y-axis and the screen space y-axis are inverted
  screen_point.y *= -1.0;

  return glm::vec2(static_cast<float>(screen_point.x),
                   static_cast<float>(screen_point.y));
}

glm::vec3 Camera::mouse_to_sphere_point() const {
  glm::vec2 screen_point = mouse_to_screen();

  // Now we find point on sphere by clamping to unit circle
  // and finding z component
  float screen_point_radius_squared = glm::dot(screen_point, screen_point);
  // Points on, or mapped to, the circle itself have no z component
  glm::vec3 sphere_point = glm::vec3(
      screen_point / static_cast<float>(sqrt(screen_point_radius_squared)),
      0.0);
  if (screen_point_radius_squared <= 1.0) {
    // Points in the circle get "pushed onto" the sphere
    // The rotation axis extends into the screen, hence the negative
    sphere_point =
        glm::vec3(screen_point, -sqrt(1.0 - screen_point_radius_squared));
  }

  // If we were contraining axis, that would go here

  return sphere_point;
}

glm::vec3 Camera::mouse_to_target_plane() const {
  glm::vec2 screen_point = mouse_to_screen();

  // Using similiar triangles we can scale the screen point onto a plane
  // camera.distance away since we know that the "distance" to the screen plane
  // is defined by the near attribute of our viewing frustrum
  //
  // point_distance / point_screen = distance / near
  // =>
  // point_distance = point_screen * (disance / near)
  float near = 1.0 / tan(m_field_of_view / 2.0);
  glm::vec3 distance_plane_point =
      glm::vec3(screen_point * (m_distance / near), m_distance);

  // Then we need to rotate that point to so that it matches the direction our
  // camera is facing
  glm::vec3 pan_point = get_rotation() * distance_plane_point;

  return pan_point - get_position();
}

void Camera::cursor_pos_callback(double xpos, double ypos) {
  m_current_mouse_pos = glm::dvec2(xpos, ypos);
  m_current_sphere_point = mouse_to_sphere_point();
  if (m_state == State::TUMBLE_3D) {
    glm::vec3 sphere_point = m_current_sphere_point;
    glm::vec3 rotation_axis = glm::cross(m_prev_sphere_point, sphere_point);
    float scalar = glm::dot(m_prev_sphere_point, sphere_point);
    glm::fquat tumble_rotation = glm::fquat(scalar, rotation_axis);
    m_rotation = m_prev_rotation * tumble_rotation;
  }
}

bool Camera::mouse_button_callback(int button, int action, int mods) {
  if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_PRESS &&
      m_state == State::INPUT_3D) {
    m_state = State::TUMBLE_3D;
    m_prev_sphere_point = m_current_sphere_point;
    m_prev_rotation = m_rotation;
  }

  if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_RELEASE &&
      m_state == State::TUMBLE_3D) {
    m_state = State::INPUT_3D;
  }

  return m_state != State::LOCK_2D;
}

void Camera::gen_imgui() {
  ImGui::Text("Camera State: %s", get_state().c_str());

  if (ImGui::Button("2D")) {
    set_2d();
  }

  ImGui::SameLine();

  if (ImGui::Button("3D")) {
    set_3d();
  }

  ImGui::Text("Press 4 to toggle");

  if (m_state == State::IDLE_3D) {
    ImGui::Text("Hold SPACE to unlock camera");
  }
  if (m_state == State::INPUT_3D) {
    ImGui::Text("Left click and drag to tumble");
  }
}

void Camera::gen_settings_imgui() {
  if (ImGui::CollapsingHeader("Camera Settings")) {
    ImGui::SliderFloat("Distance", &m_distance, 1.0, 20.0);
    ImGui::SliderFloat("Field of View", &m_field_of_view, M_PI / 8.0, M_PI);

    if (ImGui::CollapsingHeader("Camera Debug")) {
      glm::vec3 camera_up = get_up();
      glm::vec3 camera_right = get_right();
      glm::vec3 camera_pos = get_position();
      glm::vec3 target_point = mouse_to_target_plane();
      glm::vec3 direction = get_direction();
      glm::vec2 screen_point = mouse_to_screen();

      float up_mag = glm::length(camera_up);
      float right_mag = glm::length(camera_right);
      float pos_mag = glm::length(camera_pos);
      float sp_mag = glm::length(m_current_sphere_point);
      float dir_mag = glm::length(direction);

      glm::mat4 t = get_world_to_clipspace_transform();
      glm::vec4 mod_origin = t * glm::vec4(0.0, 0.0, 0.0, 1.0);

      ImGui::Text("Rotation Q: %s", glm::to_string(m_rotation).c_str());
      ImGui::Text("Camera Up: |%s| = %f", glm::to_string(get_up()).c_str(),
                  up_mag);
      ImGui::Text("Camera Right: |%s| = %f",
                  glm::to_string(get_right()).c_str(), right_mag);
      ImGui::Text("Camera Pos: |%s| = %f", glm::to_string(camera_pos).c_str(),
                  pos_mag);
      ImGui::Text("Direction: |%s| = %f", glm::to_string(direction).c_str(),
                  dir_mag);
      ImGui::Text("Screen Point: %s", glm::to_string(screen_point).c_str());
      ImGui::Text("Sphere Point: |%s| = %f",
                  glm::to_string(m_current_sphere_point).c_str(), sp_mag);
      ImGui::Text("Target Point: %s", glm::to_string(target_point).c_str());
      ImGui::Text("Mod Origin: %s", glm::to_string(mod_origin).c_str());
      ImGui::Text("Clipspace Transform:");
      mat4_to_imgui_text(t);
    }
  }
}

void Camera::set_2d() {
  m_state = State::LOCK_2D;
  m_distance = 5.0;
  m_rotation = glm::angleAxis(static_cast<float>(0), glm::vec3(0.0, 1.0, 0.0));
  m_field_of_view = M_PI / 2.0;
}

void Camera::set_3d() {
  m_state = State::IDLE_3D;
  m_distance = 8.0;
  m_rotation = glm::normalize(
      glm::fquat(0.811271, glm::vec3(0.557941, -0.098841, -0.144124)));

  m_field_of_view = M_PI / 2.0;
}

void Camera::toggle_d() {
  if (m_state == State::LOCK_2D) {
    set_3d();
  } else {
    set_2d();
  }
}

float Camera::get_distance() const { return m_distance; }

void Camera::key_callback(int key, int, int action) {
  if (m_state == State::IDLE_3D && key == GLFW_KEY_SPACE &&
      action == GLFW_PRESS) {
    m_state = State::INPUT_3D;
  }

  if (m_state != State::LOCK_2D && key == GLFW_KEY_SPACE &&
      action == GLFW_RELEASE) {
    m_state = State::IDLE_3D;
  }
}

} // namespace camera
