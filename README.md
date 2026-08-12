# HW2

Russell Bentley

116496418

rbentley@cs.stonybrook.edu

## Overview

- Implemented a sample modern OpenGL program with GLFW as the windowing toolkit. 
- Implemented a C2 continuous peice-wise cubic bezier curve editor (See `include\mode_widget\C2Mode.hpp`)
  + Uses Tesselation shader (See `include\shader\bezier.tese.glsl`)
- Implemented a Catmull-Rom C1 continuous curve editor (See `include\mode_widgets\C1Mode.hpp`)
  + Uses Tesselation shader (See `include\shader\catmullrom.tese.glsl`)
- Implemented an virtual track ball camera (See `include\camera\Camera.hpp`
  + 2D mode fixes camera position, but all calculations are always done in 3D
- Implemented additional visual aids (See `include\render\Grid.hpp` and `include\render\Gnomon.hpp`) 
- Implemented GUI using IMGUI
  + Provide feedback about application state and possible user input
  + Provide additional inputs and settings

## Compile & Run

- C/C++ Version (Run inside `cpp/`): 
```bash
mkdir build
cd build
cmake -DMAKE_BUILD_TYPE=Release ..
make 
cd ..
./build/hw2
```

## Features Implemented

Check all features implemented with "x" in "[ ]"s. 
Features or parts left unchecked here won't be graded! 

- [x] 1. One Segment of Cubic Bezier Spline
- [x] 2. Piecewise C(2) Cubic Bezier Spline
  - [x] Base Spline Creation And Display
  - [x] Control Node Dragging
  - [x] Control Node Insertion
  - [x] Control Node Deletion
  - [x] Save to File
  - [x] Load from File
- [x] 3. Catmull-Rom Spline
  - [x] Base Spline Creation And Display
  - [x] Interpolation Point Dragging
  - [x] Interpolation Point Insertion
  - [x] Interpolation Point Deletion
  - [x] Save to File
  - [x] Load from File
- [x] 4. Extension to 3D (BONUS)
  - [x] Tracking Ball
  - [x] One Segment of Cubic Bezier Spline
  - [x] Piecewise C(2) Bezier Spline
  - [x] Catmull-Rom Spline

## Usage
- Control point color should change based on selection.
  However I tried this project on two machines and this feature didn't work on one of them.
  I attached screenshots to my report.

- Pressing 4 toggles 2D to 3D mode.
- In 3D mode, press and hold space bar to use the camera.
- With space bar held, you can click and drag the screen to tumble the camera.
- Otherwise all interactions are the same in 3D mode.
- Points are added and moved in 3D relative to the target plane 
  (which passes through the origin, and is normal to the camera direction)

- Inserting Nodes into an existing curve in C2 mode is not well defined.
  I propagate c2 continuity starting at whatever the new P0 is, 
  but this will change previous interpolation points into control points and vice versa,
  making it not very useful.

- The key inputs (like 1 and 3 for switching modes) won't trigger if the user
  is hovering over the imgui window

- One small deviation from the assignment: Saving in 2D mode does remove any z-axis data, 
  and saves in world coordinates not NDC coords.

- Also, each mode can only load files for that mode.
  I.e. Saving a Catmull-rom spline, then trying to load it in C2 editor won't work. 
  It won't crash though and ImGui will explain the issue.


