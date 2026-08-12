#ifndef MODE_WIDGET_MODE_HPP
#define MODE_WIDGET_MODE_HPP

#include "camera/Camera.hpp"
#include "mode_widget/ControlPoint.hpp"
#include <loguru.hpp>

namespace mode_widget {

// Base class a mode widget.
//
// Each of the modes in the homework is implemented
// against this interface.
class Mode {
public:
  Mode() = default;

  virtual ~Mode() = default;

  // Used to handle cursor movement events
  // Note that if imgui has mouse capture, we won't
  // trigger this callback.
  // Also note that the Camera handles all mouse conversion,
  // so we pass that instead
  virtual void cursor_pos_callback() = 0;

  // Used to mouse button events
  // Note that if imgui has mouse capture, we won't
  // trigger this callback.
  virtual void mouse_button_callback(int button, int action) = 0;

  // Used to handle key events.
  // Note that if imgui has mouse capture, we won't
  // trigger this callback.
  virtual void key_callback(int key, int scancode, int action) = 0;

  // Create ImGui components for this mode widget.
  // This will be called within the context of an
  // existing ImGui context.
  virtual void gen_imgui() = 0;

  // Create draw calls specific to this mode
  // The frame is always cleared.
  virtual void render() = 0;

  // Per homework, switching modes should reset
  virtual void reset() = 0;
};
} // namespace mode_widget
#endif
