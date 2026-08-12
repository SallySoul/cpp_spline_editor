#ifndef CAMERA_CAMERA_HPP
#define CAMERA_CAMERA_HPP

#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>
#include <glm/gtx/quaternion.hpp>

namespace camera {

//
// Camera.hpp
//
// This file contains an implementation of virtual trackball (Arcball).
// I wrote a more comprehensive version of this in Rust
// a number of years back:
// https://github.com/SallySoul/tacit/tree/master/camera/src
//
// This implementation is a translated version of that,
// but with fewer features.

// User can only rotate the camera about the target,
// No panning, zooming, or animation.
enum class State {
  LOCK_2D,
  IDLE_3D,
  INPUT_3D,
  TUMBLE_3D,
};
std::string state_to_string(State state);

// Generate perspective transfrom from view frustrum specifications
glm::mat4 perspective_transform(float near, float far, float left, float right,
                                float bottom, float top);

// Generate perspective transfrom from simpler frustum specifications
glm::mat4 fov_perspective_transform(float field_of_view, float aspect_ratio,
                                    float near, float far);

void mat4_to_imgui_text(glm::mat4 const &m);

/// Arcball camera
class Camera {
public:
  Camera();

  //
  // Camera Mutators
  //

  void cursor_pos_callback(double xpos, double ypos);

  bool mouse_button_callback(int button, int action, int mods);

  void key_callback(int key, int scancode, int action);

  void gen_imgui();

  void gen_settings_imgui();

  void set_2d();

  void set_3d();

  void toggle_d();

  //
  // Const Camera Settings
  //

  // Get camera state as a string
  std::string get_state() const;

  float get_distance() const;

  glm::mat3 get_rotation() const;

  // Get the position of the camera in world coords
  glm::vec3 get_position() const;

  glm::vec3 get_direction() const;

  // Get Camera up (normalized) in world coords
  glm::vec3 get_up() const;

  // Get Camera right (normalized) in world coords
  glm::vec3 get_right() const;

  glm::mat4 get_rotation_transform() const;

  // Move camera to origin, orient up with -y or w/e
  glm::mat4 get_world_to_camera_transform() const;

  // That ^ with perspective
  glm::mat4 get_world_to_clipspace_transform() const;

  // Convert pixel coords to View coords
  glm::vec2 mouse_to_screen() const;

  // From trackball paper, project View Coords onto unit sphere
  glm::vec3 mouse_to_sphere_point() const;

  // Find mouse position of the plane passing through the camera target,
  // with the camera direction as the plane normal.
  glm::vec3 mouse_to_target_plane() const;

protected:
  float m_window_width;
  float m_window_height;
  float m_aspect_ratio;

  State m_state;

  glm::vec3 m_prev_sphere_point;
  glm::dvec2 m_current_mouse_pos;
  glm::vec3 m_current_sphere_point;

  /// How far the camera is from the target in world coordinates
  float m_distance;

  /// The distance from the camera to the near plane of the viewing frustrum
  float m_near;

  /// The distance from the camera to the far plane of the viewing frustrum
  float m_far;

  /// The field of view to use when making the perspective transform
  float m_field_of_view;

  /// How the camera is oriented relative to the target in world coordinates
  glm::fquat m_rotation;
  glm::fquat m_prev_rotation;

  /// Where the camera is pointed
  glm::fvec3 m_target;
};

} // namespace camera
#endif
