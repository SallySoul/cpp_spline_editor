#ifndef SHADER_SRC_HPP
#define SHADER_SRC_HPP

#include <string>

// Shader Source (src)
// We opt to include the shaders in the source file
// This means our executable doesn't have to be run
// from a specific directory or search for shader source files.
//
// Each shader file is included as a string literal.
// Idea from here:
// https://stackoverflow.com/questions/20443560/how-to-practically-ship-glsl-shaders-with-your-c-software

namespace shader_src {

const std::string LINE_GEOMETRY_FRAG =
#include "shader/line_geometry.frag.glsl"
    ;

const std::string LINE_GEOMETRY_VERT =
#include "shader/line_geometry.vert.glsl"
    ;

const std::string GRID_VERT =
#include "shader/grid.vert.glsl"
    ;

const std::string GRID_TESC =
#include "shader/grid.tesc.glsl"
    ;

const std::string GRID_TESE =
#include "shader/grid.tese.glsl"
    ;

const std::string CONTROL_POINT_VERT =
#include "shader/control_point.vert.glsl"
    ;

const std::string CONTROL_POINT_FRAG =
#include "shader/control_point.frag.glsl"
    ;

const std::string BEZIER_VERT =
#include "shader/bezier.vert.glsl"
    ;

const std::string BEZIER_TESC =
#include "shader/bezier.tesc.glsl"
    ;

const std::string BEZIER_TESE =
#include "shader/bezier.tese.glsl"
    ;

const std::string CATMULLROM_TESE =
#include "shader/catmullrom.tese.glsl"
    ;
} // namespace shader_src
#endif
