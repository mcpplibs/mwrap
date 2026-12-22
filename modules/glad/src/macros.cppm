// mcpplibs.mwrap.glad.macros — the macros of the headers that are values or computations, under
// their original names in mcpplibs::mwrap::glad::macros (a named module cannot export a macro).
// Review every line: a macro that is not a constant expression needs `inline const`, one
// that is not a value at all moves to [skip] in surface.toml with its reason.
module;
#include <glad/glad.h>

namespace mwrap_glad_capture {
inline constexpr auto value_GL_ACTIVE_ATTRIBUTES = (GL_ACTIVE_ATTRIBUTES);
inline constexpr auto value_GL_ACTIVE_ATTRIBUTE_MAX_LENGTH = (GL_ACTIVE_ATTRIBUTE_MAX_LENGTH);
inline constexpr auto value_GL_ACTIVE_PROGRAM = (GL_ACTIVE_PROGRAM);
inline constexpr auto value_GL_ACTIVE_SUBROUTINES = (GL_ACTIVE_SUBROUTINES);
inline constexpr auto value_GL_ACTIVE_SUBROUTINE_MAX_LENGTH = (GL_ACTIVE_SUBROUTINE_MAX_LENGTH);
inline constexpr auto value_GL_ACTIVE_SUBROUTINE_UNIFORMS = (GL_ACTIVE_SUBROUTINE_UNIFORMS);
inline constexpr auto value_GL_ACTIVE_SUBROUTINE_UNIFORM_LOCATIONS = (GL_ACTIVE_SUBROUTINE_UNIFORM_LOCATIONS);
inline constexpr auto value_GL_ACTIVE_SUBROUTINE_UNIFORM_MAX_LENGTH = (GL_ACTIVE_SUBROUTINE_UNIFORM_MAX_LENGTH);
inline constexpr auto value_GL_ACTIVE_TEXTURE = (GL_ACTIVE_TEXTURE);
inline constexpr auto value_GL_ACTIVE_UNIFORMS = (GL_ACTIVE_UNIFORMS);
inline constexpr auto value_GL_ACTIVE_UNIFORM_BLOCKS = (GL_ACTIVE_UNIFORM_BLOCKS);
inline constexpr auto value_GL_ACTIVE_UNIFORM_BLOCK_MAX_NAME_LENGTH = (GL_ACTIVE_UNIFORM_BLOCK_MAX_NAME_LENGTH);
inline constexpr auto value_GL_ACTIVE_UNIFORM_MAX_LENGTH = (GL_ACTIVE_UNIFORM_MAX_LENGTH);
inline constexpr auto value_GL_ALIASED_LINE_WIDTH_RANGE = (GL_ALIASED_LINE_WIDTH_RANGE);
inline constexpr auto value_GL_ALL_SHADER_BITS = (GL_ALL_SHADER_BITS);
inline constexpr auto value_GL_ALPHA = (GL_ALPHA);
inline constexpr auto value_GL_ALREADY_SIGNALED = (GL_ALREADY_SIGNALED);
inline constexpr auto value_GL_ALWAYS = (GL_ALWAYS);
inline constexpr auto value_GL_AND = (GL_AND);
inline constexpr auto value_GL_AND_INVERTED = (GL_AND_INVERTED);
inline constexpr auto value_GL_AND_REVERSE = (GL_AND_REVERSE);
inline constexpr auto value_GL_ANY_SAMPLES_PASSED = (GL_ANY_SAMPLES_PASSED);
inline constexpr auto value_GL_ARRAY_BUFFER = (GL_ARRAY_BUFFER);
inline constexpr auto value_GL_ARRAY_BUFFER_BINDING = (GL_ARRAY_BUFFER_BINDING);
inline constexpr auto value_GL_ATTACHED_SHADERS = (GL_ATTACHED_SHADERS);
inline constexpr auto value_GL_BACK = (GL_BACK);
inline constexpr auto value_GL_BACK_LEFT = (GL_BACK_LEFT);
inline constexpr auto value_GL_BACK_RIGHT = (GL_BACK_RIGHT);
inline constexpr auto value_GL_BGR = (GL_BGR);
inline constexpr auto value_GL_BGRA = (GL_BGRA);
inline constexpr auto value_GL_BGRA_INTEGER = (GL_BGRA_INTEGER);
inline constexpr auto value_GL_BGR_INTEGER = (GL_BGR_INTEGER);
inline constexpr auto value_GL_BLEND = (GL_BLEND);
inline constexpr auto value_GL_BLEND_COLOR = (GL_BLEND_COLOR);
inline constexpr auto value_GL_BLEND_DST = (GL_BLEND_DST);
inline constexpr auto value_GL_BLEND_DST_ALPHA = (GL_BLEND_DST_ALPHA);
inline constexpr auto value_GL_BLEND_DST_RGB = (GL_BLEND_DST_RGB);
inline constexpr auto value_GL_BLEND_EQUATION = (GL_BLEND_EQUATION);
inline constexpr auto value_GL_BLEND_EQUATION_ALPHA = (GL_BLEND_EQUATION_ALPHA);
inline constexpr auto value_GL_BLEND_EQUATION_RGB = (GL_BLEND_EQUATION_RGB);
inline constexpr auto value_GL_BLEND_SRC = (GL_BLEND_SRC);
inline constexpr auto value_GL_BLEND_SRC_ALPHA = (GL_BLEND_SRC_ALPHA);
inline constexpr auto value_GL_BLEND_SRC_RGB = (GL_BLEND_SRC_RGB);
inline constexpr auto value_GL_BLUE = (GL_BLUE);
inline constexpr auto value_GL_BLUE_INTEGER = (GL_BLUE_INTEGER);
inline constexpr auto value_GL_BOOL = (GL_BOOL);
inline constexpr auto value_GL_BOOL_VEC2 = (GL_BOOL_VEC2);
inline constexpr auto value_GL_BOOL_VEC3 = (GL_BOOL_VEC3);
inline constexpr auto value_GL_BOOL_VEC4 = (GL_BOOL_VEC4);
inline constexpr auto value_GL_BUFFER_ACCESS = (GL_BUFFER_ACCESS);
inline constexpr auto value_GL_BUFFER_ACCESS_FLAGS = (GL_BUFFER_ACCESS_FLAGS);
inline constexpr auto value_GL_BUFFER_MAPPED = (GL_BUFFER_MAPPED);
inline constexpr auto value_GL_BUFFER_MAP_LENGTH = (GL_BUFFER_MAP_LENGTH);
inline constexpr auto value_GL_BUFFER_MAP_OFFSET = (GL_BUFFER_MAP_OFFSET);
inline constexpr auto value_GL_BUFFER_MAP_POINTER = (GL_BUFFER_MAP_POINTER);
inline constexpr auto value_GL_BUFFER_SIZE = (GL_BUFFER_SIZE);
inline constexpr auto value_GL_BUFFER_USAGE = (GL_BUFFER_USAGE);
inline constexpr auto value_GL_BYTE = (GL_BYTE);
inline constexpr auto value_GL_CCW = (GL_CCW);
inline constexpr auto value_GL_CLAMP_READ_COLOR = (GL_CLAMP_READ_COLOR);
inline constexpr auto value_GL_CLAMP_TO_BORDER = (GL_CLAMP_TO_BORDER);
inline constexpr auto value_GL_CLAMP_TO_EDGE = (GL_CLAMP_TO_EDGE);
inline constexpr auto value_GL_CLEAR = (GL_CLEAR);
inline constexpr auto value_GL_CLIP_DISTANCE0 = (GL_CLIP_DISTANCE0);
inline constexpr auto value_GL_CLIP_DISTANCE1 = (GL_CLIP_DISTANCE1);
inline constexpr auto value_GL_CLIP_DISTANCE2 = (GL_CLIP_DISTANCE2);
inline constexpr auto value_GL_CLIP_DISTANCE3 = (GL_CLIP_DISTANCE3);
inline constexpr auto value_GL_CLIP_DISTANCE4 = (GL_CLIP_DISTANCE4);
inline constexpr auto value_GL_CLIP_DISTANCE5 = (GL_CLIP_DISTANCE5);
inline constexpr auto value_GL_CLIP_DISTANCE6 = (GL_CLIP_DISTANCE6);
inline constexpr auto value_GL_CLIP_DISTANCE7 = (GL_CLIP_DISTANCE7);
inline constexpr auto value_GL_COLOR = (GL_COLOR);
inline constexpr auto value_GL_COLOR_ATTACHMENT0 = (GL_COLOR_ATTACHMENT0);
inline constexpr auto value_GL_COLOR_ATTACHMENT1 = (GL_COLOR_ATTACHMENT1);
inline constexpr auto value_GL_COLOR_ATTACHMENT10 = (GL_COLOR_ATTACHMENT10);
inline constexpr auto value_GL_COLOR_ATTACHMENT11 = (GL_COLOR_ATTACHMENT11);
inline constexpr auto value_GL_COLOR_ATTACHMENT12 = (GL_COLOR_ATTACHMENT12);
inline constexpr auto value_GL_COLOR_ATTACHMENT13 = (GL_COLOR_ATTACHMENT13);
inline constexpr auto value_GL_COLOR_ATTACHMENT14 = (GL_COLOR_ATTACHMENT14);
inline constexpr auto value_GL_COLOR_ATTACHMENT15 = (GL_COLOR_ATTACHMENT15);
inline constexpr auto value_GL_COLOR_ATTACHMENT16 = (GL_COLOR_ATTACHMENT16);
inline constexpr auto value_GL_COLOR_ATTACHMENT17 = (GL_COLOR_ATTACHMENT17);
inline constexpr auto value_GL_COLOR_ATTACHMENT18 = (GL_COLOR_ATTACHMENT18);
inline constexpr auto value_GL_COLOR_ATTACHMENT19 = (GL_COLOR_ATTACHMENT19);
inline constexpr auto value_GL_COLOR_ATTACHMENT2 = (GL_COLOR_ATTACHMENT2);
inline constexpr auto value_GL_COLOR_ATTACHMENT20 = (GL_COLOR_ATTACHMENT20);
inline constexpr auto value_GL_COLOR_ATTACHMENT21 = (GL_COLOR_ATTACHMENT21);
inline constexpr auto value_GL_COLOR_ATTACHMENT22 = (GL_COLOR_ATTACHMENT22);
inline constexpr auto value_GL_COLOR_ATTACHMENT23 = (GL_COLOR_ATTACHMENT23);
inline constexpr auto value_GL_COLOR_ATTACHMENT24 = (GL_COLOR_ATTACHMENT24);
inline constexpr auto value_GL_COLOR_ATTACHMENT25 = (GL_COLOR_ATTACHMENT25);
inline constexpr auto value_GL_COLOR_ATTACHMENT26 = (GL_COLOR_ATTACHMENT26);
inline constexpr auto value_GL_COLOR_ATTACHMENT27 = (GL_COLOR_ATTACHMENT27);
inline constexpr auto value_GL_COLOR_ATTACHMENT28 = (GL_COLOR_ATTACHMENT28);
inline constexpr auto value_GL_COLOR_ATTACHMENT29 = (GL_COLOR_ATTACHMENT29);
inline constexpr auto value_GL_COLOR_ATTACHMENT3 = (GL_COLOR_ATTACHMENT3);
inline constexpr auto value_GL_COLOR_ATTACHMENT30 = (GL_COLOR_ATTACHMENT30);
inline constexpr auto value_GL_COLOR_ATTACHMENT31 = (GL_COLOR_ATTACHMENT31);
inline constexpr auto value_GL_COLOR_ATTACHMENT4 = (GL_COLOR_ATTACHMENT4);
inline constexpr auto value_GL_COLOR_ATTACHMENT5 = (GL_COLOR_ATTACHMENT5);
inline constexpr auto value_GL_COLOR_ATTACHMENT6 = (GL_COLOR_ATTACHMENT6);
inline constexpr auto value_GL_COLOR_ATTACHMENT7 = (GL_COLOR_ATTACHMENT7);
inline constexpr auto value_GL_COLOR_ATTACHMENT8 = (GL_COLOR_ATTACHMENT8);
inline constexpr auto value_GL_COLOR_ATTACHMENT9 = (GL_COLOR_ATTACHMENT9);
inline constexpr auto value_GL_COLOR_BUFFER_BIT = (GL_COLOR_BUFFER_BIT);
inline constexpr auto value_GL_COLOR_CLEAR_VALUE = (GL_COLOR_CLEAR_VALUE);
inline constexpr auto value_GL_COLOR_LOGIC_OP = (GL_COLOR_LOGIC_OP);
inline constexpr auto value_GL_COLOR_WRITEMASK = (GL_COLOR_WRITEMASK);
inline constexpr auto value_GL_COMPARE_REF_TO_TEXTURE = (GL_COMPARE_REF_TO_TEXTURE);
inline constexpr auto value_GL_COMPATIBLE_SUBROUTINES = (GL_COMPATIBLE_SUBROUTINES);
inline constexpr auto value_GL_COMPILE_STATUS = (GL_COMPILE_STATUS);
inline constexpr auto value_GL_COMPRESSED_RED = (GL_COMPRESSED_RED);
inline constexpr auto value_GL_COMPRESSED_RED_RGTC1 = (GL_COMPRESSED_RED_RGTC1);
inline constexpr auto value_GL_COMPRESSED_RG = (GL_COMPRESSED_RG);
inline constexpr auto value_GL_COMPRESSED_RGB = (GL_COMPRESSED_RGB);
inline constexpr auto value_GL_COMPRESSED_RGBA = (GL_COMPRESSED_RGBA);
inline constexpr auto value_GL_COMPRESSED_RG_RGTC2 = (GL_COMPRESSED_RG_RGTC2);
inline constexpr auto value_GL_COMPRESSED_SIGNED_RED_RGTC1 = (GL_COMPRESSED_SIGNED_RED_RGTC1);
inline constexpr auto value_GL_COMPRESSED_SIGNED_RG_RGTC2 = (GL_COMPRESSED_SIGNED_RG_RGTC2);
inline constexpr auto value_GL_COMPRESSED_SRGB = (GL_COMPRESSED_SRGB);
inline constexpr auto value_GL_COMPRESSED_SRGB_ALPHA = (GL_COMPRESSED_SRGB_ALPHA);
inline constexpr auto value_GL_COMPRESSED_TEXTURE_FORMATS = (GL_COMPRESSED_TEXTURE_FORMATS);
inline constexpr auto value_GL_CONDITION_SATISFIED = (GL_CONDITION_SATISFIED);
inline constexpr auto value_GL_CONSTANT_ALPHA = (GL_CONSTANT_ALPHA);
inline constexpr auto value_GL_CONSTANT_COLOR = (GL_CONSTANT_COLOR);
inline constexpr auto value_GL_CONTEXT_COMPATIBILITY_PROFILE_BIT = (GL_CONTEXT_COMPATIBILITY_PROFILE_BIT);
inline constexpr auto value_GL_CONTEXT_CORE_PROFILE_BIT = (GL_CONTEXT_CORE_PROFILE_BIT);
inline constexpr auto value_GL_CONTEXT_FLAGS = (GL_CONTEXT_FLAGS);
inline constexpr auto value_GL_CONTEXT_FLAG_FORWARD_COMPATIBLE_BIT = (GL_CONTEXT_FLAG_FORWARD_COMPATIBLE_BIT);
inline constexpr auto value_GL_CONTEXT_PROFILE_MASK = (GL_CONTEXT_PROFILE_MASK);
inline constexpr auto value_GL_COPY = (GL_COPY);
inline constexpr auto value_GL_COPY_INVERTED = (GL_COPY_INVERTED);
inline constexpr auto value_GL_COPY_READ_BUFFER = (GL_COPY_READ_BUFFER);
inline constexpr auto value_GL_COPY_WRITE_BUFFER = (GL_COPY_WRITE_BUFFER);
inline constexpr auto value_GL_CULL_FACE = (GL_CULL_FACE);
inline constexpr auto value_GL_CULL_FACE_MODE = (GL_CULL_FACE_MODE);
inline constexpr auto value_GL_CURRENT_PROGRAM = (GL_CURRENT_PROGRAM);
inline constexpr auto value_GL_CURRENT_QUERY = (GL_CURRENT_QUERY);
inline constexpr auto value_GL_CURRENT_VERTEX_ATTRIB = (GL_CURRENT_VERTEX_ATTRIB);
inline constexpr auto value_GL_CW = (GL_CW);
inline constexpr auto value_GL_DECR = (GL_DECR);
inline constexpr auto value_GL_DECR_WRAP = (GL_DECR_WRAP);
inline constexpr auto value_GL_DELETE_STATUS = (GL_DELETE_STATUS);
inline constexpr auto value_GL_DEPTH = (GL_DEPTH);
inline constexpr auto value_GL_DEPTH24_STENCIL8 = (GL_DEPTH24_STENCIL8);
inline constexpr auto value_GL_DEPTH32F_STENCIL8 = (GL_DEPTH32F_STENCIL8);
inline constexpr auto value_GL_DEPTH_ATTACHMENT = (GL_DEPTH_ATTACHMENT);
inline constexpr auto value_GL_DEPTH_BUFFER_BIT = (GL_DEPTH_BUFFER_BIT);
inline constexpr auto value_GL_DEPTH_CLAMP = (GL_DEPTH_CLAMP);
inline constexpr auto value_GL_DEPTH_CLEAR_VALUE = (GL_DEPTH_CLEAR_VALUE);
inline constexpr auto value_GL_DEPTH_COMPONENT = (GL_DEPTH_COMPONENT);
inline constexpr auto value_GL_DEPTH_COMPONENT16 = (GL_DEPTH_COMPONENT16);
inline constexpr auto value_GL_DEPTH_COMPONENT24 = (GL_DEPTH_COMPONENT24);
inline constexpr auto value_GL_DEPTH_COMPONENT32 = (GL_DEPTH_COMPONENT32);
inline constexpr auto value_GL_DEPTH_COMPONENT32F = (GL_DEPTH_COMPONENT32F);
inline constexpr auto value_GL_DEPTH_FUNC = (GL_DEPTH_FUNC);
inline constexpr auto value_GL_DEPTH_RANGE = (GL_DEPTH_RANGE);
inline constexpr auto value_GL_DEPTH_STENCIL = (GL_DEPTH_STENCIL);
inline constexpr auto value_GL_DEPTH_STENCIL_ATTACHMENT = (GL_DEPTH_STENCIL_ATTACHMENT);
inline constexpr auto value_GL_DEPTH_TEST = (GL_DEPTH_TEST);
inline constexpr auto value_GL_DEPTH_WRITEMASK = (GL_DEPTH_WRITEMASK);
inline constexpr auto value_GL_DITHER = (GL_DITHER);
inline constexpr auto value_GL_DONT_CARE = (GL_DONT_CARE);
inline constexpr auto value_GL_DOUBLE = (GL_DOUBLE);
inline constexpr auto value_GL_DOUBLEBUFFER = (GL_DOUBLEBUFFER);
inline constexpr auto value_GL_DOUBLE_MAT2 = (GL_DOUBLE_MAT2);
inline constexpr auto value_GL_DOUBLE_MAT2x3 = (GL_DOUBLE_MAT2x3);
inline constexpr auto value_GL_DOUBLE_MAT2x4 = (GL_DOUBLE_MAT2x4);
inline constexpr auto value_GL_DOUBLE_MAT3 = (GL_DOUBLE_MAT3);
inline constexpr auto value_GL_DOUBLE_MAT3x2 = (GL_DOUBLE_MAT3x2);
inline constexpr auto value_GL_DOUBLE_MAT3x4 = (GL_DOUBLE_MAT3x4);
inline constexpr auto value_GL_DOUBLE_MAT4 = (GL_DOUBLE_MAT4);
inline constexpr auto value_GL_DOUBLE_MAT4x2 = (GL_DOUBLE_MAT4x2);
inline constexpr auto value_GL_DOUBLE_MAT4x3 = (GL_DOUBLE_MAT4x3);
inline constexpr auto value_GL_DOUBLE_VEC2 = (GL_DOUBLE_VEC2);
inline constexpr auto value_GL_DOUBLE_VEC3 = (GL_DOUBLE_VEC3);
inline constexpr auto value_GL_DOUBLE_VEC4 = (GL_DOUBLE_VEC4);
inline constexpr auto value_GL_DRAW_BUFFER = (GL_DRAW_BUFFER);
inline constexpr auto value_GL_DRAW_BUFFER0 = (GL_DRAW_BUFFER0);
inline constexpr auto value_GL_DRAW_BUFFER1 = (GL_DRAW_BUFFER1);
inline constexpr auto value_GL_DRAW_BUFFER10 = (GL_DRAW_BUFFER10);
inline constexpr auto value_GL_DRAW_BUFFER11 = (GL_DRAW_BUFFER11);
inline constexpr auto value_GL_DRAW_BUFFER12 = (GL_DRAW_BUFFER12);
inline constexpr auto value_GL_DRAW_BUFFER13 = (GL_DRAW_BUFFER13);
inline constexpr auto value_GL_DRAW_BUFFER14 = (GL_DRAW_BUFFER14);
inline constexpr auto value_GL_DRAW_BUFFER15 = (GL_DRAW_BUFFER15);
inline constexpr auto value_GL_DRAW_BUFFER2 = (GL_DRAW_BUFFER2);
inline constexpr auto value_GL_DRAW_BUFFER3 = (GL_DRAW_BUFFER3);
inline constexpr auto value_GL_DRAW_BUFFER4 = (GL_DRAW_BUFFER4);
inline constexpr auto value_GL_DRAW_BUFFER5 = (GL_DRAW_BUFFER5);
inline constexpr auto value_GL_DRAW_BUFFER6 = (GL_DRAW_BUFFER6);
inline constexpr auto value_GL_DRAW_BUFFER7 = (GL_DRAW_BUFFER7);
inline constexpr auto value_GL_DRAW_BUFFER8 = (GL_DRAW_BUFFER8);
inline constexpr auto value_GL_DRAW_BUFFER9 = (GL_DRAW_BUFFER9);
inline constexpr auto value_GL_DRAW_FRAMEBUFFER = (GL_DRAW_FRAMEBUFFER);
inline constexpr auto value_GL_DRAW_FRAMEBUFFER_BINDING = (GL_DRAW_FRAMEBUFFER_BINDING);
inline constexpr auto value_GL_DRAW_INDIRECT_BUFFER = (GL_DRAW_INDIRECT_BUFFER);
inline constexpr auto value_GL_DRAW_INDIRECT_BUFFER_BINDING = (GL_DRAW_INDIRECT_BUFFER_BINDING);
inline constexpr auto value_GL_DST_ALPHA = (GL_DST_ALPHA);
inline constexpr auto value_GL_DST_COLOR = (GL_DST_COLOR);
inline constexpr auto value_GL_DYNAMIC_COPY = (GL_DYNAMIC_COPY);
inline constexpr auto value_GL_DYNAMIC_DRAW = (GL_DYNAMIC_DRAW);
inline constexpr auto value_GL_DYNAMIC_READ = (GL_DYNAMIC_READ);
inline constexpr auto value_GL_ELEMENT_ARRAY_BUFFER = (GL_ELEMENT_ARRAY_BUFFER);
inline constexpr auto value_GL_ELEMENT_ARRAY_BUFFER_BINDING = (GL_ELEMENT_ARRAY_BUFFER_BINDING);
inline constexpr auto value_GL_EQUAL = (GL_EQUAL);
inline constexpr auto value_GL_EQUIV = (GL_EQUIV);
inline constexpr auto value_GL_EXTENSIONS = (GL_EXTENSIONS);
inline constexpr auto value_GL_FALSE = (GL_FALSE);
inline constexpr auto value_GL_FASTEST = (GL_FASTEST);
inline constexpr auto value_GL_FILL = (GL_FILL);
inline constexpr auto value_GL_FIRST_VERTEX_CONVENTION = (GL_FIRST_VERTEX_CONVENTION);
inline constexpr auto value_GL_FIXED = (GL_FIXED);
inline constexpr auto value_GL_FIXED_ONLY = (GL_FIXED_ONLY);
inline constexpr auto value_GL_FLOAT = (GL_FLOAT);
inline constexpr auto value_GL_FLOAT_32_UNSIGNED_INT_24_8_REV = (GL_FLOAT_32_UNSIGNED_INT_24_8_REV);
inline constexpr auto value_GL_FLOAT_MAT2 = (GL_FLOAT_MAT2);
inline constexpr auto value_GL_FLOAT_MAT2x3 = (GL_FLOAT_MAT2x3);
inline constexpr auto value_GL_FLOAT_MAT2x4 = (GL_FLOAT_MAT2x4);
inline constexpr auto value_GL_FLOAT_MAT3 = (GL_FLOAT_MAT3);
inline constexpr auto value_GL_FLOAT_MAT3x2 = (GL_FLOAT_MAT3x2);
inline constexpr auto value_GL_FLOAT_MAT3x4 = (GL_FLOAT_MAT3x4);
inline constexpr auto value_GL_FLOAT_MAT4 = (GL_FLOAT_MAT4);
inline constexpr auto value_GL_FLOAT_MAT4x2 = (GL_FLOAT_MAT4x2);
inline constexpr auto value_GL_FLOAT_MAT4x3 = (GL_FLOAT_MAT4x3);
inline constexpr auto value_GL_FLOAT_VEC2 = (GL_FLOAT_VEC2);
inline constexpr auto value_GL_FLOAT_VEC3 = (GL_FLOAT_VEC3);
inline constexpr auto value_GL_FLOAT_VEC4 = (GL_FLOAT_VEC4);
inline constexpr auto value_GL_FRACTIONAL_EVEN = (GL_FRACTIONAL_EVEN);
inline constexpr auto value_GL_FRACTIONAL_ODD = (GL_FRACTIONAL_ODD);
inline constexpr auto value_GL_FRAGMENT_INTERPOLATION_OFFSET_BITS = (GL_FRAGMENT_INTERPOLATION_OFFSET_BITS);
inline constexpr auto value_GL_FRAGMENT_SHADER = (GL_FRAGMENT_SHADER);
inline constexpr auto value_GL_FRAGMENT_SHADER_BIT = (GL_FRAGMENT_SHADER_BIT);
inline constexpr auto value_GL_FRAGMENT_SHADER_DERIVATIVE_HINT = (GL_FRAGMENT_SHADER_DERIVATIVE_HINT);
inline constexpr auto value_GL_FRAMEBUFFER = (GL_FRAMEBUFFER);
inline constexpr auto value_GL_FRAMEBUFFER_ATTACHMENT_ALPHA_SIZE = (GL_FRAMEBUFFER_ATTACHMENT_ALPHA_SIZE);
inline constexpr auto value_GL_FRAMEBUFFER_ATTACHMENT_BLUE_SIZE = (GL_FRAMEBUFFER_ATTACHMENT_BLUE_SIZE);
inline constexpr auto value_GL_FRAMEBUFFER_ATTACHMENT_COLOR_ENCODING = (GL_FRAMEBUFFER_ATTACHMENT_COLOR_ENCODING);
inline constexpr auto value_GL_FRAMEBUFFER_ATTACHMENT_COMPONENT_TYPE = (GL_FRAMEBUFFER_ATTACHMENT_COMPONENT_TYPE);
inline constexpr auto value_GL_FRAMEBUFFER_ATTACHMENT_DEPTH_SIZE = (GL_FRAMEBUFFER_ATTACHMENT_DEPTH_SIZE);
inline constexpr auto value_GL_FRAMEBUFFER_ATTACHMENT_GREEN_SIZE = (GL_FRAMEBUFFER_ATTACHMENT_GREEN_SIZE);
inline constexpr auto value_GL_FRAMEBUFFER_ATTACHMENT_LAYERED = (GL_FRAMEBUFFER_ATTACHMENT_LAYERED);
inline constexpr auto value_GL_FRAMEBUFFER_ATTACHMENT_OBJECT_NAME = (GL_FRAMEBUFFER_ATTACHMENT_OBJECT_NAME);
inline constexpr auto value_GL_FRAMEBUFFER_ATTACHMENT_OBJECT_TYPE = (GL_FRAMEBUFFER_ATTACHMENT_OBJECT_TYPE);
inline constexpr auto value_GL_FRAMEBUFFER_ATTACHMENT_RED_SIZE = (GL_FRAMEBUFFER_ATTACHMENT_RED_SIZE);
inline constexpr auto value_GL_FRAMEBUFFER_ATTACHMENT_STENCIL_SIZE = (GL_FRAMEBUFFER_ATTACHMENT_STENCIL_SIZE);
inline constexpr auto value_GL_FRAMEBUFFER_ATTACHMENT_TEXTURE_CUBE_MAP_FACE = (GL_FRAMEBUFFER_ATTACHMENT_TEXTURE_CUBE_MAP_FACE);
inline constexpr auto value_GL_FRAMEBUFFER_ATTACHMENT_TEXTURE_LAYER = (GL_FRAMEBUFFER_ATTACHMENT_TEXTURE_LAYER);
inline constexpr auto value_GL_FRAMEBUFFER_ATTACHMENT_TEXTURE_LEVEL = (GL_FRAMEBUFFER_ATTACHMENT_TEXTURE_LEVEL);
inline constexpr auto value_GL_FRAMEBUFFER_BINDING = (GL_FRAMEBUFFER_BINDING);
inline constexpr auto value_GL_FRAMEBUFFER_COMPLETE = (GL_FRAMEBUFFER_COMPLETE);
inline constexpr auto value_GL_FRAMEBUFFER_DEFAULT = (GL_FRAMEBUFFER_DEFAULT);
inline constexpr auto value_GL_FRAMEBUFFER_INCOMPLETE_ATTACHMENT = (GL_FRAMEBUFFER_INCOMPLETE_ATTACHMENT);
inline constexpr auto value_GL_FRAMEBUFFER_INCOMPLETE_DRAW_BUFFER = (GL_FRAMEBUFFER_INCOMPLETE_DRAW_BUFFER);
inline constexpr auto value_GL_FRAMEBUFFER_INCOMPLETE_LAYER_TARGETS = (GL_FRAMEBUFFER_INCOMPLETE_LAYER_TARGETS);
inline constexpr auto value_GL_FRAMEBUFFER_INCOMPLETE_MISSING_ATTACHMENT = (GL_FRAMEBUFFER_INCOMPLETE_MISSING_ATTACHMENT);
inline constexpr auto value_GL_FRAMEBUFFER_INCOMPLETE_MULTISAMPLE = (GL_FRAMEBUFFER_INCOMPLETE_MULTISAMPLE);
inline constexpr auto value_GL_FRAMEBUFFER_INCOMPLETE_READ_BUFFER = (GL_FRAMEBUFFER_INCOMPLETE_READ_BUFFER);
inline constexpr auto value_GL_FRAMEBUFFER_SRGB = (GL_FRAMEBUFFER_SRGB);
inline constexpr auto value_GL_FRAMEBUFFER_UNDEFINED = (GL_FRAMEBUFFER_UNDEFINED);
inline constexpr auto value_GL_FRAMEBUFFER_UNSUPPORTED = (GL_FRAMEBUFFER_UNSUPPORTED);
inline constexpr auto value_GL_FRONT = (GL_FRONT);
inline constexpr auto value_GL_FRONT_AND_BACK = (GL_FRONT_AND_BACK);
inline constexpr auto value_GL_FRONT_FACE = (GL_FRONT_FACE);
inline constexpr auto value_GL_FRONT_LEFT = (GL_FRONT_LEFT);
inline constexpr auto value_GL_FRONT_RIGHT = (GL_FRONT_RIGHT);
inline constexpr auto value_GL_FUNC_ADD = (GL_FUNC_ADD);
inline constexpr auto value_GL_FUNC_REVERSE_SUBTRACT = (GL_FUNC_REVERSE_SUBTRACT);
inline constexpr auto value_GL_FUNC_SUBTRACT = (GL_FUNC_SUBTRACT);
inline constexpr auto value_GL_GEOMETRY_INPUT_TYPE = (GL_GEOMETRY_INPUT_TYPE);
inline constexpr auto value_GL_GEOMETRY_OUTPUT_TYPE = (GL_GEOMETRY_OUTPUT_TYPE);
inline constexpr auto value_GL_GEOMETRY_SHADER = (GL_GEOMETRY_SHADER);
inline constexpr auto value_GL_GEOMETRY_SHADER_BIT = (GL_GEOMETRY_SHADER_BIT);
inline constexpr auto value_GL_GEOMETRY_SHADER_INVOCATIONS = (GL_GEOMETRY_SHADER_INVOCATIONS);
inline constexpr auto value_GL_GEOMETRY_VERTICES_OUT = (GL_GEOMETRY_VERTICES_OUT);
inline constexpr auto value_GL_GEQUAL = (GL_GEQUAL);
inline constexpr auto value_GL_GREATER = (GL_GREATER);
inline constexpr auto value_GL_GREEN = (GL_GREEN);
inline constexpr auto value_GL_GREEN_INTEGER = (GL_GREEN_INTEGER);
inline constexpr auto value_GL_HALF_FLOAT = (GL_HALF_FLOAT);
inline constexpr auto value_GL_HIGH_FLOAT = (GL_HIGH_FLOAT);
inline constexpr auto value_GL_HIGH_INT = (GL_HIGH_INT);
inline constexpr auto value_GL_IMPLEMENTATION_COLOR_READ_FORMAT = (GL_IMPLEMENTATION_COLOR_READ_FORMAT);
inline constexpr auto value_GL_IMPLEMENTATION_COLOR_READ_TYPE = (GL_IMPLEMENTATION_COLOR_READ_TYPE);
inline constexpr auto value_GL_INCR = (GL_INCR);
inline constexpr auto value_GL_INCR_WRAP = (GL_INCR_WRAP);
inline constexpr auto value_GL_INFO_LOG_LENGTH = (GL_INFO_LOG_LENGTH);
inline constexpr auto value_GL_INT = (GL_INT);
inline constexpr auto value_GL_INTERLEAVED_ATTRIBS = (GL_INTERLEAVED_ATTRIBS);
inline constexpr auto value_GL_INT_2_10_10_10_REV = (GL_INT_2_10_10_10_REV);
inline constexpr auto value_GL_INT_SAMPLER_1D = (GL_INT_SAMPLER_1D);
inline constexpr auto value_GL_INT_SAMPLER_1D_ARRAY = (GL_INT_SAMPLER_1D_ARRAY);
inline constexpr auto value_GL_INT_SAMPLER_2D = (GL_INT_SAMPLER_2D);
inline constexpr auto value_GL_INT_SAMPLER_2D_ARRAY = (GL_INT_SAMPLER_2D_ARRAY);
inline constexpr auto value_GL_INT_SAMPLER_2D_MULTISAMPLE = (GL_INT_SAMPLER_2D_MULTISAMPLE);
inline constexpr auto value_GL_INT_SAMPLER_2D_MULTISAMPLE_ARRAY = (GL_INT_SAMPLER_2D_MULTISAMPLE_ARRAY);
inline constexpr auto value_GL_INT_SAMPLER_2D_RECT = (GL_INT_SAMPLER_2D_RECT);
inline constexpr auto value_GL_INT_SAMPLER_3D = (GL_INT_SAMPLER_3D);
inline constexpr auto value_GL_INT_SAMPLER_BUFFER = (GL_INT_SAMPLER_BUFFER);
inline constexpr auto value_GL_INT_SAMPLER_CUBE = (GL_INT_SAMPLER_CUBE);
inline constexpr auto value_GL_INT_SAMPLER_CUBE_MAP_ARRAY = (GL_INT_SAMPLER_CUBE_MAP_ARRAY);
inline constexpr auto value_GL_INT_VEC2 = (GL_INT_VEC2);
inline constexpr auto value_GL_INT_VEC3 = (GL_INT_VEC3);
inline constexpr auto value_GL_INT_VEC4 = (GL_INT_VEC4);
inline constexpr auto value_GL_INVALID_ENUM = (GL_INVALID_ENUM);
inline constexpr auto value_GL_INVALID_FRAMEBUFFER_OPERATION = (GL_INVALID_FRAMEBUFFER_OPERATION);
inline constexpr auto value_GL_INVALID_INDEX = (GL_INVALID_INDEX);
inline constexpr auto value_GL_INVALID_OPERATION = (GL_INVALID_OPERATION);
inline constexpr auto value_GL_INVALID_VALUE = (GL_INVALID_VALUE);
inline constexpr auto value_GL_INVERT = (GL_INVERT);
inline constexpr auto value_GL_ISOLINES = (GL_ISOLINES);
inline constexpr auto value_GL_KEEP = (GL_KEEP);
inline constexpr auto value_GL_LAST_VERTEX_CONVENTION = (GL_LAST_VERTEX_CONVENTION);
inline constexpr auto value_GL_LAYER_PROVOKING_VERTEX = (GL_LAYER_PROVOKING_VERTEX);
inline constexpr auto value_GL_LEFT = (GL_LEFT);
inline constexpr auto value_GL_LEQUAL = (GL_LEQUAL);
inline constexpr auto value_GL_LESS = (GL_LESS);
inline constexpr auto value_GL_LINE = (GL_LINE);
inline constexpr auto value_GL_LINEAR = (GL_LINEAR);
inline constexpr auto value_GL_LINEAR_MIPMAP_LINEAR = (GL_LINEAR_MIPMAP_LINEAR);
inline constexpr auto value_GL_LINEAR_MIPMAP_NEAREST = (GL_LINEAR_MIPMAP_NEAREST);
inline constexpr auto value_GL_LINES = (GL_LINES);
inline constexpr auto value_GL_LINES_ADJACENCY = (GL_LINES_ADJACENCY);
inline constexpr auto value_GL_LINE_LOOP = (GL_LINE_LOOP);
inline constexpr auto value_GL_LINE_SMOOTH = (GL_LINE_SMOOTH);
inline constexpr auto value_GL_LINE_SMOOTH_HINT = (GL_LINE_SMOOTH_HINT);
inline constexpr auto value_GL_LINE_STRIP = (GL_LINE_STRIP);
inline constexpr auto value_GL_LINE_STRIP_ADJACENCY = (GL_LINE_STRIP_ADJACENCY);
inline constexpr auto value_GL_LINE_WIDTH = (GL_LINE_WIDTH);
inline constexpr auto value_GL_LINE_WIDTH_GRANULARITY = (GL_LINE_WIDTH_GRANULARITY);
inline constexpr auto value_GL_LINE_WIDTH_RANGE = (GL_LINE_WIDTH_RANGE);
inline constexpr auto value_GL_LINK_STATUS = (GL_LINK_STATUS);
inline constexpr auto value_GL_LOGIC_OP_MODE = (GL_LOGIC_OP_MODE);
inline constexpr auto value_GL_LOWER_LEFT = (GL_LOWER_LEFT);
inline constexpr auto value_GL_LOW_FLOAT = (GL_LOW_FLOAT);
inline constexpr auto value_GL_LOW_INT = (GL_LOW_INT);
inline constexpr auto value_GL_MAJOR_VERSION = (GL_MAJOR_VERSION);
inline constexpr auto value_GL_MAP_FLUSH_EXPLICIT_BIT = (GL_MAP_FLUSH_EXPLICIT_BIT);
inline constexpr auto value_GL_MAP_INVALIDATE_BUFFER_BIT = (GL_MAP_INVALIDATE_BUFFER_BIT);
inline constexpr auto value_GL_MAP_INVALIDATE_RANGE_BIT = (GL_MAP_INVALIDATE_RANGE_BIT);
inline constexpr auto value_GL_MAP_READ_BIT = (GL_MAP_READ_BIT);
inline constexpr auto value_GL_MAP_UNSYNCHRONIZED_BIT = (GL_MAP_UNSYNCHRONIZED_BIT);
inline constexpr auto value_GL_MAP_WRITE_BIT = (GL_MAP_WRITE_BIT);
inline constexpr auto value_GL_MAX = (GL_MAX);
inline constexpr auto value_GL_MAX_3D_TEXTURE_SIZE = (GL_MAX_3D_TEXTURE_SIZE);
inline constexpr auto value_GL_MAX_ARRAY_TEXTURE_LAYERS = (GL_MAX_ARRAY_TEXTURE_LAYERS);
inline constexpr auto value_GL_MAX_CLIP_DISTANCES = (GL_MAX_CLIP_DISTANCES);
inline constexpr auto value_GL_MAX_COLOR_ATTACHMENTS = (GL_MAX_COLOR_ATTACHMENTS);
inline constexpr auto value_GL_MAX_COLOR_TEXTURE_SAMPLES = (GL_MAX_COLOR_TEXTURE_SAMPLES);
inline constexpr auto value_GL_MAX_COMBINED_FRAGMENT_UNIFORM_COMPONENTS = (GL_MAX_COMBINED_FRAGMENT_UNIFORM_COMPONENTS);
inline constexpr auto value_GL_MAX_COMBINED_GEOMETRY_UNIFORM_COMPONENTS = (GL_MAX_COMBINED_GEOMETRY_UNIFORM_COMPONENTS);
inline constexpr auto value_GL_MAX_COMBINED_TESS_CONTROL_UNIFORM_COMPONENTS = (GL_MAX_COMBINED_TESS_CONTROL_UNIFORM_COMPONENTS);
inline constexpr auto value_GL_MAX_COMBINED_TESS_EVALUATION_UNIFORM_COMPONENTS = (GL_MAX_COMBINED_TESS_EVALUATION_UNIFORM_COMPONENTS);
inline constexpr auto value_GL_MAX_COMBINED_TEXTURE_IMAGE_UNITS = (GL_MAX_COMBINED_TEXTURE_IMAGE_UNITS);
inline constexpr auto value_GL_MAX_COMBINED_UNIFORM_BLOCKS = (GL_MAX_COMBINED_UNIFORM_BLOCKS);
inline constexpr auto value_GL_MAX_COMBINED_VERTEX_UNIFORM_COMPONENTS = (GL_MAX_COMBINED_VERTEX_UNIFORM_COMPONENTS);
inline constexpr auto value_GL_MAX_CUBE_MAP_TEXTURE_SIZE = (GL_MAX_CUBE_MAP_TEXTURE_SIZE);
inline constexpr auto value_GL_MAX_DEPTH_TEXTURE_SAMPLES = (GL_MAX_DEPTH_TEXTURE_SAMPLES);
inline constexpr auto value_GL_MAX_DRAW_BUFFERS = (GL_MAX_DRAW_BUFFERS);
inline constexpr auto value_GL_MAX_DUAL_SOURCE_DRAW_BUFFERS = (GL_MAX_DUAL_SOURCE_DRAW_BUFFERS);
inline constexpr auto value_GL_MAX_ELEMENTS_INDICES = (GL_MAX_ELEMENTS_INDICES);
inline constexpr auto value_GL_MAX_ELEMENTS_VERTICES = (GL_MAX_ELEMENTS_VERTICES);
inline constexpr auto value_GL_MAX_FRAGMENT_INPUT_COMPONENTS = (GL_MAX_FRAGMENT_INPUT_COMPONENTS);
inline constexpr auto value_GL_MAX_FRAGMENT_INTERPOLATION_OFFSET = (GL_MAX_FRAGMENT_INTERPOLATION_OFFSET);
inline constexpr auto value_GL_MAX_FRAGMENT_UNIFORM_BLOCKS = (GL_MAX_FRAGMENT_UNIFORM_BLOCKS);
inline constexpr auto value_GL_MAX_FRAGMENT_UNIFORM_COMPONENTS = (GL_MAX_FRAGMENT_UNIFORM_COMPONENTS);
inline constexpr auto value_GL_MAX_FRAGMENT_UNIFORM_VECTORS = (GL_MAX_FRAGMENT_UNIFORM_VECTORS);
inline constexpr auto value_GL_MAX_GEOMETRY_INPUT_COMPONENTS = (GL_MAX_GEOMETRY_INPUT_COMPONENTS);
inline constexpr auto value_GL_MAX_GEOMETRY_OUTPUT_COMPONENTS = (GL_MAX_GEOMETRY_OUTPUT_COMPONENTS);
inline constexpr auto value_GL_MAX_GEOMETRY_OUTPUT_VERTICES = (GL_MAX_GEOMETRY_OUTPUT_VERTICES);
inline constexpr auto value_GL_MAX_GEOMETRY_SHADER_INVOCATIONS = (GL_MAX_GEOMETRY_SHADER_INVOCATIONS);
inline constexpr auto value_GL_MAX_GEOMETRY_TEXTURE_IMAGE_UNITS = (GL_MAX_GEOMETRY_TEXTURE_IMAGE_UNITS);
inline constexpr auto value_GL_MAX_GEOMETRY_TOTAL_OUTPUT_COMPONENTS = (GL_MAX_GEOMETRY_TOTAL_OUTPUT_COMPONENTS);
inline constexpr auto value_GL_MAX_GEOMETRY_UNIFORM_BLOCKS = (GL_MAX_GEOMETRY_UNIFORM_BLOCKS);
inline constexpr auto value_GL_MAX_GEOMETRY_UNIFORM_COMPONENTS = (GL_MAX_GEOMETRY_UNIFORM_COMPONENTS);
inline constexpr auto value_GL_MAX_INTEGER_SAMPLES = (GL_MAX_INTEGER_SAMPLES);
inline constexpr auto value_GL_MAX_PATCH_VERTICES = (GL_MAX_PATCH_VERTICES);
inline constexpr auto value_GL_MAX_PROGRAM_TEXEL_OFFSET = (GL_MAX_PROGRAM_TEXEL_OFFSET);
inline constexpr auto value_GL_MAX_PROGRAM_TEXTURE_GATHER_OFFSET = (GL_MAX_PROGRAM_TEXTURE_GATHER_OFFSET);
inline constexpr auto value_GL_MAX_RECTANGLE_TEXTURE_SIZE = (GL_MAX_RECTANGLE_TEXTURE_SIZE);
inline constexpr auto value_GL_MAX_RENDERBUFFER_SIZE = (GL_MAX_RENDERBUFFER_SIZE);
inline constexpr auto value_GL_MAX_SAMPLES = (GL_MAX_SAMPLES);
inline constexpr auto value_GL_MAX_SAMPLE_MASK_WORDS = (GL_MAX_SAMPLE_MASK_WORDS);
inline constexpr auto value_GL_MAX_SERVER_WAIT_TIMEOUT = (GL_MAX_SERVER_WAIT_TIMEOUT);
inline constexpr auto value_GL_MAX_SUBROUTINES = (GL_MAX_SUBROUTINES);
inline constexpr auto value_GL_MAX_SUBROUTINE_UNIFORM_LOCATIONS = (GL_MAX_SUBROUTINE_UNIFORM_LOCATIONS);
inline constexpr auto value_GL_MAX_TESS_CONTROL_INPUT_COMPONENTS = (GL_MAX_TESS_CONTROL_INPUT_COMPONENTS);
inline constexpr auto value_GL_MAX_TESS_CONTROL_OUTPUT_COMPONENTS = (GL_MAX_TESS_CONTROL_OUTPUT_COMPONENTS);
inline constexpr auto value_GL_MAX_TESS_CONTROL_TEXTURE_IMAGE_UNITS = (GL_MAX_TESS_CONTROL_TEXTURE_IMAGE_UNITS);
inline constexpr auto value_GL_MAX_TESS_CONTROL_TOTAL_OUTPUT_COMPONENTS = (GL_MAX_TESS_CONTROL_TOTAL_OUTPUT_COMPONENTS);
inline constexpr auto value_GL_MAX_TESS_CONTROL_UNIFORM_BLOCKS = (GL_MAX_TESS_CONTROL_UNIFORM_BLOCKS);
inline constexpr auto value_GL_MAX_TESS_CONTROL_UNIFORM_COMPONENTS = (GL_MAX_TESS_CONTROL_UNIFORM_COMPONENTS);
inline constexpr auto value_GL_MAX_TESS_EVALUATION_INPUT_COMPONENTS = (GL_MAX_TESS_EVALUATION_INPUT_COMPONENTS);
inline constexpr auto value_GL_MAX_TESS_EVALUATION_OUTPUT_COMPONENTS = (GL_MAX_TESS_EVALUATION_OUTPUT_COMPONENTS);
inline constexpr auto value_GL_MAX_TESS_EVALUATION_TEXTURE_IMAGE_UNITS = (GL_MAX_TESS_EVALUATION_TEXTURE_IMAGE_UNITS);
inline constexpr auto value_GL_MAX_TESS_EVALUATION_UNIFORM_BLOCKS = (GL_MAX_TESS_EVALUATION_UNIFORM_BLOCKS);
inline constexpr auto value_GL_MAX_TESS_EVALUATION_UNIFORM_COMPONENTS = (GL_MAX_TESS_EVALUATION_UNIFORM_COMPONENTS);
inline constexpr auto value_GL_MAX_TESS_GEN_LEVEL = (GL_MAX_TESS_GEN_LEVEL);
inline constexpr auto value_GL_MAX_TESS_PATCH_COMPONENTS = (GL_MAX_TESS_PATCH_COMPONENTS);
inline constexpr auto value_GL_MAX_TEXTURE_BUFFER_SIZE = (GL_MAX_TEXTURE_BUFFER_SIZE);
inline constexpr auto value_GL_MAX_TEXTURE_IMAGE_UNITS = (GL_MAX_TEXTURE_IMAGE_UNITS);
inline constexpr auto value_GL_MAX_TEXTURE_LOD_BIAS = (GL_MAX_TEXTURE_LOD_BIAS);
inline constexpr auto value_GL_MAX_TEXTURE_SIZE = (GL_MAX_TEXTURE_SIZE);
inline constexpr auto value_GL_MAX_TRANSFORM_FEEDBACK_BUFFERS = (GL_MAX_TRANSFORM_FEEDBACK_BUFFERS);
inline constexpr auto value_GL_MAX_TRANSFORM_FEEDBACK_INTERLEAVED_COMPONENTS = (GL_MAX_TRANSFORM_FEEDBACK_INTERLEAVED_COMPONENTS);
inline constexpr auto value_GL_MAX_TRANSFORM_FEEDBACK_SEPARATE_ATTRIBS = (GL_MAX_TRANSFORM_FEEDBACK_SEPARATE_ATTRIBS);
inline constexpr auto value_GL_MAX_TRANSFORM_FEEDBACK_SEPARATE_COMPONENTS = (GL_MAX_TRANSFORM_FEEDBACK_SEPARATE_COMPONENTS);
inline constexpr auto value_GL_MAX_UNIFORM_BLOCK_SIZE = (GL_MAX_UNIFORM_BLOCK_SIZE);
inline constexpr auto value_GL_MAX_UNIFORM_BUFFER_BINDINGS = (GL_MAX_UNIFORM_BUFFER_BINDINGS);
inline constexpr auto value_GL_MAX_VARYING_COMPONENTS = (GL_MAX_VARYING_COMPONENTS);
inline constexpr auto value_GL_MAX_VARYING_FLOATS = (GL_MAX_VARYING_FLOATS);
inline constexpr auto value_GL_MAX_VARYING_VECTORS = (GL_MAX_VARYING_VECTORS);
inline constexpr auto value_GL_MAX_VERTEX_ATTRIBS = (GL_MAX_VERTEX_ATTRIBS);
inline constexpr auto value_GL_MAX_VERTEX_OUTPUT_COMPONENTS = (GL_MAX_VERTEX_OUTPUT_COMPONENTS);
inline constexpr auto value_GL_MAX_VERTEX_STREAMS = (GL_MAX_VERTEX_STREAMS);
inline constexpr auto value_GL_MAX_VERTEX_TEXTURE_IMAGE_UNITS = (GL_MAX_VERTEX_TEXTURE_IMAGE_UNITS);
inline constexpr auto value_GL_MAX_VERTEX_UNIFORM_BLOCKS = (GL_MAX_VERTEX_UNIFORM_BLOCKS);
inline constexpr auto value_GL_MAX_VERTEX_UNIFORM_COMPONENTS = (GL_MAX_VERTEX_UNIFORM_COMPONENTS);
inline constexpr auto value_GL_MAX_VERTEX_UNIFORM_VECTORS = (GL_MAX_VERTEX_UNIFORM_VECTORS);
inline constexpr auto value_GL_MAX_VIEWPORTS = (GL_MAX_VIEWPORTS);
inline constexpr auto value_GL_MAX_VIEWPORT_DIMS = (GL_MAX_VIEWPORT_DIMS);
inline constexpr auto value_GL_MEDIUM_FLOAT = (GL_MEDIUM_FLOAT);
inline constexpr auto value_GL_MEDIUM_INT = (GL_MEDIUM_INT);
inline constexpr auto value_GL_MIN = (GL_MIN);
inline constexpr auto value_GL_MINOR_VERSION = (GL_MINOR_VERSION);
inline constexpr auto value_GL_MIN_FRAGMENT_INTERPOLATION_OFFSET = (GL_MIN_FRAGMENT_INTERPOLATION_OFFSET);
inline constexpr auto value_GL_MIN_PROGRAM_TEXEL_OFFSET = (GL_MIN_PROGRAM_TEXEL_OFFSET);
inline constexpr auto value_GL_MIN_PROGRAM_TEXTURE_GATHER_OFFSET = (GL_MIN_PROGRAM_TEXTURE_GATHER_OFFSET);
inline constexpr auto value_GL_MIN_SAMPLE_SHADING_VALUE = (GL_MIN_SAMPLE_SHADING_VALUE);
inline constexpr auto value_GL_MIRRORED_REPEAT = (GL_MIRRORED_REPEAT);
inline constexpr auto value_GL_MULTISAMPLE = (GL_MULTISAMPLE);
inline constexpr auto value_GL_NAND = (GL_NAND);
inline constexpr auto value_GL_NEAREST = (GL_NEAREST);
inline constexpr auto value_GL_NEAREST_MIPMAP_LINEAR = (GL_NEAREST_MIPMAP_LINEAR);
inline constexpr auto value_GL_NEAREST_MIPMAP_NEAREST = (GL_NEAREST_MIPMAP_NEAREST);
inline constexpr auto value_GL_NEVER = (GL_NEVER);
inline constexpr auto value_GL_NICEST = (GL_NICEST);
inline constexpr auto value_GL_NONE = (GL_NONE);
inline constexpr auto value_GL_NOOP = (GL_NOOP);
inline constexpr auto value_GL_NOR = (GL_NOR);
inline constexpr auto value_GL_NOTEQUAL = (GL_NOTEQUAL);
inline constexpr auto value_GL_NO_ERROR = (GL_NO_ERROR);
inline constexpr auto value_GL_NUM_COMPATIBLE_SUBROUTINES = (GL_NUM_COMPATIBLE_SUBROUTINES);
inline constexpr auto value_GL_NUM_COMPRESSED_TEXTURE_FORMATS = (GL_NUM_COMPRESSED_TEXTURE_FORMATS);
inline constexpr auto value_GL_NUM_EXTENSIONS = (GL_NUM_EXTENSIONS);
inline constexpr auto value_GL_NUM_PROGRAM_BINARY_FORMATS = (GL_NUM_PROGRAM_BINARY_FORMATS);
inline constexpr auto value_GL_NUM_SHADER_BINARY_FORMATS = (GL_NUM_SHADER_BINARY_FORMATS);
inline constexpr auto value_GL_OBJECT_TYPE = (GL_OBJECT_TYPE);
inline constexpr auto value_GL_ONE = (GL_ONE);
inline constexpr auto value_GL_ONE_MINUS_CONSTANT_ALPHA = (GL_ONE_MINUS_CONSTANT_ALPHA);
inline constexpr auto value_GL_ONE_MINUS_CONSTANT_COLOR = (GL_ONE_MINUS_CONSTANT_COLOR);
inline constexpr auto value_GL_ONE_MINUS_DST_ALPHA = (GL_ONE_MINUS_DST_ALPHA);
inline constexpr auto value_GL_ONE_MINUS_DST_COLOR = (GL_ONE_MINUS_DST_COLOR);
inline constexpr auto value_GL_ONE_MINUS_SRC1_ALPHA = (GL_ONE_MINUS_SRC1_ALPHA);
inline constexpr auto value_GL_ONE_MINUS_SRC1_COLOR = (GL_ONE_MINUS_SRC1_COLOR);
inline constexpr auto value_GL_ONE_MINUS_SRC_ALPHA = (GL_ONE_MINUS_SRC_ALPHA);
inline constexpr auto value_GL_ONE_MINUS_SRC_COLOR = (GL_ONE_MINUS_SRC_COLOR);
inline constexpr auto value_GL_OR = (GL_OR);
inline constexpr auto value_GL_OR_INVERTED = (GL_OR_INVERTED);
inline constexpr auto value_GL_OR_REVERSE = (GL_OR_REVERSE);
inline constexpr auto value_GL_OUT_OF_MEMORY = (GL_OUT_OF_MEMORY);
inline constexpr auto value_GL_PACK_ALIGNMENT = (GL_PACK_ALIGNMENT);
inline constexpr auto value_GL_PACK_IMAGE_HEIGHT = (GL_PACK_IMAGE_HEIGHT);
inline constexpr auto value_GL_PACK_LSB_FIRST = (GL_PACK_LSB_FIRST);
inline constexpr auto value_GL_PACK_ROW_LENGTH = (GL_PACK_ROW_LENGTH);
inline constexpr auto value_GL_PACK_SKIP_IMAGES = (GL_PACK_SKIP_IMAGES);
inline constexpr auto value_GL_PACK_SKIP_PIXELS = (GL_PACK_SKIP_PIXELS);
inline constexpr auto value_GL_PACK_SKIP_ROWS = (GL_PACK_SKIP_ROWS);
inline constexpr auto value_GL_PACK_SWAP_BYTES = (GL_PACK_SWAP_BYTES);
inline constexpr auto value_GL_PATCHES = (GL_PATCHES);
inline constexpr auto value_GL_PATCH_DEFAULT_INNER_LEVEL = (GL_PATCH_DEFAULT_INNER_LEVEL);
inline constexpr auto value_GL_PATCH_DEFAULT_OUTER_LEVEL = (GL_PATCH_DEFAULT_OUTER_LEVEL);
inline constexpr auto value_GL_PATCH_VERTICES = (GL_PATCH_VERTICES);
inline constexpr auto value_GL_PIXEL_PACK_BUFFER = (GL_PIXEL_PACK_BUFFER);
inline constexpr auto value_GL_PIXEL_PACK_BUFFER_BINDING = (GL_PIXEL_PACK_BUFFER_BINDING);
inline constexpr auto value_GL_PIXEL_UNPACK_BUFFER = (GL_PIXEL_UNPACK_BUFFER);
inline constexpr auto value_GL_PIXEL_UNPACK_BUFFER_BINDING = (GL_PIXEL_UNPACK_BUFFER_BINDING);
inline constexpr auto value_GL_POINT = (GL_POINT);
inline constexpr auto value_GL_POINTS = (GL_POINTS);
inline constexpr auto value_GL_POINT_FADE_THRESHOLD_SIZE = (GL_POINT_FADE_THRESHOLD_SIZE);
inline constexpr auto value_GL_POINT_SIZE = (GL_POINT_SIZE);
inline constexpr auto value_GL_POINT_SIZE_GRANULARITY = (GL_POINT_SIZE_GRANULARITY);
inline constexpr auto value_GL_POINT_SIZE_RANGE = (GL_POINT_SIZE_RANGE);
inline constexpr auto value_GL_POINT_SPRITE_COORD_ORIGIN = (GL_POINT_SPRITE_COORD_ORIGIN);
inline constexpr auto value_GL_POLYGON_MODE = (GL_POLYGON_MODE);
inline constexpr auto value_GL_POLYGON_OFFSET_FACTOR = (GL_POLYGON_OFFSET_FACTOR);
inline constexpr auto value_GL_POLYGON_OFFSET_FILL = (GL_POLYGON_OFFSET_FILL);
inline constexpr auto value_GL_POLYGON_OFFSET_LINE = (GL_POLYGON_OFFSET_LINE);
inline constexpr auto value_GL_POLYGON_OFFSET_POINT = (GL_POLYGON_OFFSET_POINT);
inline constexpr auto value_GL_POLYGON_OFFSET_UNITS = (GL_POLYGON_OFFSET_UNITS);
inline constexpr auto value_GL_POLYGON_SMOOTH = (GL_POLYGON_SMOOTH);
inline constexpr auto value_GL_POLYGON_SMOOTH_HINT = (GL_POLYGON_SMOOTH_HINT);
inline constexpr auto value_GL_PRIMITIVES_GENERATED = (GL_PRIMITIVES_GENERATED);
inline constexpr auto value_GL_PRIMITIVE_RESTART = (GL_PRIMITIVE_RESTART);
inline constexpr auto value_GL_PRIMITIVE_RESTART_INDEX = (GL_PRIMITIVE_RESTART_INDEX);
inline constexpr auto value_GL_PROGRAM_BINARY_FORMATS = (GL_PROGRAM_BINARY_FORMATS);
inline constexpr auto value_GL_PROGRAM_BINARY_LENGTH = (GL_PROGRAM_BINARY_LENGTH);
inline constexpr auto value_GL_PROGRAM_BINARY_RETRIEVABLE_HINT = (GL_PROGRAM_BINARY_RETRIEVABLE_HINT);
inline constexpr auto value_GL_PROGRAM_PIPELINE_BINDING = (GL_PROGRAM_PIPELINE_BINDING);
inline constexpr auto value_GL_PROGRAM_POINT_SIZE = (GL_PROGRAM_POINT_SIZE);
inline constexpr auto value_GL_PROGRAM_SEPARABLE = (GL_PROGRAM_SEPARABLE);
inline constexpr auto value_GL_PROVOKING_VERTEX = (GL_PROVOKING_VERTEX);
inline constexpr auto value_GL_PROXY_TEXTURE_1D = (GL_PROXY_TEXTURE_1D);
inline constexpr auto value_GL_PROXY_TEXTURE_1D_ARRAY = (GL_PROXY_TEXTURE_1D_ARRAY);
inline constexpr auto value_GL_PROXY_TEXTURE_2D = (GL_PROXY_TEXTURE_2D);
inline constexpr auto value_GL_PROXY_TEXTURE_2D_ARRAY = (GL_PROXY_TEXTURE_2D_ARRAY);
inline constexpr auto value_GL_PROXY_TEXTURE_2D_MULTISAMPLE = (GL_PROXY_TEXTURE_2D_MULTISAMPLE);
inline constexpr auto value_GL_PROXY_TEXTURE_2D_MULTISAMPLE_ARRAY = (GL_PROXY_TEXTURE_2D_MULTISAMPLE_ARRAY);
inline constexpr auto value_GL_PROXY_TEXTURE_3D = (GL_PROXY_TEXTURE_3D);
inline constexpr auto value_GL_PROXY_TEXTURE_CUBE_MAP = (GL_PROXY_TEXTURE_CUBE_MAP);
inline constexpr auto value_GL_PROXY_TEXTURE_CUBE_MAP_ARRAY = (GL_PROXY_TEXTURE_CUBE_MAP_ARRAY);
inline constexpr auto value_GL_PROXY_TEXTURE_RECTANGLE = (GL_PROXY_TEXTURE_RECTANGLE);
inline constexpr auto value_GL_QUADS = (GL_QUADS);
inline constexpr auto value_GL_QUADS_FOLLOW_PROVOKING_VERTEX_CONVENTION = (GL_QUADS_FOLLOW_PROVOKING_VERTEX_CONVENTION);
inline constexpr auto value_GL_QUERY_BY_REGION_NO_WAIT = (GL_QUERY_BY_REGION_NO_WAIT);
inline constexpr auto value_GL_QUERY_BY_REGION_WAIT = (GL_QUERY_BY_REGION_WAIT);
inline constexpr auto value_GL_QUERY_COUNTER_BITS = (GL_QUERY_COUNTER_BITS);
inline constexpr auto value_GL_QUERY_NO_WAIT = (GL_QUERY_NO_WAIT);
inline constexpr auto value_GL_QUERY_RESULT = (GL_QUERY_RESULT);
inline constexpr auto value_GL_QUERY_RESULT_AVAILABLE = (GL_QUERY_RESULT_AVAILABLE);
inline constexpr auto value_GL_QUERY_WAIT = (GL_QUERY_WAIT);
inline constexpr auto value_GL_R11F_G11F_B10F = (GL_R11F_G11F_B10F);
inline constexpr auto value_GL_R16 = (GL_R16);
inline constexpr auto value_GL_R16F = (GL_R16F);
inline constexpr auto value_GL_R16I = (GL_R16I);
inline constexpr auto value_GL_R16UI = (GL_R16UI);
inline constexpr auto value_GL_R16_SNORM = (GL_R16_SNORM);
inline constexpr auto value_GL_R32F = (GL_R32F);
inline constexpr auto value_GL_R32I = (GL_R32I);
inline constexpr auto value_GL_R32UI = (GL_R32UI);
inline constexpr auto value_GL_R3_G3_B2 = (GL_R3_G3_B2);
inline constexpr auto value_GL_R8 = (GL_R8);
inline constexpr auto value_GL_R8I = (GL_R8I);
inline constexpr auto value_GL_R8UI = (GL_R8UI);
inline constexpr auto value_GL_R8_SNORM = (GL_R8_SNORM);
inline constexpr auto value_GL_RASTERIZER_DISCARD = (GL_RASTERIZER_DISCARD);
inline constexpr auto value_GL_READ_BUFFER = (GL_READ_BUFFER);
inline constexpr auto value_GL_READ_FRAMEBUFFER = (GL_READ_FRAMEBUFFER);
inline constexpr auto value_GL_READ_FRAMEBUFFER_BINDING = (GL_READ_FRAMEBUFFER_BINDING);
inline constexpr auto value_GL_READ_ONLY = (GL_READ_ONLY);
inline constexpr auto value_GL_READ_WRITE = (GL_READ_WRITE);
inline constexpr auto value_GL_RED = (GL_RED);
inline constexpr auto value_GL_RED_INTEGER = (GL_RED_INTEGER);
inline constexpr auto value_GL_RENDERBUFFER = (GL_RENDERBUFFER);
inline constexpr auto value_GL_RENDERBUFFER_ALPHA_SIZE = (GL_RENDERBUFFER_ALPHA_SIZE);
inline constexpr auto value_GL_RENDERBUFFER_BINDING = (GL_RENDERBUFFER_BINDING);
inline constexpr auto value_GL_RENDERBUFFER_BLUE_SIZE = (GL_RENDERBUFFER_BLUE_SIZE);
inline constexpr auto value_GL_RENDERBUFFER_DEPTH_SIZE = (GL_RENDERBUFFER_DEPTH_SIZE);
inline constexpr auto value_GL_RENDERBUFFER_GREEN_SIZE = (GL_RENDERBUFFER_GREEN_SIZE);
inline constexpr auto value_GL_RENDERBUFFER_HEIGHT = (GL_RENDERBUFFER_HEIGHT);
inline constexpr auto value_GL_RENDERBUFFER_INTERNAL_FORMAT = (GL_RENDERBUFFER_INTERNAL_FORMAT);
inline constexpr auto value_GL_RENDERBUFFER_RED_SIZE = (GL_RENDERBUFFER_RED_SIZE);
inline constexpr auto value_GL_RENDERBUFFER_SAMPLES = (GL_RENDERBUFFER_SAMPLES);
inline constexpr auto value_GL_RENDERBUFFER_STENCIL_SIZE = (GL_RENDERBUFFER_STENCIL_SIZE);
inline constexpr auto value_GL_RENDERBUFFER_WIDTH = (GL_RENDERBUFFER_WIDTH);
inline constexpr auto value_GL_RENDERER = (GL_RENDERER);
inline constexpr auto value_GL_REPEAT = (GL_REPEAT);
inline constexpr auto value_GL_REPLACE = (GL_REPLACE);
inline constexpr auto value_GL_RG = (GL_RG);
inline constexpr auto value_GL_RG16 = (GL_RG16);
inline constexpr auto value_GL_RG16F = (GL_RG16F);
inline constexpr auto value_GL_RG16I = (GL_RG16I);
inline constexpr auto value_GL_RG16UI = (GL_RG16UI);
inline constexpr auto value_GL_RG16_SNORM = (GL_RG16_SNORM);
inline constexpr auto value_GL_RG32F = (GL_RG32F);
inline constexpr auto value_GL_RG32I = (GL_RG32I);
inline constexpr auto value_GL_RG32UI = (GL_RG32UI);
inline constexpr auto value_GL_RG8 = (GL_RG8);
inline constexpr auto value_GL_RG8I = (GL_RG8I);
inline constexpr auto value_GL_RG8UI = (GL_RG8UI);
inline constexpr auto value_GL_RG8_SNORM = (GL_RG8_SNORM);
inline constexpr auto value_GL_RGB = (GL_RGB);
inline constexpr auto value_GL_RGB10 = (GL_RGB10);
inline constexpr auto value_GL_RGB10_A2 = (GL_RGB10_A2);
inline constexpr auto value_GL_RGB10_A2UI = (GL_RGB10_A2UI);
inline constexpr auto value_GL_RGB12 = (GL_RGB12);
inline constexpr auto value_GL_RGB16 = (GL_RGB16);
inline constexpr auto value_GL_RGB16F = (GL_RGB16F);
inline constexpr auto value_GL_RGB16I = (GL_RGB16I);
inline constexpr auto value_GL_RGB16UI = (GL_RGB16UI);
inline constexpr auto value_GL_RGB16_SNORM = (GL_RGB16_SNORM);
inline constexpr auto value_GL_RGB32F = (GL_RGB32F);
inline constexpr auto value_GL_RGB32I = (GL_RGB32I);
inline constexpr auto value_GL_RGB32UI = (GL_RGB32UI);
inline constexpr auto value_GL_RGB4 = (GL_RGB4);
inline constexpr auto value_GL_RGB5 = (GL_RGB5);
inline constexpr auto value_GL_RGB565 = (GL_RGB565);
inline constexpr auto value_GL_RGB5_A1 = (GL_RGB5_A1);
inline constexpr auto value_GL_RGB8 = (GL_RGB8);
inline constexpr auto value_GL_RGB8I = (GL_RGB8I);
inline constexpr auto value_GL_RGB8UI = (GL_RGB8UI);
inline constexpr auto value_GL_RGB8_SNORM = (GL_RGB8_SNORM);
inline constexpr auto value_GL_RGB9_E5 = (GL_RGB9_E5);
inline constexpr auto value_GL_RGBA = (GL_RGBA);
inline constexpr auto value_GL_RGBA12 = (GL_RGBA12);
inline constexpr auto value_GL_RGBA16 = (GL_RGBA16);
inline constexpr auto value_GL_RGBA16F = (GL_RGBA16F);
inline constexpr auto value_GL_RGBA16I = (GL_RGBA16I);
inline constexpr auto value_GL_RGBA16UI = (GL_RGBA16UI);
inline constexpr auto value_GL_RGBA16_SNORM = (GL_RGBA16_SNORM);
inline constexpr auto value_GL_RGBA2 = (GL_RGBA2);
inline constexpr auto value_GL_RGBA32F = (GL_RGBA32F);
inline constexpr auto value_GL_RGBA32I = (GL_RGBA32I);
inline constexpr auto value_GL_RGBA32UI = (GL_RGBA32UI);
inline constexpr auto value_GL_RGBA4 = (GL_RGBA4);
inline constexpr auto value_GL_RGBA8 = (GL_RGBA8);
inline constexpr auto value_GL_RGBA8I = (GL_RGBA8I);
inline constexpr auto value_GL_RGBA8UI = (GL_RGBA8UI);
inline constexpr auto value_GL_RGBA8_SNORM = (GL_RGBA8_SNORM);
inline constexpr auto value_GL_RGBA_INTEGER = (GL_RGBA_INTEGER);
inline constexpr auto value_GL_RGB_INTEGER = (GL_RGB_INTEGER);
inline constexpr auto value_GL_RG_INTEGER = (GL_RG_INTEGER);
inline constexpr auto value_GL_RIGHT = (GL_RIGHT);
inline constexpr auto value_GL_SAMPLER_1D = (GL_SAMPLER_1D);
inline constexpr auto value_GL_SAMPLER_1D_ARRAY = (GL_SAMPLER_1D_ARRAY);
inline constexpr auto value_GL_SAMPLER_1D_ARRAY_SHADOW = (GL_SAMPLER_1D_ARRAY_SHADOW);
inline constexpr auto value_GL_SAMPLER_1D_SHADOW = (GL_SAMPLER_1D_SHADOW);
inline constexpr auto value_GL_SAMPLER_2D = (GL_SAMPLER_2D);
inline constexpr auto value_GL_SAMPLER_2D_ARRAY = (GL_SAMPLER_2D_ARRAY);
inline constexpr auto value_GL_SAMPLER_2D_ARRAY_SHADOW = (GL_SAMPLER_2D_ARRAY_SHADOW);
inline constexpr auto value_GL_SAMPLER_2D_MULTISAMPLE = (GL_SAMPLER_2D_MULTISAMPLE);
inline constexpr auto value_GL_SAMPLER_2D_MULTISAMPLE_ARRAY = (GL_SAMPLER_2D_MULTISAMPLE_ARRAY);
inline constexpr auto value_GL_SAMPLER_2D_RECT = (GL_SAMPLER_2D_RECT);
inline constexpr auto value_GL_SAMPLER_2D_RECT_SHADOW = (GL_SAMPLER_2D_RECT_SHADOW);
inline constexpr auto value_GL_SAMPLER_2D_SHADOW = (GL_SAMPLER_2D_SHADOW);
inline constexpr auto value_GL_SAMPLER_3D = (GL_SAMPLER_3D);
inline constexpr auto value_GL_SAMPLER_BINDING = (GL_SAMPLER_BINDING);
inline constexpr auto value_GL_SAMPLER_BUFFER = (GL_SAMPLER_BUFFER);
inline constexpr auto value_GL_SAMPLER_CUBE = (GL_SAMPLER_CUBE);
inline constexpr auto value_GL_SAMPLER_CUBE_MAP_ARRAY = (GL_SAMPLER_CUBE_MAP_ARRAY);
inline constexpr auto value_GL_SAMPLER_CUBE_MAP_ARRAY_SHADOW = (GL_SAMPLER_CUBE_MAP_ARRAY_SHADOW);
inline constexpr auto value_GL_SAMPLER_CUBE_SHADOW = (GL_SAMPLER_CUBE_SHADOW);
inline constexpr auto value_GL_SAMPLES = (GL_SAMPLES);
inline constexpr auto value_GL_SAMPLES_PASSED = (GL_SAMPLES_PASSED);
inline constexpr auto value_GL_SAMPLE_ALPHA_TO_COVERAGE = (GL_SAMPLE_ALPHA_TO_COVERAGE);
inline constexpr auto value_GL_SAMPLE_ALPHA_TO_ONE = (GL_SAMPLE_ALPHA_TO_ONE);
inline constexpr auto value_GL_SAMPLE_BUFFERS = (GL_SAMPLE_BUFFERS);
inline constexpr auto value_GL_SAMPLE_COVERAGE = (GL_SAMPLE_COVERAGE);
inline constexpr auto value_GL_SAMPLE_COVERAGE_INVERT = (GL_SAMPLE_COVERAGE_INVERT);
inline constexpr auto value_GL_SAMPLE_COVERAGE_VALUE = (GL_SAMPLE_COVERAGE_VALUE);
inline constexpr auto value_GL_SAMPLE_MASK = (GL_SAMPLE_MASK);
inline constexpr auto value_GL_SAMPLE_MASK_VALUE = (GL_SAMPLE_MASK_VALUE);
inline constexpr auto value_GL_SAMPLE_POSITION = (GL_SAMPLE_POSITION);
inline constexpr auto value_GL_SAMPLE_SHADING = (GL_SAMPLE_SHADING);
inline constexpr auto value_GL_SCISSOR_BOX = (GL_SCISSOR_BOX);
inline constexpr auto value_GL_SCISSOR_TEST = (GL_SCISSOR_TEST);
inline constexpr auto value_GL_SEPARATE_ATTRIBS = (GL_SEPARATE_ATTRIBS);
inline constexpr auto value_GL_SET = (GL_SET);
inline constexpr auto value_GL_SHADER_BINARY_FORMATS = (GL_SHADER_BINARY_FORMATS);
inline constexpr auto value_GL_SHADER_COMPILER = (GL_SHADER_COMPILER);
inline constexpr auto value_GL_SHADER_SOURCE_LENGTH = (GL_SHADER_SOURCE_LENGTH);
inline constexpr auto value_GL_SHADER_TYPE = (GL_SHADER_TYPE);
inline constexpr auto value_GL_SHADING_LANGUAGE_VERSION = (GL_SHADING_LANGUAGE_VERSION);
inline constexpr auto value_GL_SHORT = (GL_SHORT);
inline constexpr auto value_GL_SIGNALED = (GL_SIGNALED);
inline constexpr auto value_GL_SIGNED_NORMALIZED = (GL_SIGNED_NORMALIZED);
inline constexpr auto value_GL_SMOOTH_LINE_WIDTH_GRANULARITY = (GL_SMOOTH_LINE_WIDTH_GRANULARITY);
inline constexpr auto value_GL_SMOOTH_LINE_WIDTH_RANGE = (GL_SMOOTH_LINE_WIDTH_RANGE);
inline constexpr auto value_GL_SMOOTH_POINT_SIZE_GRANULARITY = (GL_SMOOTH_POINT_SIZE_GRANULARITY);
inline constexpr auto value_GL_SMOOTH_POINT_SIZE_RANGE = (GL_SMOOTH_POINT_SIZE_RANGE);
inline constexpr auto value_GL_SRC1_ALPHA = (GL_SRC1_ALPHA);
inline constexpr auto value_GL_SRC1_COLOR = (GL_SRC1_COLOR);
inline constexpr auto value_GL_SRC_ALPHA = (GL_SRC_ALPHA);
inline constexpr auto value_GL_SRC_ALPHA_SATURATE = (GL_SRC_ALPHA_SATURATE);
inline constexpr auto value_GL_SRC_COLOR = (GL_SRC_COLOR);
inline constexpr auto value_GL_SRGB = (GL_SRGB);
inline constexpr auto value_GL_SRGB8 = (GL_SRGB8);
inline constexpr auto value_GL_SRGB8_ALPHA8 = (GL_SRGB8_ALPHA8);
inline constexpr auto value_GL_SRGB_ALPHA = (GL_SRGB_ALPHA);
inline constexpr auto value_GL_STATIC_COPY = (GL_STATIC_COPY);
inline constexpr auto value_GL_STATIC_DRAW = (GL_STATIC_DRAW);
inline constexpr auto value_GL_STATIC_READ = (GL_STATIC_READ);
inline constexpr auto value_GL_STENCIL = (GL_STENCIL);
inline constexpr auto value_GL_STENCIL_ATTACHMENT = (GL_STENCIL_ATTACHMENT);
inline constexpr auto value_GL_STENCIL_BACK_FAIL = (GL_STENCIL_BACK_FAIL);
inline constexpr auto value_GL_STENCIL_BACK_FUNC = (GL_STENCIL_BACK_FUNC);
inline constexpr auto value_GL_STENCIL_BACK_PASS_DEPTH_FAIL = (GL_STENCIL_BACK_PASS_DEPTH_FAIL);
inline constexpr auto value_GL_STENCIL_BACK_PASS_DEPTH_PASS = (GL_STENCIL_BACK_PASS_DEPTH_PASS);
inline constexpr auto value_GL_STENCIL_BACK_REF = (GL_STENCIL_BACK_REF);
inline constexpr auto value_GL_STENCIL_BACK_VALUE_MASK = (GL_STENCIL_BACK_VALUE_MASK);
inline constexpr auto value_GL_STENCIL_BACK_WRITEMASK = (GL_STENCIL_BACK_WRITEMASK);
inline constexpr auto value_GL_STENCIL_BUFFER_BIT = (GL_STENCIL_BUFFER_BIT);
inline constexpr auto value_GL_STENCIL_CLEAR_VALUE = (GL_STENCIL_CLEAR_VALUE);
inline constexpr auto value_GL_STENCIL_FAIL = (GL_STENCIL_FAIL);
inline constexpr auto value_GL_STENCIL_FUNC = (GL_STENCIL_FUNC);
inline constexpr auto value_GL_STENCIL_INDEX = (GL_STENCIL_INDEX);
inline constexpr auto value_GL_STENCIL_INDEX1 = (GL_STENCIL_INDEX1);
inline constexpr auto value_GL_STENCIL_INDEX16 = (GL_STENCIL_INDEX16);
inline constexpr auto value_GL_STENCIL_INDEX4 = (GL_STENCIL_INDEX4);
inline constexpr auto value_GL_STENCIL_INDEX8 = (GL_STENCIL_INDEX8);
inline constexpr auto value_GL_STENCIL_PASS_DEPTH_FAIL = (GL_STENCIL_PASS_DEPTH_FAIL);
inline constexpr auto value_GL_STENCIL_PASS_DEPTH_PASS = (GL_STENCIL_PASS_DEPTH_PASS);
inline constexpr auto value_GL_STENCIL_REF = (GL_STENCIL_REF);
inline constexpr auto value_GL_STENCIL_TEST = (GL_STENCIL_TEST);
inline constexpr auto value_GL_STENCIL_VALUE_MASK = (GL_STENCIL_VALUE_MASK);
inline constexpr auto value_GL_STENCIL_WRITEMASK = (GL_STENCIL_WRITEMASK);
inline constexpr auto value_GL_STEREO = (GL_STEREO);
inline constexpr auto value_GL_STREAM_COPY = (GL_STREAM_COPY);
inline constexpr auto value_GL_STREAM_DRAW = (GL_STREAM_DRAW);
inline constexpr auto value_GL_STREAM_READ = (GL_STREAM_READ);
inline constexpr auto value_GL_SUBPIXEL_BITS = (GL_SUBPIXEL_BITS);
inline constexpr auto value_GL_SYNC_CONDITION = (GL_SYNC_CONDITION);
inline constexpr auto value_GL_SYNC_FENCE = (GL_SYNC_FENCE);
inline constexpr auto value_GL_SYNC_FLAGS = (GL_SYNC_FLAGS);
inline constexpr auto value_GL_SYNC_FLUSH_COMMANDS_BIT = (GL_SYNC_FLUSH_COMMANDS_BIT);
inline constexpr auto value_GL_SYNC_GPU_COMMANDS_COMPLETE = (GL_SYNC_GPU_COMMANDS_COMPLETE);
inline constexpr auto value_GL_SYNC_STATUS = (GL_SYNC_STATUS);
inline constexpr auto value_GL_TESS_CONTROL_OUTPUT_VERTICES = (GL_TESS_CONTROL_OUTPUT_VERTICES);
inline constexpr auto value_GL_TESS_CONTROL_SHADER = (GL_TESS_CONTROL_SHADER);
inline constexpr auto value_GL_TESS_CONTROL_SHADER_BIT = (GL_TESS_CONTROL_SHADER_BIT);
inline constexpr auto value_GL_TESS_EVALUATION_SHADER = (GL_TESS_EVALUATION_SHADER);
inline constexpr auto value_GL_TESS_EVALUATION_SHADER_BIT = (GL_TESS_EVALUATION_SHADER_BIT);
inline constexpr auto value_GL_TESS_GEN_MODE = (GL_TESS_GEN_MODE);
inline constexpr auto value_GL_TESS_GEN_POINT_MODE = (GL_TESS_GEN_POINT_MODE);
inline constexpr auto value_GL_TESS_GEN_SPACING = (GL_TESS_GEN_SPACING);
inline constexpr auto value_GL_TESS_GEN_VERTEX_ORDER = (GL_TESS_GEN_VERTEX_ORDER);
inline constexpr auto value_GL_TEXTURE = (GL_TEXTURE);
inline constexpr auto value_GL_TEXTURE0 = (GL_TEXTURE0);
inline constexpr auto value_GL_TEXTURE1 = (GL_TEXTURE1);
inline constexpr auto value_GL_TEXTURE10 = (GL_TEXTURE10);
inline constexpr auto value_GL_TEXTURE11 = (GL_TEXTURE11);
inline constexpr auto value_GL_TEXTURE12 = (GL_TEXTURE12);
inline constexpr auto value_GL_TEXTURE13 = (GL_TEXTURE13);
inline constexpr auto value_GL_TEXTURE14 = (GL_TEXTURE14);
inline constexpr auto value_GL_TEXTURE15 = (GL_TEXTURE15);
inline constexpr auto value_GL_TEXTURE16 = (GL_TEXTURE16);
inline constexpr auto value_GL_TEXTURE17 = (GL_TEXTURE17);
inline constexpr auto value_GL_TEXTURE18 = (GL_TEXTURE18);
inline constexpr auto value_GL_TEXTURE19 = (GL_TEXTURE19);
inline constexpr auto value_GL_TEXTURE2 = (GL_TEXTURE2);
inline constexpr auto value_GL_TEXTURE20 = (GL_TEXTURE20);
inline constexpr auto value_GL_TEXTURE21 = (GL_TEXTURE21);
inline constexpr auto value_GL_TEXTURE22 = (GL_TEXTURE22);
inline constexpr auto value_GL_TEXTURE23 = (GL_TEXTURE23);
inline constexpr auto value_GL_TEXTURE24 = (GL_TEXTURE24);
inline constexpr auto value_GL_TEXTURE25 = (GL_TEXTURE25);
inline constexpr auto value_GL_TEXTURE26 = (GL_TEXTURE26);
inline constexpr auto value_GL_TEXTURE27 = (GL_TEXTURE27);
inline constexpr auto value_GL_TEXTURE28 = (GL_TEXTURE28);
inline constexpr auto value_GL_TEXTURE29 = (GL_TEXTURE29);
inline constexpr auto value_GL_TEXTURE3 = (GL_TEXTURE3);
inline constexpr auto value_GL_TEXTURE30 = (GL_TEXTURE30);
inline constexpr auto value_GL_TEXTURE31 = (GL_TEXTURE31);
inline constexpr auto value_GL_TEXTURE4 = (GL_TEXTURE4);
inline constexpr auto value_GL_TEXTURE5 = (GL_TEXTURE5);
inline constexpr auto value_GL_TEXTURE6 = (GL_TEXTURE6);
inline constexpr auto value_GL_TEXTURE7 = (GL_TEXTURE7);
inline constexpr auto value_GL_TEXTURE8 = (GL_TEXTURE8);
inline constexpr auto value_GL_TEXTURE9 = (GL_TEXTURE9);
inline constexpr auto value_GL_TEXTURE_1D = (GL_TEXTURE_1D);
inline constexpr auto value_GL_TEXTURE_1D_ARRAY = (GL_TEXTURE_1D_ARRAY);
inline constexpr auto value_GL_TEXTURE_2D = (GL_TEXTURE_2D);
inline constexpr auto value_GL_TEXTURE_2D_ARRAY = (GL_TEXTURE_2D_ARRAY);
inline constexpr auto value_GL_TEXTURE_2D_MULTISAMPLE = (GL_TEXTURE_2D_MULTISAMPLE);
inline constexpr auto value_GL_TEXTURE_2D_MULTISAMPLE_ARRAY = (GL_TEXTURE_2D_MULTISAMPLE_ARRAY);
inline constexpr auto value_GL_TEXTURE_3D = (GL_TEXTURE_3D);
inline constexpr auto value_GL_TEXTURE_ALPHA_SIZE = (GL_TEXTURE_ALPHA_SIZE);
inline constexpr auto value_GL_TEXTURE_ALPHA_TYPE = (GL_TEXTURE_ALPHA_TYPE);
inline constexpr auto value_GL_TEXTURE_BASE_LEVEL = (GL_TEXTURE_BASE_LEVEL);
inline constexpr auto value_GL_TEXTURE_BINDING_1D = (GL_TEXTURE_BINDING_1D);
inline constexpr auto value_GL_TEXTURE_BINDING_1D_ARRAY = (GL_TEXTURE_BINDING_1D_ARRAY);
inline constexpr auto value_GL_TEXTURE_BINDING_2D = (GL_TEXTURE_BINDING_2D);
inline constexpr auto value_GL_TEXTURE_BINDING_2D_ARRAY = (GL_TEXTURE_BINDING_2D_ARRAY);
inline constexpr auto value_GL_TEXTURE_BINDING_2D_MULTISAMPLE = (GL_TEXTURE_BINDING_2D_MULTISAMPLE);
inline constexpr auto value_GL_TEXTURE_BINDING_2D_MULTISAMPLE_ARRAY = (GL_TEXTURE_BINDING_2D_MULTISAMPLE_ARRAY);
inline constexpr auto value_GL_TEXTURE_BINDING_3D = (GL_TEXTURE_BINDING_3D);
inline constexpr auto value_GL_TEXTURE_BINDING_BUFFER = (GL_TEXTURE_BINDING_BUFFER);
inline constexpr auto value_GL_TEXTURE_BINDING_CUBE_MAP = (GL_TEXTURE_BINDING_CUBE_MAP);
inline constexpr auto value_GL_TEXTURE_BINDING_CUBE_MAP_ARRAY = (GL_TEXTURE_BINDING_CUBE_MAP_ARRAY);
inline constexpr auto value_GL_TEXTURE_BINDING_RECTANGLE = (GL_TEXTURE_BINDING_RECTANGLE);
inline constexpr auto value_GL_TEXTURE_BLUE_SIZE = (GL_TEXTURE_BLUE_SIZE);
inline constexpr auto value_GL_TEXTURE_BLUE_TYPE = (GL_TEXTURE_BLUE_TYPE);
inline constexpr auto value_GL_TEXTURE_BORDER_COLOR = (GL_TEXTURE_BORDER_COLOR);
inline constexpr auto value_GL_TEXTURE_BUFFER = (GL_TEXTURE_BUFFER);
inline constexpr auto value_GL_TEXTURE_BUFFER_DATA_STORE_BINDING = (GL_TEXTURE_BUFFER_DATA_STORE_BINDING);
inline constexpr auto value_GL_TEXTURE_COMPARE_FUNC = (GL_TEXTURE_COMPARE_FUNC);
inline constexpr auto value_GL_TEXTURE_COMPARE_MODE = (GL_TEXTURE_COMPARE_MODE);
inline constexpr auto value_GL_TEXTURE_COMPRESSED = (GL_TEXTURE_COMPRESSED);
inline constexpr auto value_GL_TEXTURE_COMPRESSED_IMAGE_SIZE = (GL_TEXTURE_COMPRESSED_IMAGE_SIZE);
inline constexpr auto value_GL_TEXTURE_COMPRESSION_HINT = (GL_TEXTURE_COMPRESSION_HINT);
inline constexpr auto value_GL_TEXTURE_CUBE_MAP = (GL_TEXTURE_CUBE_MAP);
inline constexpr auto value_GL_TEXTURE_CUBE_MAP_ARRAY = (GL_TEXTURE_CUBE_MAP_ARRAY);
inline constexpr auto value_GL_TEXTURE_CUBE_MAP_NEGATIVE_X = (GL_TEXTURE_CUBE_MAP_NEGATIVE_X);
inline constexpr auto value_GL_TEXTURE_CUBE_MAP_NEGATIVE_Y = (GL_TEXTURE_CUBE_MAP_NEGATIVE_Y);
inline constexpr auto value_GL_TEXTURE_CUBE_MAP_NEGATIVE_Z = (GL_TEXTURE_CUBE_MAP_NEGATIVE_Z);
inline constexpr auto value_GL_TEXTURE_CUBE_MAP_POSITIVE_X = (GL_TEXTURE_CUBE_MAP_POSITIVE_X);
inline constexpr auto value_GL_TEXTURE_CUBE_MAP_POSITIVE_Y = (GL_TEXTURE_CUBE_MAP_POSITIVE_Y);
inline constexpr auto value_GL_TEXTURE_CUBE_MAP_POSITIVE_Z = (GL_TEXTURE_CUBE_MAP_POSITIVE_Z);
inline constexpr auto value_GL_TEXTURE_CUBE_MAP_SEAMLESS = (GL_TEXTURE_CUBE_MAP_SEAMLESS);
inline constexpr auto value_GL_TEXTURE_DEPTH = (GL_TEXTURE_DEPTH);
inline constexpr auto value_GL_TEXTURE_DEPTH_SIZE = (GL_TEXTURE_DEPTH_SIZE);
inline constexpr auto value_GL_TEXTURE_DEPTH_TYPE = (GL_TEXTURE_DEPTH_TYPE);
inline constexpr auto value_GL_TEXTURE_FIXED_SAMPLE_LOCATIONS = (GL_TEXTURE_FIXED_SAMPLE_LOCATIONS);
inline constexpr auto value_GL_TEXTURE_GREEN_SIZE = (GL_TEXTURE_GREEN_SIZE);
inline constexpr auto value_GL_TEXTURE_GREEN_TYPE = (GL_TEXTURE_GREEN_TYPE);
inline constexpr auto value_GL_TEXTURE_HEIGHT = (GL_TEXTURE_HEIGHT);
inline constexpr auto value_GL_TEXTURE_INTERNAL_FORMAT = (GL_TEXTURE_INTERNAL_FORMAT);
inline constexpr auto value_GL_TEXTURE_LOD_BIAS = (GL_TEXTURE_LOD_BIAS);
inline constexpr auto value_GL_TEXTURE_MAG_FILTER = (GL_TEXTURE_MAG_FILTER);
inline constexpr auto value_GL_TEXTURE_MAX_LEVEL = (GL_TEXTURE_MAX_LEVEL);
inline constexpr auto value_GL_TEXTURE_MAX_LOD = (GL_TEXTURE_MAX_LOD);
inline constexpr auto value_GL_TEXTURE_MIN_FILTER = (GL_TEXTURE_MIN_FILTER);
inline constexpr auto value_GL_TEXTURE_MIN_LOD = (GL_TEXTURE_MIN_LOD);
inline constexpr auto value_GL_TEXTURE_RECTANGLE = (GL_TEXTURE_RECTANGLE);
inline constexpr auto value_GL_TEXTURE_RED_SIZE = (GL_TEXTURE_RED_SIZE);
inline constexpr auto value_GL_TEXTURE_RED_TYPE = (GL_TEXTURE_RED_TYPE);
inline constexpr auto value_GL_TEXTURE_SAMPLES = (GL_TEXTURE_SAMPLES);
inline constexpr auto value_GL_TEXTURE_SHARED_SIZE = (GL_TEXTURE_SHARED_SIZE);
inline constexpr auto value_GL_TEXTURE_STENCIL_SIZE = (GL_TEXTURE_STENCIL_SIZE);
inline constexpr auto value_GL_TEXTURE_SWIZZLE_A = (GL_TEXTURE_SWIZZLE_A);
inline constexpr auto value_GL_TEXTURE_SWIZZLE_B = (GL_TEXTURE_SWIZZLE_B);
inline constexpr auto value_GL_TEXTURE_SWIZZLE_G = (GL_TEXTURE_SWIZZLE_G);
inline constexpr auto value_GL_TEXTURE_SWIZZLE_R = (GL_TEXTURE_SWIZZLE_R);
inline constexpr auto value_GL_TEXTURE_SWIZZLE_RGBA = (GL_TEXTURE_SWIZZLE_RGBA);
inline constexpr auto value_GL_TEXTURE_WIDTH = (GL_TEXTURE_WIDTH);
inline constexpr auto value_GL_TEXTURE_WRAP_R = (GL_TEXTURE_WRAP_R);
inline constexpr auto value_GL_TEXTURE_WRAP_S = (GL_TEXTURE_WRAP_S);
inline constexpr auto value_GL_TEXTURE_WRAP_T = (GL_TEXTURE_WRAP_T);
inline constexpr auto value_GL_TIMEOUT_EXPIRED = (GL_TIMEOUT_EXPIRED);
inline constexpr auto value_GL_TIMEOUT_IGNORED = (GL_TIMEOUT_IGNORED);
inline constexpr auto value_GL_TIMESTAMP = (GL_TIMESTAMP);
inline constexpr auto value_GL_TIME_ELAPSED = (GL_TIME_ELAPSED);
inline constexpr auto value_GL_TRANSFORM_FEEDBACK = (GL_TRANSFORM_FEEDBACK);
inline constexpr auto value_GL_TRANSFORM_FEEDBACK_BINDING = (GL_TRANSFORM_FEEDBACK_BINDING);
inline constexpr auto value_GL_TRANSFORM_FEEDBACK_BUFFER = (GL_TRANSFORM_FEEDBACK_BUFFER);
inline constexpr auto value_GL_TRANSFORM_FEEDBACK_BUFFER_ACTIVE = (GL_TRANSFORM_FEEDBACK_BUFFER_ACTIVE);
inline constexpr auto value_GL_TRANSFORM_FEEDBACK_BUFFER_BINDING = (GL_TRANSFORM_FEEDBACK_BUFFER_BINDING);
inline constexpr auto value_GL_TRANSFORM_FEEDBACK_BUFFER_MODE = (GL_TRANSFORM_FEEDBACK_BUFFER_MODE);
inline constexpr auto value_GL_TRANSFORM_FEEDBACK_BUFFER_PAUSED = (GL_TRANSFORM_FEEDBACK_BUFFER_PAUSED);
inline constexpr auto value_GL_TRANSFORM_FEEDBACK_BUFFER_SIZE = (GL_TRANSFORM_FEEDBACK_BUFFER_SIZE);
inline constexpr auto value_GL_TRANSFORM_FEEDBACK_BUFFER_START = (GL_TRANSFORM_FEEDBACK_BUFFER_START);
inline constexpr auto value_GL_TRANSFORM_FEEDBACK_PRIMITIVES_WRITTEN = (GL_TRANSFORM_FEEDBACK_PRIMITIVES_WRITTEN);
inline constexpr auto value_GL_TRANSFORM_FEEDBACK_VARYINGS = (GL_TRANSFORM_FEEDBACK_VARYINGS);
inline constexpr auto value_GL_TRANSFORM_FEEDBACK_VARYING_MAX_LENGTH = (GL_TRANSFORM_FEEDBACK_VARYING_MAX_LENGTH);
inline constexpr auto value_GL_TRIANGLES = (GL_TRIANGLES);
inline constexpr auto value_GL_TRIANGLES_ADJACENCY = (GL_TRIANGLES_ADJACENCY);
inline constexpr auto value_GL_TRIANGLE_FAN = (GL_TRIANGLE_FAN);
inline constexpr auto value_GL_TRIANGLE_STRIP = (GL_TRIANGLE_STRIP);
inline constexpr auto value_GL_TRIANGLE_STRIP_ADJACENCY = (GL_TRIANGLE_STRIP_ADJACENCY);
inline constexpr auto value_GL_TRUE = (GL_TRUE);
inline constexpr auto value_GL_UNDEFINED_VERTEX = (GL_UNDEFINED_VERTEX);
inline constexpr auto value_GL_UNIFORM_ARRAY_STRIDE = (GL_UNIFORM_ARRAY_STRIDE);
inline constexpr auto value_GL_UNIFORM_BLOCK_ACTIVE_UNIFORMS = (GL_UNIFORM_BLOCK_ACTIVE_UNIFORMS);
inline constexpr auto value_GL_UNIFORM_BLOCK_ACTIVE_UNIFORM_INDICES = (GL_UNIFORM_BLOCK_ACTIVE_UNIFORM_INDICES);
inline constexpr auto value_GL_UNIFORM_BLOCK_BINDING = (GL_UNIFORM_BLOCK_BINDING);
inline constexpr auto value_GL_UNIFORM_BLOCK_DATA_SIZE = (GL_UNIFORM_BLOCK_DATA_SIZE);
inline constexpr auto value_GL_UNIFORM_BLOCK_INDEX = (GL_UNIFORM_BLOCK_INDEX);
inline constexpr auto value_GL_UNIFORM_BLOCK_NAME_LENGTH = (GL_UNIFORM_BLOCK_NAME_LENGTH);
inline constexpr auto value_GL_UNIFORM_BLOCK_REFERENCED_BY_FRAGMENT_SHADER = (GL_UNIFORM_BLOCK_REFERENCED_BY_FRAGMENT_SHADER);
inline constexpr auto value_GL_UNIFORM_BLOCK_REFERENCED_BY_GEOMETRY_SHADER = (GL_UNIFORM_BLOCK_REFERENCED_BY_GEOMETRY_SHADER);
inline constexpr auto value_GL_UNIFORM_BLOCK_REFERENCED_BY_TESS_CONTROL_SHADER = (GL_UNIFORM_BLOCK_REFERENCED_BY_TESS_CONTROL_SHADER);
inline constexpr auto value_GL_UNIFORM_BLOCK_REFERENCED_BY_TESS_EVALUATION_SHADER = (GL_UNIFORM_BLOCK_REFERENCED_BY_TESS_EVALUATION_SHADER);
inline constexpr auto value_GL_UNIFORM_BLOCK_REFERENCED_BY_VERTEX_SHADER = (GL_UNIFORM_BLOCK_REFERENCED_BY_VERTEX_SHADER);
inline constexpr auto value_GL_UNIFORM_BUFFER = (GL_UNIFORM_BUFFER);
inline constexpr auto value_GL_UNIFORM_BUFFER_BINDING = (GL_UNIFORM_BUFFER_BINDING);
inline constexpr auto value_GL_UNIFORM_BUFFER_OFFSET_ALIGNMENT = (GL_UNIFORM_BUFFER_OFFSET_ALIGNMENT);
inline constexpr auto value_GL_UNIFORM_BUFFER_SIZE = (GL_UNIFORM_BUFFER_SIZE);
inline constexpr auto value_GL_UNIFORM_BUFFER_START = (GL_UNIFORM_BUFFER_START);
inline constexpr auto value_GL_UNIFORM_IS_ROW_MAJOR = (GL_UNIFORM_IS_ROW_MAJOR);
inline constexpr auto value_GL_UNIFORM_MATRIX_STRIDE = (GL_UNIFORM_MATRIX_STRIDE);
inline constexpr auto value_GL_UNIFORM_NAME_LENGTH = (GL_UNIFORM_NAME_LENGTH);
inline constexpr auto value_GL_UNIFORM_OFFSET = (GL_UNIFORM_OFFSET);
inline constexpr auto value_GL_UNIFORM_SIZE = (GL_UNIFORM_SIZE);
inline constexpr auto value_GL_UNIFORM_TYPE = (GL_UNIFORM_TYPE);
inline constexpr auto value_GL_UNPACK_ALIGNMENT = (GL_UNPACK_ALIGNMENT);
inline constexpr auto value_GL_UNPACK_IMAGE_HEIGHT = (GL_UNPACK_IMAGE_HEIGHT);
inline constexpr auto value_GL_UNPACK_LSB_FIRST = (GL_UNPACK_LSB_FIRST);
inline constexpr auto value_GL_UNPACK_ROW_LENGTH = (GL_UNPACK_ROW_LENGTH);
inline constexpr auto value_GL_UNPACK_SKIP_IMAGES = (GL_UNPACK_SKIP_IMAGES);
inline constexpr auto value_GL_UNPACK_SKIP_PIXELS = (GL_UNPACK_SKIP_PIXELS);
inline constexpr auto value_GL_UNPACK_SKIP_ROWS = (GL_UNPACK_SKIP_ROWS);
inline constexpr auto value_GL_UNPACK_SWAP_BYTES = (GL_UNPACK_SWAP_BYTES);
inline constexpr auto value_GL_UNSIGNALED = (GL_UNSIGNALED);
inline constexpr auto value_GL_UNSIGNED_BYTE = (GL_UNSIGNED_BYTE);
inline constexpr auto value_GL_UNSIGNED_BYTE_2_3_3_REV = (GL_UNSIGNED_BYTE_2_3_3_REV);
inline constexpr auto value_GL_UNSIGNED_BYTE_3_3_2 = (GL_UNSIGNED_BYTE_3_3_2);
inline constexpr auto value_GL_UNSIGNED_INT = (GL_UNSIGNED_INT);
inline constexpr auto value_GL_UNSIGNED_INT_10F_11F_11F_REV = (GL_UNSIGNED_INT_10F_11F_11F_REV);
inline constexpr auto value_GL_UNSIGNED_INT_10_10_10_2 = (GL_UNSIGNED_INT_10_10_10_2);
inline constexpr auto value_GL_UNSIGNED_INT_24_8 = (GL_UNSIGNED_INT_24_8);
inline constexpr auto value_GL_UNSIGNED_INT_2_10_10_10_REV = (GL_UNSIGNED_INT_2_10_10_10_REV);
inline constexpr auto value_GL_UNSIGNED_INT_5_9_9_9_REV = (GL_UNSIGNED_INT_5_9_9_9_REV);
inline constexpr auto value_GL_UNSIGNED_INT_8_8_8_8 = (GL_UNSIGNED_INT_8_8_8_8);
inline constexpr auto value_GL_UNSIGNED_INT_8_8_8_8_REV = (GL_UNSIGNED_INT_8_8_8_8_REV);
inline constexpr auto value_GL_UNSIGNED_INT_SAMPLER_1D = (GL_UNSIGNED_INT_SAMPLER_1D);
inline constexpr auto value_GL_UNSIGNED_INT_SAMPLER_1D_ARRAY = (GL_UNSIGNED_INT_SAMPLER_1D_ARRAY);
inline constexpr auto value_GL_UNSIGNED_INT_SAMPLER_2D = (GL_UNSIGNED_INT_SAMPLER_2D);
inline constexpr auto value_GL_UNSIGNED_INT_SAMPLER_2D_ARRAY = (GL_UNSIGNED_INT_SAMPLER_2D_ARRAY);
inline constexpr auto value_GL_UNSIGNED_INT_SAMPLER_2D_MULTISAMPLE = (GL_UNSIGNED_INT_SAMPLER_2D_MULTISAMPLE);
inline constexpr auto value_GL_UNSIGNED_INT_SAMPLER_2D_MULTISAMPLE_ARRAY = (GL_UNSIGNED_INT_SAMPLER_2D_MULTISAMPLE_ARRAY);
inline constexpr auto value_GL_UNSIGNED_INT_SAMPLER_2D_RECT = (GL_UNSIGNED_INT_SAMPLER_2D_RECT);
inline constexpr auto value_GL_UNSIGNED_INT_SAMPLER_3D = (GL_UNSIGNED_INT_SAMPLER_3D);
inline constexpr auto value_GL_UNSIGNED_INT_SAMPLER_BUFFER = (GL_UNSIGNED_INT_SAMPLER_BUFFER);
inline constexpr auto value_GL_UNSIGNED_INT_SAMPLER_CUBE = (GL_UNSIGNED_INT_SAMPLER_CUBE);
inline constexpr auto value_GL_UNSIGNED_INT_SAMPLER_CUBE_MAP_ARRAY = (GL_UNSIGNED_INT_SAMPLER_CUBE_MAP_ARRAY);
inline constexpr auto value_GL_UNSIGNED_INT_VEC2 = (GL_UNSIGNED_INT_VEC2);
inline constexpr auto value_GL_UNSIGNED_INT_VEC3 = (GL_UNSIGNED_INT_VEC3);
inline constexpr auto value_GL_UNSIGNED_INT_VEC4 = (GL_UNSIGNED_INT_VEC4);
inline constexpr auto value_GL_UNSIGNED_NORMALIZED = (GL_UNSIGNED_NORMALIZED);
inline constexpr auto value_GL_UNSIGNED_SHORT = (GL_UNSIGNED_SHORT);
inline constexpr auto value_GL_UNSIGNED_SHORT_1_5_5_5_REV = (GL_UNSIGNED_SHORT_1_5_5_5_REV);
inline constexpr auto value_GL_UNSIGNED_SHORT_4_4_4_4 = (GL_UNSIGNED_SHORT_4_4_4_4);
inline constexpr auto value_GL_UNSIGNED_SHORT_4_4_4_4_REV = (GL_UNSIGNED_SHORT_4_4_4_4_REV);
inline constexpr auto value_GL_UNSIGNED_SHORT_5_5_5_1 = (GL_UNSIGNED_SHORT_5_5_5_1);
inline constexpr auto value_GL_UNSIGNED_SHORT_5_6_5 = (GL_UNSIGNED_SHORT_5_6_5);
inline constexpr auto value_GL_UNSIGNED_SHORT_5_6_5_REV = (GL_UNSIGNED_SHORT_5_6_5_REV);
inline constexpr auto value_GL_UPPER_LEFT = (GL_UPPER_LEFT);
inline constexpr auto value_GL_VALIDATE_STATUS = (GL_VALIDATE_STATUS);
inline constexpr auto value_GL_VENDOR = (GL_VENDOR);
inline constexpr auto value_GL_VERSION = (GL_VERSION);
inline constexpr auto value_GL_VERSION_1_0 = (GL_VERSION_1_0);
inline constexpr auto value_GL_VERSION_1_1 = (GL_VERSION_1_1);
inline constexpr auto value_GL_VERSION_1_2 = (GL_VERSION_1_2);
inline constexpr auto value_GL_VERSION_1_3 = (GL_VERSION_1_3);
inline constexpr auto value_GL_VERSION_1_4 = (GL_VERSION_1_4);
inline constexpr auto value_GL_VERSION_1_5 = (GL_VERSION_1_5);
inline constexpr auto value_GL_VERSION_2_0 = (GL_VERSION_2_0);
inline constexpr auto value_GL_VERSION_2_1 = (GL_VERSION_2_1);
inline constexpr auto value_GL_VERSION_3_0 = (GL_VERSION_3_0);
inline constexpr auto value_GL_VERSION_3_1 = (GL_VERSION_3_1);
inline constexpr auto value_GL_VERSION_3_2 = (GL_VERSION_3_2);
inline constexpr auto value_GL_VERSION_3_3 = (GL_VERSION_3_3);
inline constexpr auto value_GL_VERSION_4_0 = (GL_VERSION_4_0);
inline constexpr auto value_GL_VERSION_4_1 = (GL_VERSION_4_1);
inline constexpr auto value_GL_VERTEX_ARRAY_BINDING = (GL_VERTEX_ARRAY_BINDING);
inline constexpr auto value_GL_VERTEX_ATTRIB_ARRAY_BUFFER_BINDING = (GL_VERTEX_ATTRIB_ARRAY_BUFFER_BINDING);
inline constexpr auto value_GL_VERTEX_ATTRIB_ARRAY_DIVISOR = (GL_VERTEX_ATTRIB_ARRAY_DIVISOR);
inline constexpr auto value_GL_VERTEX_ATTRIB_ARRAY_ENABLED = (GL_VERTEX_ATTRIB_ARRAY_ENABLED);
inline constexpr auto value_GL_VERTEX_ATTRIB_ARRAY_INTEGER = (GL_VERTEX_ATTRIB_ARRAY_INTEGER);
inline constexpr auto value_GL_VERTEX_ATTRIB_ARRAY_NORMALIZED = (GL_VERTEX_ATTRIB_ARRAY_NORMALIZED);
inline constexpr auto value_GL_VERTEX_ATTRIB_ARRAY_POINTER = (GL_VERTEX_ATTRIB_ARRAY_POINTER);
inline constexpr auto value_GL_VERTEX_ATTRIB_ARRAY_SIZE = (GL_VERTEX_ATTRIB_ARRAY_SIZE);
inline constexpr auto value_GL_VERTEX_ATTRIB_ARRAY_STRIDE = (GL_VERTEX_ATTRIB_ARRAY_STRIDE);
inline constexpr auto value_GL_VERTEX_ATTRIB_ARRAY_TYPE = (GL_VERTEX_ATTRIB_ARRAY_TYPE);
inline constexpr auto value_GL_VERTEX_PROGRAM_POINT_SIZE = (GL_VERTEX_PROGRAM_POINT_SIZE);
inline constexpr auto value_GL_VERTEX_SHADER = (GL_VERTEX_SHADER);
inline constexpr auto value_GL_VERTEX_SHADER_BIT = (GL_VERTEX_SHADER_BIT);
inline constexpr auto value_GL_VIEWPORT = (GL_VIEWPORT);
inline constexpr auto value_GL_VIEWPORT_BOUNDS_RANGE = (GL_VIEWPORT_BOUNDS_RANGE);
inline constexpr auto value_GL_VIEWPORT_INDEX_PROVOKING_VERTEX = (GL_VIEWPORT_INDEX_PROVOKING_VERTEX);
inline constexpr auto value_GL_VIEWPORT_SUBPIXEL_BITS = (GL_VIEWPORT_SUBPIXEL_BITS);
inline constexpr auto value_GL_WAIT_FAILED = (GL_WAIT_FAILED);
inline constexpr auto value_GL_WRITE_ONLY = (GL_WRITE_ONLY);
inline constexpr auto value_GL_XOR = (GL_XOR);
inline constexpr auto value_GL_ZERO = (GL_ZERO);
inline auto& value_glActiveShaderProgram = glActiveShaderProgram;
inline auto& value_glActiveTexture = glActiveTexture;
inline auto& value_glAttachShader = glAttachShader;
inline auto& value_glBeginConditionalRender = glBeginConditionalRender;
inline auto& value_glBeginQuery = glBeginQuery;
inline auto& value_glBeginQueryIndexed = glBeginQueryIndexed;
inline auto& value_glBeginTransformFeedback = glBeginTransformFeedback;
inline auto& value_glBindAttribLocation = glBindAttribLocation;
inline auto& value_glBindBuffer = glBindBuffer;
inline auto& value_glBindBufferBase = glBindBufferBase;
inline auto& value_glBindBufferRange = glBindBufferRange;
inline auto& value_glBindFragDataLocation = glBindFragDataLocation;
inline auto& value_glBindFragDataLocationIndexed = glBindFragDataLocationIndexed;
inline auto& value_glBindFramebuffer = glBindFramebuffer;
inline auto& value_glBindProgramPipeline = glBindProgramPipeline;
inline auto& value_glBindRenderbuffer = glBindRenderbuffer;
inline auto& value_glBindSampler = glBindSampler;
inline auto& value_glBindTexture = glBindTexture;
inline auto& value_glBindTransformFeedback = glBindTransformFeedback;
inline auto& value_glBindVertexArray = glBindVertexArray;
inline auto& value_glBlendColor = glBlendColor;
inline auto& value_glBlendEquation = glBlendEquation;
inline auto& value_glBlendEquationSeparate = glBlendEquationSeparate;
inline auto& value_glBlendEquationSeparatei = glBlendEquationSeparatei;
inline auto& value_glBlendEquationi = glBlendEquationi;
inline auto& value_glBlendFunc = glBlendFunc;
inline auto& value_glBlendFuncSeparate = glBlendFuncSeparate;
inline auto& value_glBlendFuncSeparatei = glBlendFuncSeparatei;
inline auto& value_glBlendFunci = glBlendFunci;
inline auto& value_glBlitFramebuffer = glBlitFramebuffer;
inline auto& value_glBufferData = glBufferData;
inline auto& value_glBufferSubData = glBufferSubData;
inline auto& value_glCheckFramebufferStatus = glCheckFramebufferStatus;
inline auto& value_glClampColor = glClampColor;
inline auto& value_glClear = glClear;
inline auto& value_glClearBufferfi = glClearBufferfi;
inline auto& value_glClearBufferfv = glClearBufferfv;
inline auto& value_glClearBufferiv = glClearBufferiv;
inline auto& value_glClearBufferuiv = glClearBufferuiv;
inline auto& value_glClearColor = glClearColor;
inline auto& value_glClearDepth = glClearDepth;
inline auto& value_glClearDepthf = glClearDepthf;
inline auto& value_glClearStencil = glClearStencil;
inline auto& value_glClientWaitSync = glClientWaitSync;
inline auto& value_glColorMask = glColorMask;
inline auto& value_glColorMaski = glColorMaski;
inline auto& value_glColorP3ui = glColorP3ui;
inline auto& value_glColorP3uiv = glColorP3uiv;
inline auto& value_glColorP4ui = glColorP4ui;
inline auto& value_glColorP4uiv = glColorP4uiv;
inline auto& value_glCompileShader = glCompileShader;
inline auto& value_glCompressedTexImage1D = glCompressedTexImage1D;
inline auto& value_glCompressedTexImage2D = glCompressedTexImage2D;
inline auto& value_glCompressedTexImage3D = glCompressedTexImage3D;
inline auto& value_glCompressedTexSubImage1D = glCompressedTexSubImage1D;
inline auto& value_glCompressedTexSubImage2D = glCompressedTexSubImage2D;
inline auto& value_glCompressedTexSubImage3D = glCompressedTexSubImage3D;
inline auto& value_glCopyBufferSubData = glCopyBufferSubData;
inline auto& value_glCopyTexImage1D = glCopyTexImage1D;
inline auto& value_glCopyTexImage2D = glCopyTexImage2D;
inline auto& value_glCopyTexSubImage1D = glCopyTexSubImage1D;
inline auto& value_glCopyTexSubImage2D = glCopyTexSubImage2D;
inline auto& value_glCopyTexSubImage3D = glCopyTexSubImage3D;
inline auto& value_glCreateProgram = glCreateProgram;
inline auto& value_glCreateShader = glCreateShader;
inline auto& value_glCreateShaderProgramv = glCreateShaderProgramv;
inline auto& value_glCullFace = glCullFace;
inline auto& value_glDeleteBuffers = glDeleteBuffers;
inline auto& value_glDeleteFramebuffers = glDeleteFramebuffers;
inline auto& value_glDeleteProgram = glDeleteProgram;
inline auto& value_glDeleteProgramPipelines = glDeleteProgramPipelines;
inline auto& value_glDeleteQueries = glDeleteQueries;
inline auto& value_glDeleteRenderbuffers = glDeleteRenderbuffers;
inline auto& value_glDeleteSamplers = glDeleteSamplers;
inline auto& value_glDeleteShader = glDeleteShader;
inline auto& value_glDeleteSync = glDeleteSync;
inline auto& value_glDeleteTextures = glDeleteTextures;
inline auto& value_glDeleteTransformFeedbacks = glDeleteTransformFeedbacks;
inline auto& value_glDeleteVertexArrays = glDeleteVertexArrays;
inline auto& value_glDepthFunc = glDepthFunc;
inline auto& value_glDepthMask = glDepthMask;
inline auto& value_glDepthRange = glDepthRange;
inline auto& value_glDepthRangeArrayv = glDepthRangeArrayv;
inline auto& value_glDepthRangeIndexed = glDepthRangeIndexed;
inline auto& value_glDepthRangef = glDepthRangef;
inline auto& value_glDetachShader = glDetachShader;
inline auto& value_glDisable = glDisable;
inline auto& value_glDisableVertexAttribArray = glDisableVertexAttribArray;
inline auto& value_glDisablei = glDisablei;
inline auto& value_glDrawArrays = glDrawArrays;
inline auto& value_glDrawArraysIndirect = glDrawArraysIndirect;
inline auto& value_glDrawArraysInstanced = glDrawArraysInstanced;
inline auto& value_glDrawBuffer = glDrawBuffer;
inline auto& value_glDrawBuffers = glDrawBuffers;
inline auto& value_glDrawElements = glDrawElements;
inline auto& value_glDrawElementsBaseVertex = glDrawElementsBaseVertex;
inline auto& value_glDrawElementsIndirect = glDrawElementsIndirect;
inline auto& value_glDrawElementsInstanced = glDrawElementsInstanced;
inline auto& value_glDrawElementsInstancedBaseVertex = glDrawElementsInstancedBaseVertex;
inline auto& value_glDrawRangeElements = glDrawRangeElements;
inline auto& value_glDrawRangeElementsBaseVertex = glDrawRangeElementsBaseVertex;
inline auto& value_glDrawTransformFeedback = glDrawTransformFeedback;
inline auto& value_glDrawTransformFeedbackStream = glDrawTransformFeedbackStream;
inline auto& value_glEnable = glEnable;
inline auto& value_glEnableVertexAttribArray = glEnableVertexAttribArray;
inline auto& value_glEnablei = glEnablei;
inline auto& value_glEndConditionalRender = glEndConditionalRender;
inline auto& value_glEndQuery = glEndQuery;
inline auto& value_glEndQueryIndexed = glEndQueryIndexed;
inline auto& value_glEndTransformFeedback = glEndTransformFeedback;
inline auto& value_glFenceSync = glFenceSync;
inline auto& value_glFinish = glFinish;
inline auto& value_glFlush = glFlush;
inline auto& value_glFlushMappedBufferRange = glFlushMappedBufferRange;
inline auto& value_glFramebufferRenderbuffer = glFramebufferRenderbuffer;
inline auto& value_glFramebufferTexture = glFramebufferTexture;
inline auto& value_glFramebufferTexture1D = glFramebufferTexture1D;
inline auto& value_glFramebufferTexture2D = glFramebufferTexture2D;
inline auto& value_glFramebufferTexture3D = glFramebufferTexture3D;
inline auto& value_glFramebufferTextureLayer = glFramebufferTextureLayer;
inline auto& value_glFrontFace = glFrontFace;
inline auto& value_glGenBuffers = glGenBuffers;
inline auto& value_glGenFramebuffers = glGenFramebuffers;
inline auto& value_glGenProgramPipelines = glGenProgramPipelines;
inline auto& value_glGenQueries = glGenQueries;
inline auto& value_glGenRenderbuffers = glGenRenderbuffers;
inline auto& value_glGenSamplers = glGenSamplers;
inline auto& value_glGenTextures = glGenTextures;
inline auto& value_glGenTransformFeedbacks = glGenTransformFeedbacks;
inline auto& value_glGenVertexArrays = glGenVertexArrays;
inline auto& value_glGenerateMipmap = glGenerateMipmap;
inline auto& value_glGetActiveAttrib = glGetActiveAttrib;
inline auto& value_glGetActiveSubroutineName = glGetActiveSubroutineName;
inline auto& value_glGetActiveSubroutineUniformName = glGetActiveSubroutineUniformName;
inline auto& value_glGetActiveSubroutineUniformiv = glGetActiveSubroutineUniformiv;
inline auto& value_glGetActiveUniform = glGetActiveUniform;
inline auto& value_glGetActiveUniformBlockName = glGetActiveUniformBlockName;
inline auto& value_glGetActiveUniformBlockiv = glGetActiveUniformBlockiv;
inline auto& value_glGetActiveUniformName = glGetActiveUniformName;
inline auto& value_glGetActiveUniformsiv = glGetActiveUniformsiv;
inline auto& value_glGetAttachedShaders = glGetAttachedShaders;
inline auto& value_glGetAttribLocation = glGetAttribLocation;
inline auto& value_glGetBooleani_v = glGetBooleani_v;
inline auto& value_glGetBooleanv = glGetBooleanv;
inline auto& value_glGetBufferParameteri64v = glGetBufferParameteri64v;
inline auto& value_glGetBufferParameteriv = glGetBufferParameteriv;
inline auto& value_glGetBufferPointerv = glGetBufferPointerv;
inline auto& value_glGetBufferSubData = glGetBufferSubData;
inline auto& value_glGetCompressedTexImage = glGetCompressedTexImage;
inline auto& value_glGetDoublei_v = glGetDoublei_v;
inline auto& value_glGetDoublev = glGetDoublev;
inline auto& value_glGetError = glGetError;
inline auto& value_glGetFloati_v = glGetFloati_v;
inline auto& value_glGetFloatv = glGetFloatv;
inline auto& value_glGetFragDataIndex = glGetFragDataIndex;
inline auto& value_glGetFragDataLocation = glGetFragDataLocation;
inline auto& value_glGetFramebufferAttachmentParameteriv = glGetFramebufferAttachmentParameteriv;
inline auto& value_glGetInteger64i_v = glGetInteger64i_v;
inline auto& value_glGetInteger64v = glGetInteger64v;
inline auto& value_glGetIntegeri_v = glGetIntegeri_v;
inline auto& value_glGetIntegerv = glGetIntegerv;
inline auto& value_glGetMultisamplefv = glGetMultisamplefv;
inline auto& value_glGetProgramBinary = glGetProgramBinary;
inline auto& value_glGetProgramInfoLog = glGetProgramInfoLog;
inline auto& value_glGetProgramPipelineInfoLog = glGetProgramPipelineInfoLog;
inline auto& value_glGetProgramPipelineiv = glGetProgramPipelineiv;
inline auto& value_glGetProgramStageiv = glGetProgramStageiv;
inline auto& value_glGetProgramiv = glGetProgramiv;
inline auto& value_glGetQueryIndexediv = glGetQueryIndexediv;
inline auto& value_glGetQueryObjecti64v = glGetQueryObjecti64v;
inline auto& value_glGetQueryObjectiv = glGetQueryObjectiv;
inline auto& value_glGetQueryObjectui64v = glGetQueryObjectui64v;
inline auto& value_glGetQueryObjectuiv = glGetQueryObjectuiv;
inline auto& value_glGetQueryiv = glGetQueryiv;
inline auto& value_glGetRenderbufferParameteriv = glGetRenderbufferParameteriv;
inline auto& value_glGetSamplerParameterIiv = glGetSamplerParameterIiv;
inline auto& value_glGetSamplerParameterIuiv = glGetSamplerParameterIuiv;
inline auto& value_glGetSamplerParameterfv = glGetSamplerParameterfv;
inline auto& value_glGetSamplerParameteriv = glGetSamplerParameteriv;
inline auto& value_glGetShaderInfoLog = glGetShaderInfoLog;
inline auto& value_glGetShaderPrecisionFormat = glGetShaderPrecisionFormat;
inline auto& value_glGetShaderSource = glGetShaderSource;
inline auto& value_glGetShaderiv = glGetShaderiv;
inline auto& value_glGetString = glGetString;
inline auto& value_glGetStringi = glGetStringi;
inline auto& value_glGetSubroutineIndex = glGetSubroutineIndex;
inline auto& value_glGetSubroutineUniformLocation = glGetSubroutineUniformLocation;
inline auto& value_glGetSynciv = glGetSynciv;
inline auto& value_glGetTexImage = glGetTexImage;
inline auto& value_glGetTexLevelParameterfv = glGetTexLevelParameterfv;
inline auto& value_glGetTexLevelParameteriv = glGetTexLevelParameteriv;
inline auto& value_glGetTexParameterIiv = glGetTexParameterIiv;
inline auto& value_glGetTexParameterIuiv = glGetTexParameterIuiv;
inline auto& value_glGetTexParameterfv = glGetTexParameterfv;
inline auto& value_glGetTexParameteriv = glGetTexParameteriv;
inline auto& value_glGetTransformFeedbackVarying = glGetTransformFeedbackVarying;
inline auto& value_glGetUniformBlockIndex = glGetUniformBlockIndex;
inline auto& value_glGetUniformIndices = glGetUniformIndices;
inline auto& value_glGetUniformLocation = glGetUniformLocation;
inline auto& value_glGetUniformSubroutineuiv = glGetUniformSubroutineuiv;
inline auto& value_glGetUniformdv = glGetUniformdv;
inline auto& value_glGetUniformfv = glGetUniformfv;
inline auto& value_glGetUniformiv = glGetUniformiv;
inline auto& value_glGetUniformuiv = glGetUniformuiv;
inline auto& value_glGetVertexAttribIiv = glGetVertexAttribIiv;
inline auto& value_glGetVertexAttribIuiv = glGetVertexAttribIuiv;
inline auto& value_glGetVertexAttribLdv = glGetVertexAttribLdv;
inline auto& value_glGetVertexAttribPointerv = glGetVertexAttribPointerv;
inline auto& value_glGetVertexAttribdv = glGetVertexAttribdv;
inline auto& value_glGetVertexAttribfv = glGetVertexAttribfv;
inline auto& value_glGetVertexAttribiv = glGetVertexAttribiv;
inline auto& value_glHint = glHint;
inline auto& value_glIsBuffer = glIsBuffer;
inline auto& value_glIsEnabled = glIsEnabled;
inline auto& value_glIsEnabledi = glIsEnabledi;
inline auto& value_glIsFramebuffer = glIsFramebuffer;
inline auto& value_glIsProgram = glIsProgram;
inline auto& value_glIsProgramPipeline = glIsProgramPipeline;
inline auto& value_glIsQuery = glIsQuery;
inline auto& value_glIsRenderbuffer = glIsRenderbuffer;
inline auto& value_glIsSampler = glIsSampler;
inline auto& value_glIsShader = glIsShader;
inline auto& value_glIsSync = glIsSync;
inline auto& value_glIsTexture = glIsTexture;
inline auto& value_glIsTransformFeedback = glIsTransformFeedback;
inline auto& value_glIsVertexArray = glIsVertexArray;
inline auto& value_glLineWidth = glLineWidth;
inline auto& value_glLinkProgram = glLinkProgram;
inline auto& value_glLogicOp = glLogicOp;
inline auto& value_glMapBuffer = glMapBuffer;
inline auto& value_glMapBufferRange = glMapBufferRange;
inline auto& value_glMinSampleShading = glMinSampleShading;
inline auto& value_glMultiDrawArrays = glMultiDrawArrays;
inline auto& value_glMultiDrawElements = glMultiDrawElements;
inline auto& value_glMultiDrawElementsBaseVertex = glMultiDrawElementsBaseVertex;
inline auto& value_glMultiTexCoordP1ui = glMultiTexCoordP1ui;
inline auto& value_glMultiTexCoordP1uiv = glMultiTexCoordP1uiv;
inline auto& value_glMultiTexCoordP2ui = glMultiTexCoordP2ui;
inline auto& value_glMultiTexCoordP2uiv = glMultiTexCoordP2uiv;
inline auto& value_glMultiTexCoordP3ui = glMultiTexCoordP3ui;
inline auto& value_glMultiTexCoordP3uiv = glMultiTexCoordP3uiv;
inline auto& value_glMultiTexCoordP4ui = glMultiTexCoordP4ui;
inline auto& value_glMultiTexCoordP4uiv = glMultiTexCoordP4uiv;
inline auto& value_glNormalP3ui = glNormalP3ui;
inline auto& value_glNormalP3uiv = glNormalP3uiv;
inline auto& value_glPatchParameterfv = glPatchParameterfv;
inline auto& value_glPatchParameteri = glPatchParameteri;
inline auto& value_glPauseTransformFeedback = glPauseTransformFeedback;
inline auto& value_glPixelStoref = glPixelStoref;
inline auto& value_glPixelStorei = glPixelStorei;
inline auto& value_glPointParameterf = glPointParameterf;
inline auto& value_glPointParameterfv = glPointParameterfv;
inline auto& value_glPointParameteri = glPointParameteri;
inline auto& value_glPointParameteriv = glPointParameteriv;
inline auto& value_glPointSize = glPointSize;
inline auto& value_glPolygonMode = glPolygonMode;
inline auto& value_glPolygonOffset = glPolygonOffset;
inline auto& value_glPrimitiveRestartIndex = glPrimitiveRestartIndex;
inline auto& value_glProgramBinary = glProgramBinary;
inline auto& value_glProgramParameteri = glProgramParameteri;
inline auto& value_glProgramUniform1d = glProgramUniform1d;
inline auto& value_glProgramUniform1dv = glProgramUniform1dv;
inline auto& value_glProgramUniform1f = glProgramUniform1f;
inline auto& value_glProgramUniform1fv = glProgramUniform1fv;
inline auto& value_glProgramUniform1i = glProgramUniform1i;
inline auto& value_glProgramUniform1iv = glProgramUniform1iv;
inline auto& value_glProgramUniform1ui = glProgramUniform1ui;
inline auto& value_glProgramUniform1uiv = glProgramUniform1uiv;
inline auto& value_glProgramUniform2d = glProgramUniform2d;
inline auto& value_glProgramUniform2dv = glProgramUniform2dv;
inline auto& value_glProgramUniform2f = glProgramUniform2f;
inline auto& value_glProgramUniform2fv = glProgramUniform2fv;
inline auto& value_glProgramUniform2i = glProgramUniform2i;
inline auto& value_glProgramUniform2iv = glProgramUniform2iv;
inline auto& value_glProgramUniform2ui = glProgramUniform2ui;
inline auto& value_glProgramUniform2uiv = glProgramUniform2uiv;
inline auto& value_glProgramUniform3d = glProgramUniform3d;
inline auto& value_glProgramUniform3dv = glProgramUniform3dv;
inline auto& value_glProgramUniform3f = glProgramUniform3f;
inline auto& value_glProgramUniform3fv = glProgramUniform3fv;
inline auto& value_glProgramUniform3i = glProgramUniform3i;
inline auto& value_glProgramUniform3iv = glProgramUniform3iv;
inline auto& value_glProgramUniform3ui = glProgramUniform3ui;
inline auto& value_glProgramUniform3uiv = glProgramUniform3uiv;
inline auto& value_glProgramUniform4d = glProgramUniform4d;
inline auto& value_glProgramUniform4dv = glProgramUniform4dv;
inline auto& value_glProgramUniform4f = glProgramUniform4f;
inline auto& value_glProgramUniform4fv = glProgramUniform4fv;
inline auto& value_glProgramUniform4i = glProgramUniform4i;
inline auto& value_glProgramUniform4iv = glProgramUniform4iv;
inline auto& value_glProgramUniform4ui = glProgramUniform4ui;
inline auto& value_glProgramUniform4uiv = glProgramUniform4uiv;
inline auto& value_glProgramUniformMatrix2dv = glProgramUniformMatrix2dv;
inline auto& value_glProgramUniformMatrix2fv = glProgramUniformMatrix2fv;
inline auto& value_glProgramUniformMatrix2x3dv = glProgramUniformMatrix2x3dv;
inline auto& value_glProgramUniformMatrix2x3fv = glProgramUniformMatrix2x3fv;
inline auto& value_glProgramUniformMatrix2x4dv = glProgramUniformMatrix2x4dv;
inline auto& value_glProgramUniformMatrix2x4fv = glProgramUniformMatrix2x4fv;
inline auto& value_glProgramUniformMatrix3dv = glProgramUniformMatrix3dv;
inline auto& value_glProgramUniformMatrix3fv = glProgramUniformMatrix3fv;
inline auto& value_glProgramUniformMatrix3x2dv = glProgramUniformMatrix3x2dv;
inline auto& value_glProgramUniformMatrix3x2fv = glProgramUniformMatrix3x2fv;
inline auto& value_glProgramUniformMatrix3x4dv = glProgramUniformMatrix3x4dv;
inline auto& value_glProgramUniformMatrix3x4fv = glProgramUniformMatrix3x4fv;
inline auto& value_glProgramUniformMatrix4dv = glProgramUniformMatrix4dv;
inline auto& value_glProgramUniformMatrix4fv = glProgramUniformMatrix4fv;
inline auto& value_glProgramUniformMatrix4x2dv = glProgramUniformMatrix4x2dv;
inline auto& value_glProgramUniformMatrix4x2fv = glProgramUniformMatrix4x2fv;
inline auto& value_glProgramUniformMatrix4x3dv = glProgramUniformMatrix4x3dv;
inline auto& value_glProgramUniformMatrix4x3fv = glProgramUniformMatrix4x3fv;
inline auto& value_glProvokingVertex = glProvokingVertex;
inline auto& value_glQueryCounter = glQueryCounter;
inline auto& value_glReadBuffer = glReadBuffer;
inline auto& value_glReadPixels = glReadPixels;
inline auto& value_glReleaseShaderCompiler = glReleaseShaderCompiler;
inline auto& value_glRenderbufferStorage = glRenderbufferStorage;
inline auto& value_glRenderbufferStorageMultisample = glRenderbufferStorageMultisample;
inline auto& value_glResumeTransformFeedback = glResumeTransformFeedback;
inline auto& value_glSampleCoverage = glSampleCoverage;
inline auto& value_glSampleMaski = glSampleMaski;
inline auto& value_glSamplerParameterIiv = glSamplerParameterIiv;
inline auto& value_glSamplerParameterIuiv = glSamplerParameterIuiv;
inline auto& value_glSamplerParameterf = glSamplerParameterf;
inline auto& value_glSamplerParameterfv = glSamplerParameterfv;
inline auto& value_glSamplerParameteri = glSamplerParameteri;
inline auto& value_glSamplerParameteriv = glSamplerParameteriv;
inline auto& value_glScissor = glScissor;
inline auto& value_glScissorArrayv = glScissorArrayv;
inline auto& value_glScissorIndexed = glScissorIndexed;
inline auto& value_glScissorIndexedv = glScissorIndexedv;
inline auto& value_glSecondaryColorP3ui = glSecondaryColorP3ui;
inline auto& value_glSecondaryColorP3uiv = glSecondaryColorP3uiv;
inline auto& value_glShaderBinary = glShaderBinary;
inline auto& value_glShaderSource = glShaderSource;
inline auto& value_glStencilFunc = glStencilFunc;
inline auto& value_glStencilFuncSeparate = glStencilFuncSeparate;
inline auto& value_glStencilMask = glStencilMask;
inline auto& value_glStencilMaskSeparate = glStencilMaskSeparate;
inline auto& value_glStencilOp = glStencilOp;
inline auto& value_glStencilOpSeparate = glStencilOpSeparate;
inline auto& value_glTexBuffer = glTexBuffer;
inline auto& value_glTexCoordP1ui = glTexCoordP1ui;
inline auto& value_glTexCoordP1uiv = glTexCoordP1uiv;
inline auto& value_glTexCoordP2ui = glTexCoordP2ui;
inline auto& value_glTexCoordP2uiv = glTexCoordP2uiv;
inline auto& value_glTexCoordP3ui = glTexCoordP3ui;
inline auto& value_glTexCoordP3uiv = glTexCoordP3uiv;
inline auto& value_glTexCoordP4ui = glTexCoordP4ui;
inline auto& value_glTexCoordP4uiv = glTexCoordP4uiv;
inline auto& value_glTexImage1D = glTexImage1D;
inline auto& value_glTexImage2D = glTexImage2D;
inline auto& value_glTexImage2DMultisample = glTexImage2DMultisample;
inline auto& value_glTexImage3D = glTexImage3D;
inline auto& value_glTexImage3DMultisample = glTexImage3DMultisample;
inline auto& value_glTexParameterIiv = glTexParameterIiv;
inline auto& value_glTexParameterIuiv = glTexParameterIuiv;
inline auto& value_glTexParameterf = glTexParameterf;
inline auto& value_glTexParameterfv = glTexParameterfv;
inline auto& value_glTexParameteri = glTexParameteri;
inline auto& value_glTexParameteriv = glTexParameteriv;
inline auto& value_glTexSubImage1D = glTexSubImage1D;
inline auto& value_glTexSubImage2D = glTexSubImage2D;
inline auto& value_glTexSubImage3D = glTexSubImage3D;
inline auto& value_glTransformFeedbackVaryings = glTransformFeedbackVaryings;
inline auto& value_glUniform1d = glUniform1d;
inline auto& value_glUniform1dv = glUniform1dv;
inline auto& value_glUniform1f = glUniform1f;
inline auto& value_glUniform1fv = glUniform1fv;
inline auto& value_glUniform1i = glUniform1i;
inline auto& value_glUniform1iv = glUniform1iv;
inline auto& value_glUniform1ui = glUniform1ui;
inline auto& value_glUniform1uiv = glUniform1uiv;
inline auto& value_glUniform2d = glUniform2d;
inline auto& value_glUniform2dv = glUniform2dv;
inline auto& value_glUniform2f = glUniform2f;
inline auto& value_glUniform2fv = glUniform2fv;
inline auto& value_glUniform2i = glUniform2i;
inline auto& value_glUniform2iv = glUniform2iv;
inline auto& value_glUniform2ui = glUniform2ui;
inline auto& value_glUniform2uiv = glUniform2uiv;
inline auto& value_glUniform3d = glUniform3d;
inline auto& value_glUniform3dv = glUniform3dv;
inline auto& value_glUniform3f = glUniform3f;
inline auto& value_glUniform3fv = glUniform3fv;
inline auto& value_glUniform3i = glUniform3i;
inline auto& value_glUniform3iv = glUniform3iv;
inline auto& value_glUniform3ui = glUniform3ui;
inline auto& value_glUniform3uiv = glUniform3uiv;
inline auto& value_glUniform4d = glUniform4d;
inline auto& value_glUniform4dv = glUniform4dv;
inline auto& value_glUniform4f = glUniform4f;
inline auto& value_glUniform4fv = glUniform4fv;
inline auto& value_glUniform4i = glUniform4i;
inline auto& value_glUniform4iv = glUniform4iv;
inline auto& value_glUniform4ui = glUniform4ui;
inline auto& value_glUniform4uiv = glUniform4uiv;
inline auto& value_glUniformBlockBinding = glUniformBlockBinding;
inline auto& value_glUniformMatrix2dv = glUniformMatrix2dv;
inline auto& value_glUniformMatrix2fv = glUniformMatrix2fv;
inline auto& value_glUniformMatrix2x3dv = glUniformMatrix2x3dv;
inline auto& value_glUniformMatrix2x3fv = glUniformMatrix2x3fv;
inline auto& value_glUniformMatrix2x4dv = glUniformMatrix2x4dv;
inline auto& value_glUniformMatrix2x4fv = glUniformMatrix2x4fv;
inline auto& value_glUniformMatrix3dv = glUniformMatrix3dv;
inline auto& value_glUniformMatrix3fv = glUniformMatrix3fv;
inline auto& value_glUniformMatrix3x2dv = glUniformMatrix3x2dv;
inline auto& value_glUniformMatrix3x2fv = glUniformMatrix3x2fv;
inline auto& value_glUniformMatrix3x4dv = glUniformMatrix3x4dv;
inline auto& value_glUniformMatrix3x4fv = glUniformMatrix3x4fv;
inline auto& value_glUniformMatrix4dv = glUniformMatrix4dv;
inline auto& value_glUniformMatrix4fv = glUniformMatrix4fv;
inline auto& value_glUniformMatrix4x2dv = glUniformMatrix4x2dv;
inline auto& value_glUniformMatrix4x2fv = glUniformMatrix4x2fv;
inline auto& value_glUniformMatrix4x3dv = glUniformMatrix4x3dv;
inline auto& value_glUniformMatrix4x3fv = glUniformMatrix4x3fv;
inline auto& value_glUniformSubroutinesuiv = glUniformSubroutinesuiv;
inline auto& value_glUnmapBuffer = glUnmapBuffer;
inline auto& value_glUseProgram = glUseProgram;
inline auto& value_glUseProgramStages = glUseProgramStages;
inline auto& value_glValidateProgram = glValidateProgram;
inline auto& value_glValidateProgramPipeline = glValidateProgramPipeline;
inline auto& value_glVertexAttrib1d = glVertexAttrib1d;
inline auto& value_glVertexAttrib1dv = glVertexAttrib1dv;
inline auto& value_glVertexAttrib1f = glVertexAttrib1f;
inline auto& value_glVertexAttrib1fv = glVertexAttrib1fv;
inline auto& value_glVertexAttrib1s = glVertexAttrib1s;
inline auto& value_glVertexAttrib1sv = glVertexAttrib1sv;
inline auto& value_glVertexAttrib2d = glVertexAttrib2d;
inline auto& value_glVertexAttrib2dv = glVertexAttrib2dv;
inline auto& value_glVertexAttrib2f = glVertexAttrib2f;
inline auto& value_glVertexAttrib2fv = glVertexAttrib2fv;
inline auto& value_glVertexAttrib2s = glVertexAttrib2s;
inline auto& value_glVertexAttrib2sv = glVertexAttrib2sv;
inline auto& value_glVertexAttrib3d = glVertexAttrib3d;
inline auto& value_glVertexAttrib3dv = glVertexAttrib3dv;
inline auto& value_glVertexAttrib3f = glVertexAttrib3f;
inline auto& value_glVertexAttrib3fv = glVertexAttrib3fv;
inline auto& value_glVertexAttrib3s = glVertexAttrib3s;
inline auto& value_glVertexAttrib3sv = glVertexAttrib3sv;
inline auto& value_glVertexAttrib4Nbv = glVertexAttrib4Nbv;
inline auto& value_glVertexAttrib4Niv = glVertexAttrib4Niv;
inline auto& value_glVertexAttrib4Nsv = glVertexAttrib4Nsv;
inline auto& value_glVertexAttrib4Nub = glVertexAttrib4Nub;
inline auto& value_glVertexAttrib4Nubv = glVertexAttrib4Nubv;
inline auto& value_glVertexAttrib4Nuiv = glVertexAttrib4Nuiv;
inline auto& value_glVertexAttrib4Nusv = glVertexAttrib4Nusv;
inline auto& value_glVertexAttrib4bv = glVertexAttrib4bv;
inline auto& value_glVertexAttrib4d = glVertexAttrib4d;
inline auto& value_glVertexAttrib4dv = glVertexAttrib4dv;
inline auto& value_glVertexAttrib4f = glVertexAttrib4f;
inline auto& value_glVertexAttrib4fv = glVertexAttrib4fv;
inline auto& value_glVertexAttrib4iv = glVertexAttrib4iv;
inline auto& value_glVertexAttrib4s = glVertexAttrib4s;
inline auto& value_glVertexAttrib4sv = glVertexAttrib4sv;
inline auto& value_glVertexAttrib4ubv = glVertexAttrib4ubv;
inline auto& value_glVertexAttrib4uiv = glVertexAttrib4uiv;
inline auto& value_glVertexAttrib4usv = glVertexAttrib4usv;
inline auto& value_glVertexAttribDivisor = glVertexAttribDivisor;
inline auto& value_glVertexAttribI1i = glVertexAttribI1i;
inline auto& value_glVertexAttribI1iv = glVertexAttribI1iv;
inline auto& value_glVertexAttribI1ui = glVertexAttribI1ui;
inline auto& value_glVertexAttribI1uiv = glVertexAttribI1uiv;
inline auto& value_glVertexAttribI2i = glVertexAttribI2i;
inline auto& value_glVertexAttribI2iv = glVertexAttribI2iv;
inline auto& value_glVertexAttribI2ui = glVertexAttribI2ui;
inline auto& value_glVertexAttribI2uiv = glVertexAttribI2uiv;
inline auto& value_glVertexAttribI3i = glVertexAttribI3i;
inline auto& value_glVertexAttribI3iv = glVertexAttribI3iv;
inline auto& value_glVertexAttribI3ui = glVertexAttribI3ui;
inline auto& value_glVertexAttribI3uiv = glVertexAttribI3uiv;
inline auto& value_glVertexAttribI4bv = glVertexAttribI4bv;
inline auto& value_glVertexAttribI4i = glVertexAttribI4i;
inline auto& value_glVertexAttribI4iv = glVertexAttribI4iv;
inline auto& value_glVertexAttribI4sv = glVertexAttribI4sv;
inline auto& value_glVertexAttribI4ubv = glVertexAttribI4ubv;
inline auto& value_glVertexAttribI4ui = glVertexAttribI4ui;
inline auto& value_glVertexAttribI4uiv = glVertexAttribI4uiv;
inline auto& value_glVertexAttribI4usv = glVertexAttribI4usv;
inline auto& value_glVertexAttribIPointer = glVertexAttribIPointer;
inline auto& value_glVertexAttribL1d = glVertexAttribL1d;
inline auto& value_glVertexAttribL1dv = glVertexAttribL1dv;
inline auto& value_glVertexAttribL2d = glVertexAttribL2d;
inline auto& value_glVertexAttribL2dv = glVertexAttribL2dv;
inline auto& value_glVertexAttribL3d = glVertexAttribL3d;
inline auto& value_glVertexAttribL3dv = glVertexAttribL3dv;
inline auto& value_glVertexAttribL4d = glVertexAttribL4d;
inline auto& value_glVertexAttribL4dv = glVertexAttribL4dv;
inline auto& value_glVertexAttribLPointer = glVertexAttribLPointer;
inline auto& value_glVertexAttribP1ui = glVertexAttribP1ui;
inline auto& value_glVertexAttribP1uiv = glVertexAttribP1uiv;
inline auto& value_glVertexAttribP2ui = glVertexAttribP2ui;
inline auto& value_glVertexAttribP2uiv = glVertexAttribP2uiv;
inline auto& value_glVertexAttribP3ui = glVertexAttribP3ui;
inline auto& value_glVertexAttribP3uiv = glVertexAttribP3uiv;
inline auto& value_glVertexAttribP4ui = glVertexAttribP4ui;
inline auto& value_glVertexAttribP4uiv = glVertexAttribP4uiv;
inline auto& value_glVertexAttribPointer = glVertexAttribPointer;
inline auto& value_glVertexP2ui = glVertexP2ui;
inline auto& value_glVertexP2uiv = glVertexP2uiv;
inline auto& value_glVertexP3ui = glVertexP3ui;
inline auto& value_glVertexP3uiv = glVertexP3uiv;
inline auto& value_glVertexP4ui = glVertexP4ui;
inline auto& value_glVertexP4uiv = glVertexP4uiv;
inline auto& value_glViewport = glViewport;
inline auto& value_glViewportArrayv = glViewportArrayv;
inline auto& value_glViewportIndexedf = glViewportIndexedf;
inline auto& value_glViewportIndexedfv = glViewportIndexedfv;
inline auto& value_glWaitSync = glWaitSync;
}  // namespace mwrap_glad_capture

#undef GL_ACTIVE_ATTRIBUTES
#undef GL_ACTIVE_ATTRIBUTE_MAX_LENGTH
#undef GL_ACTIVE_PROGRAM
#undef GL_ACTIVE_SUBROUTINES
#undef GL_ACTIVE_SUBROUTINE_MAX_LENGTH
#undef GL_ACTIVE_SUBROUTINE_UNIFORMS
#undef GL_ACTIVE_SUBROUTINE_UNIFORM_LOCATIONS
#undef GL_ACTIVE_SUBROUTINE_UNIFORM_MAX_LENGTH
#undef GL_ACTIVE_TEXTURE
#undef GL_ACTIVE_UNIFORMS
#undef GL_ACTIVE_UNIFORM_BLOCKS
#undef GL_ACTIVE_UNIFORM_BLOCK_MAX_NAME_LENGTH
#undef GL_ACTIVE_UNIFORM_MAX_LENGTH
#undef GL_ALIASED_LINE_WIDTH_RANGE
#undef GL_ALL_SHADER_BITS
#undef GL_ALPHA
#undef GL_ALREADY_SIGNALED
#undef GL_ALWAYS
#undef GL_AND
#undef GL_AND_INVERTED
#undef GL_AND_REVERSE
#undef GL_ANY_SAMPLES_PASSED
#undef GL_ARRAY_BUFFER
#undef GL_ARRAY_BUFFER_BINDING
#undef GL_ATTACHED_SHADERS
#undef GL_BACK
#undef GL_BACK_LEFT
#undef GL_BACK_RIGHT
#undef GL_BGR
#undef GL_BGRA
#undef GL_BGRA_INTEGER
#undef GL_BGR_INTEGER
#undef GL_BLEND
#undef GL_BLEND_COLOR
#undef GL_BLEND_DST
#undef GL_BLEND_DST_ALPHA
#undef GL_BLEND_DST_RGB
#undef GL_BLEND_EQUATION
#undef GL_BLEND_EQUATION_ALPHA
#undef GL_BLEND_EQUATION_RGB
#undef GL_BLEND_SRC
#undef GL_BLEND_SRC_ALPHA
#undef GL_BLEND_SRC_RGB
#undef GL_BLUE
#undef GL_BLUE_INTEGER
#undef GL_BOOL
#undef GL_BOOL_VEC2
#undef GL_BOOL_VEC3
#undef GL_BOOL_VEC4
#undef GL_BUFFER_ACCESS
#undef GL_BUFFER_ACCESS_FLAGS
#undef GL_BUFFER_MAPPED
#undef GL_BUFFER_MAP_LENGTH
#undef GL_BUFFER_MAP_OFFSET
#undef GL_BUFFER_MAP_POINTER
#undef GL_BUFFER_SIZE
#undef GL_BUFFER_USAGE
#undef GL_BYTE
#undef GL_CCW
#undef GL_CLAMP_READ_COLOR
#undef GL_CLAMP_TO_BORDER
#undef GL_CLAMP_TO_EDGE
#undef GL_CLEAR
#undef GL_CLIP_DISTANCE0
#undef GL_CLIP_DISTANCE1
#undef GL_CLIP_DISTANCE2
#undef GL_CLIP_DISTANCE3
#undef GL_CLIP_DISTANCE4
#undef GL_CLIP_DISTANCE5
#undef GL_CLIP_DISTANCE6
#undef GL_CLIP_DISTANCE7
#undef GL_COLOR
#undef GL_COLOR_ATTACHMENT0
#undef GL_COLOR_ATTACHMENT1
#undef GL_COLOR_ATTACHMENT10
#undef GL_COLOR_ATTACHMENT11
#undef GL_COLOR_ATTACHMENT12
#undef GL_COLOR_ATTACHMENT13
#undef GL_COLOR_ATTACHMENT14
#undef GL_COLOR_ATTACHMENT15
#undef GL_COLOR_ATTACHMENT16
#undef GL_COLOR_ATTACHMENT17
#undef GL_COLOR_ATTACHMENT18
#undef GL_COLOR_ATTACHMENT19
#undef GL_COLOR_ATTACHMENT2
#undef GL_COLOR_ATTACHMENT20
#undef GL_COLOR_ATTACHMENT21
#undef GL_COLOR_ATTACHMENT22
#undef GL_COLOR_ATTACHMENT23
#undef GL_COLOR_ATTACHMENT24
#undef GL_COLOR_ATTACHMENT25
#undef GL_COLOR_ATTACHMENT26
#undef GL_COLOR_ATTACHMENT27
#undef GL_COLOR_ATTACHMENT28
#undef GL_COLOR_ATTACHMENT29
#undef GL_COLOR_ATTACHMENT3
#undef GL_COLOR_ATTACHMENT30
#undef GL_COLOR_ATTACHMENT31
#undef GL_COLOR_ATTACHMENT4
#undef GL_COLOR_ATTACHMENT5
#undef GL_COLOR_ATTACHMENT6
#undef GL_COLOR_ATTACHMENT7
#undef GL_COLOR_ATTACHMENT8
#undef GL_COLOR_ATTACHMENT9
#undef GL_COLOR_BUFFER_BIT
#undef GL_COLOR_CLEAR_VALUE
#undef GL_COLOR_LOGIC_OP
#undef GL_COLOR_WRITEMASK
#undef GL_COMPARE_REF_TO_TEXTURE
#undef GL_COMPATIBLE_SUBROUTINES
#undef GL_COMPILE_STATUS
#undef GL_COMPRESSED_RED
#undef GL_COMPRESSED_RED_RGTC1
#undef GL_COMPRESSED_RG
#undef GL_COMPRESSED_RGB
#undef GL_COMPRESSED_RGBA
#undef GL_COMPRESSED_RG_RGTC2
#undef GL_COMPRESSED_SIGNED_RED_RGTC1
#undef GL_COMPRESSED_SIGNED_RG_RGTC2
#undef GL_COMPRESSED_SRGB
#undef GL_COMPRESSED_SRGB_ALPHA
#undef GL_COMPRESSED_TEXTURE_FORMATS
#undef GL_CONDITION_SATISFIED
#undef GL_CONSTANT_ALPHA
#undef GL_CONSTANT_COLOR
#undef GL_CONTEXT_COMPATIBILITY_PROFILE_BIT
#undef GL_CONTEXT_CORE_PROFILE_BIT
#undef GL_CONTEXT_FLAGS
#undef GL_CONTEXT_FLAG_FORWARD_COMPATIBLE_BIT
#undef GL_CONTEXT_PROFILE_MASK
#undef GL_COPY
#undef GL_COPY_INVERTED
#undef GL_COPY_READ_BUFFER
#undef GL_COPY_WRITE_BUFFER
#undef GL_CULL_FACE
#undef GL_CULL_FACE_MODE
#undef GL_CURRENT_PROGRAM
#undef GL_CURRENT_QUERY
#undef GL_CURRENT_VERTEX_ATTRIB
#undef GL_CW
#undef GL_DECR
#undef GL_DECR_WRAP
#undef GL_DELETE_STATUS
#undef GL_DEPTH
#undef GL_DEPTH24_STENCIL8
#undef GL_DEPTH32F_STENCIL8
#undef GL_DEPTH_ATTACHMENT
#undef GL_DEPTH_BUFFER_BIT
#undef GL_DEPTH_CLAMP
#undef GL_DEPTH_CLEAR_VALUE
#undef GL_DEPTH_COMPONENT
#undef GL_DEPTH_COMPONENT16
#undef GL_DEPTH_COMPONENT24
#undef GL_DEPTH_COMPONENT32
#undef GL_DEPTH_COMPONENT32F
#undef GL_DEPTH_FUNC
#undef GL_DEPTH_RANGE
#undef GL_DEPTH_STENCIL
#undef GL_DEPTH_STENCIL_ATTACHMENT
#undef GL_DEPTH_TEST
#undef GL_DEPTH_WRITEMASK
#undef GL_DITHER
#undef GL_DONT_CARE
#undef GL_DOUBLE
#undef GL_DOUBLEBUFFER
#undef GL_DOUBLE_MAT2
#undef GL_DOUBLE_MAT2x3
#undef GL_DOUBLE_MAT2x4
#undef GL_DOUBLE_MAT3
#undef GL_DOUBLE_MAT3x2
#undef GL_DOUBLE_MAT3x4
#undef GL_DOUBLE_MAT4
#undef GL_DOUBLE_MAT4x2
#undef GL_DOUBLE_MAT4x3
#undef GL_DOUBLE_VEC2
#undef GL_DOUBLE_VEC3
#undef GL_DOUBLE_VEC4
#undef GL_DRAW_BUFFER
#undef GL_DRAW_BUFFER0
#undef GL_DRAW_BUFFER1
#undef GL_DRAW_BUFFER10
#undef GL_DRAW_BUFFER11
#undef GL_DRAW_BUFFER12
#undef GL_DRAW_BUFFER13
#undef GL_DRAW_BUFFER14
#undef GL_DRAW_BUFFER15
#undef GL_DRAW_BUFFER2
#undef GL_DRAW_BUFFER3
#undef GL_DRAW_BUFFER4
#undef GL_DRAW_BUFFER5
#undef GL_DRAW_BUFFER6
#undef GL_DRAW_BUFFER7
#undef GL_DRAW_BUFFER8
#undef GL_DRAW_BUFFER9
#undef GL_DRAW_FRAMEBUFFER
#undef GL_DRAW_FRAMEBUFFER_BINDING
#undef GL_DRAW_INDIRECT_BUFFER
#undef GL_DRAW_INDIRECT_BUFFER_BINDING
#undef GL_DST_ALPHA
#undef GL_DST_COLOR
#undef GL_DYNAMIC_COPY
#undef GL_DYNAMIC_DRAW
#undef GL_DYNAMIC_READ
#undef GL_ELEMENT_ARRAY_BUFFER
#undef GL_ELEMENT_ARRAY_BUFFER_BINDING
#undef GL_EQUAL
#undef GL_EQUIV
#undef GL_EXTENSIONS
#undef GL_FALSE
#undef GL_FASTEST
#undef GL_FILL
#undef GL_FIRST_VERTEX_CONVENTION
#undef GL_FIXED
#undef GL_FIXED_ONLY
#undef GL_FLOAT
#undef GL_FLOAT_32_UNSIGNED_INT_24_8_REV
#undef GL_FLOAT_MAT2
#undef GL_FLOAT_MAT2x3
#undef GL_FLOAT_MAT2x4
#undef GL_FLOAT_MAT3
#undef GL_FLOAT_MAT3x2
#undef GL_FLOAT_MAT3x4
#undef GL_FLOAT_MAT4
#undef GL_FLOAT_MAT4x2
#undef GL_FLOAT_MAT4x3
#undef GL_FLOAT_VEC2
#undef GL_FLOAT_VEC3
#undef GL_FLOAT_VEC4
#undef GL_FRACTIONAL_EVEN
#undef GL_FRACTIONAL_ODD
#undef GL_FRAGMENT_INTERPOLATION_OFFSET_BITS
#undef GL_FRAGMENT_SHADER
#undef GL_FRAGMENT_SHADER_BIT
#undef GL_FRAGMENT_SHADER_DERIVATIVE_HINT
#undef GL_FRAMEBUFFER
#undef GL_FRAMEBUFFER_ATTACHMENT_ALPHA_SIZE
#undef GL_FRAMEBUFFER_ATTACHMENT_BLUE_SIZE
#undef GL_FRAMEBUFFER_ATTACHMENT_COLOR_ENCODING
#undef GL_FRAMEBUFFER_ATTACHMENT_COMPONENT_TYPE
#undef GL_FRAMEBUFFER_ATTACHMENT_DEPTH_SIZE
#undef GL_FRAMEBUFFER_ATTACHMENT_GREEN_SIZE
#undef GL_FRAMEBUFFER_ATTACHMENT_LAYERED
#undef GL_FRAMEBUFFER_ATTACHMENT_OBJECT_NAME
#undef GL_FRAMEBUFFER_ATTACHMENT_OBJECT_TYPE
#undef GL_FRAMEBUFFER_ATTACHMENT_RED_SIZE
#undef GL_FRAMEBUFFER_ATTACHMENT_STENCIL_SIZE
#undef GL_FRAMEBUFFER_ATTACHMENT_TEXTURE_CUBE_MAP_FACE
#undef GL_FRAMEBUFFER_ATTACHMENT_TEXTURE_LAYER
#undef GL_FRAMEBUFFER_ATTACHMENT_TEXTURE_LEVEL
#undef GL_FRAMEBUFFER_BINDING
#undef GL_FRAMEBUFFER_COMPLETE
#undef GL_FRAMEBUFFER_DEFAULT
#undef GL_FRAMEBUFFER_INCOMPLETE_ATTACHMENT
#undef GL_FRAMEBUFFER_INCOMPLETE_DRAW_BUFFER
#undef GL_FRAMEBUFFER_INCOMPLETE_LAYER_TARGETS
#undef GL_FRAMEBUFFER_INCOMPLETE_MISSING_ATTACHMENT
#undef GL_FRAMEBUFFER_INCOMPLETE_MULTISAMPLE
#undef GL_FRAMEBUFFER_INCOMPLETE_READ_BUFFER
#undef GL_FRAMEBUFFER_SRGB
#undef GL_FRAMEBUFFER_UNDEFINED
#undef GL_FRAMEBUFFER_UNSUPPORTED
#undef GL_FRONT
#undef GL_FRONT_AND_BACK
#undef GL_FRONT_FACE
#undef GL_FRONT_LEFT
#undef GL_FRONT_RIGHT
#undef GL_FUNC_ADD
#undef GL_FUNC_REVERSE_SUBTRACT
#undef GL_FUNC_SUBTRACT
#undef GL_GEOMETRY_INPUT_TYPE
#undef GL_GEOMETRY_OUTPUT_TYPE
#undef GL_GEOMETRY_SHADER
#undef GL_GEOMETRY_SHADER_BIT
#undef GL_GEOMETRY_SHADER_INVOCATIONS
#undef GL_GEOMETRY_VERTICES_OUT
#undef GL_GEQUAL
#undef GL_GREATER
#undef GL_GREEN
#undef GL_GREEN_INTEGER
#undef GL_HALF_FLOAT
#undef GL_HIGH_FLOAT
#undef GL_HIGH_INT
#undef GL_IMPLEMENTATION_COLOR_READ_FORMAT
#undef GL_IMPLEMENTATION_COLOR_READ_TYPE
#undef GL_INCR
#undef GL_INCR_WRAP
#undef GL_INFO_LOG_LENGTH
#undef GL_INT
#undef GL_INTERLEAVED_ATTRIBS
#undef GL_INT_2_10_10_10_REV
#undef GL_INT_SAMPLER_1D
#undef GL_INT_SAMPLER_1D_ARRAY
#undef GL_INT_SAMPLER_2D
#undef GL_INT_SAMPLER_2D_ARRAY
#undef GL_INT_SAMPLER_2D_MULTISAMPLE
#undef GL_INT_SAMPLER_2D_MULTISAMPLE_ARRAY
#undef GL_INT_SAMPLER_2D_RECT
#undef GL_INT_SAMPLER_3D
#undef GL_INT_SAMPLER_BUFFER
#undef GL_INT_SAMPLER_CUBE
#undef GL_INT_SAMPLER_CUBE_MAP_ARRAY
#undef GL_INT_VEC2
#undef GL_INT_VEC3
#undef GL_INT_VEC4
#undef GL_INVALID_ENUM
#undef GL_INVALID_FRAMEBUFFER_OPERATION
#undef GL_INVALID_INDEX
#undef GL_INVALID_OPERATION
#undef GL_INVALID_VALUE
#undef GL_INVERT
#undef GL_ISOLINES
#undef GL_KEEP
#undef GL_LAST_VERTEX_CONVENTION
#undef GL_LAYER_PROVOKING_VERTEX
#undef GL_LEFT
#undef GL_LEQUAL
#undef GL_LESS
#undef GL_LINE
#undef GL_LINEAR
#undef GL_LINEAR_MIPMAP_LINEAR
#undef GL_LINEAR_MIPMAP_NEAREST
#undef GL_LINES
#undef GL_LINES_ADJACENCY
#undef GL_LINE_LOOP
#undef GL_LINE_SMOOTH
#undef GL_LINE_SMOOTH_HINT
#undef GL_LINE_STRIP
#undef GL_LINE_STRIP_ADJACENCY
#undef GL_LINE_WIDTH
#undef GL_LINE_WIDTH_GRANULARITY
#undef GL_LINE_WIDTH_RANGE
#undef GL_LINK_STATUS
#undef GL_LOGIC_OP_MODE
#undef GL_LOWER_LEFT
#undef GL_LOW_FLOAT
#undef GL_LOW_INT
#undef GL_MAJOR_VERSION
#undef GL_MAP_FLUSH_EXPLICIT_BIT
#undef GL_MAP_INVALIDATE_BUFFER_BIT
#undef GL_MAP_INVALIDATE_RANGE_BIT
#undef GL_MAP_READ_BIT
#undef GL_MAP_UNSYNCHRONIZED_BIT
#undef GL_MAP_WRITE_BIT
#undef GL_MAX
#undef GL_MAX_3D_TEXTURE_SIZE
#undef GL_MAX_ARRAY_TEXTURE_LAYERS
#undef GL_MAX_CLIP_DISTANCES
#undef GL_MAX_COLOR_ATTACHMENTS
#undef GL_MAX_COLOR_TEXTURE_SAMPLES
#undef GL_MAX_COMBINED_FRAGMENT_UNIFORM_COMPONENTS
#undef GL_MAX_COMBINED_GEOMETRY_UNIFORM_COMPONENTS
#undef GL_MAX_COMBINED_TESS_CONTROL_UNIFORM_COMPONENTS
#undef GL_MAX_COMBINED_TESS_EVALUATION_UNIFORM_COMPONENTS
#undef GL_MAX_COMBINED_TEXTURE_IMAGE_UNITS
#undef GL_MAX_COMBINED_UNIFORM_BLOCKS
#undef GL_MAX_COMBINED_VERTEX_UNIFORM_COMPONENTS
#undef GL_MAX_CUBE_MAP_TEXTURE_SIZE
#undef GL_MAX_DEPTH_TEXTURE_SAMPLES
#undef GL_MAX_DRAW_BUFFERS
#undef GL_MAX_DUAL_SOURCE_DRAW_BUFFERS
#undef GL_MAX_ELEMENTS_INDICES
#undef GL_MAX_ELEMENTS_VERTICES
#undef GL_MAX_FRAGMENT_INPUT_COMPONENTS
#undef GL_MAX_FRAGMENT_INTERPOLATION_OFFSET
#undef GL_MAX_FRAGMENT_UNIFORM_BLOCKS
#undef GL_MAX_FRAGMENT_UNIFORM_COMPONENTS
#undef GL_MAX_FRAGMENT_UNIFORM_VECTORS
#undef GL_MAX_GEOMETRY_INPUT_COMPONENTS
#undef GL_MAX_GEOMETRY_OUTPUT_COMPONENTS
#undef GL_MAX_GEOMETRY_OUTPUT_VERTICES
#undef GL_MAX_GEOMETRY_SHADER_INVOCATIONS
#undef GL_MAX_GEOMETRY_TEXTURE_IMAGE_UNITS
#undef GL_MAX_GEOMETRY_TOTAL_OUTPUT_COMPONENTS
#undef GL_MAX_GEOMETRY_UNIFORM_BLOCKS
#undef GL_MAX_GEOMETRY_UNIFORM_COMPONENTS
#undef GL_MAX_INTEGER_SAMPLES
#undef GL_MAX_PATCH_VERTICES
#undef GL_MAX_PROGRAM_TEXEL_OFFSET
#undef GL_MAX_PROGRAM_TEXTURE_GATHER_OFFSET
#undef GL_MAX_RECTANGLE_TEXTURE_SIZE
#undef GL_MAX_RENDERBUFFER_SIZE
#undef GL_MAX_SAMPLES
#undef GL_MAX_SAMPLE_MASK_WORDS
#undef GL_MAX_SERVER_WAIT_TIMEOUT
#undef GL_MAX_SUBROUTINES
#undef GL_MAX_SUBROUTINE_UNIFORM_LOCATIONS
#undef GL_MAX_TESS_CONTROL_INPUT_COMPONENTS
#undef GL_MAX_TESS_CONTROL_OUTPUT_COMPONENTS
#undef GL_MAX_TESS_CONTROL_TEXTURE_IMAGE_UNITS
#undef GL_MAX_TESS_CONTROL_TOTAL_OUTPUT_COMPONENTS
#undef GL_MAX_TESS_CONTROL_UNIFORM_BLOCKS
#undef GL_MAX_TESS_CONTROL_UNIFORM_COMPONENTS
#undef GL_MAX_TESS_EVALUATION_INPUT_COMPONENTS
#undef GL_MAX_TESS_EVALUATION_OUTPUT_COMPONENTS
#undef GL_MAX_TESS_EVALUATION_TEXTURE_IMAGE_UNITS
#undef GL_MAX_TESS_EVALUATION_UNIFORM_BLOCKS
#undef GL_MAX_TESS_EVALUATION_UNIFORM_COMPONENTS
#undef GL_MAX_TESS_GEN_LEVEL
#undef GL_MAX_TESS_PATCH_COMPONENTS
#undef GL_MAX_TEXTURE_BUFFER_SIZE
#undef GL_MAX_TEXTURE_IMAGE_UNITS
#undef GL_MAX_TEXTURE_LOD_BIAS
#undef GL_MAX_TEXTURE_SIZE
#undef GL_MAX_TRANSFORM_FEEDBACK_BUFFERS
#undef GL_MAX_TRANSFORM_FEEDBACK_INTERLEAVED_COMPONENTS
#undef GL_MAX_TRANSFORM_FEEDBACK_SEPARATE_ATTRIBS
#undef GL_MAX_TRANSFORM_FEEDBACK_SEPARATE_COMPONENTS
#undef GL_MAX_UNIFORM_BLOCK_SIZE
#undef GL_MAX_UNIFORM_BUFFER_BINDINGS
#undef GL_MAX_VARYING_COMPONENTS
#undef GL_MAX_VARYING_FLOATS
#undef GL_MAX_VARYING_VECTORS
#undef GL_MAX_VERTEX_ATTRIBS
#undef GL_MAX_VERTEX_OUTPUT_COMPONENTS
#undef GL_MAX_VERTEX_STREAMS
#undef GL_MAX_VERTEX_TEXTURE_IMAGE_UNITS
#undef GL_MAX_VERTEX_UNIFORM_BLOCKS
#undef GL_MAX_VERTEX_UNIFORM_COMPONENTS
#undef GL_MAX_VERTEX_UNIFORM_VECTORS
#undef GL_MAX_VIEWPORTS
#undef GL_MAX_VIEWPORT_DIMS
#undef GL_MEDIUM_FLOAT
#undef GL_MEDIUM_INT
#undef GL_MIN
#undef GL_MINOR_VERSION
#undef GL_MIN_FRAGMENT_INTERPOLATION_OFFSET
#undef GL_MIN_PROGRAM_TEXEL_OFFSET
#undef GL_MIN_PROGRAM_TEXTURE_GATHER_OFFSET
#undef GL_MIN_SAMPLE_SHADING_VALUE
#undef GL_MIRRORED_REPEAT
#undef GL_MULTISAMPLE
#undef GL_NAND
#undef GL_NEAREST
#undef GL_NEAREST_MIPMAP_LINEAR
#undef GL_NEAREST_MIPMAP_NEAREST
#undef GL_NEVER
#undef GL_NICEST
#undef GL_NONE
#undef GL_NOOP
#undef GL_NOR
#undef GL_NOTEQUAL
#undef GL_NO_ERROR
#undef GL_NUM_COMPATIBLE_SUBROUTINES
#undef GL_NUM_COMPRESSED_TEXTURE_FORMATS
#undef GL_NUM_EXTENSIONS
#undef GL_NUM_PROGRAM_BINARY_FORMATS
#undef GL_NUM_SHADER_BINARY_FORMATS
#undef GL_OBJECT_TYPE
#undef GL_ONE
#undef GL_ONE_MINUS_CONSTANT_ALPHA
#undef GL_ONE_MINUS_CONSTANT_COLOR
#undef GL_ONE_MINUS_DST_ALPHA
#undef GL_ONE_MINUS_DST_COLOR
#undef GL_ONE_MINUS_SRC1_ALPHA
#undef GL_ONE_MINUS_SRC1_COLOR
#undef GL_ONE_MINUS_SRC_ALPHA
#undef GL_ONE_MINUS_SRC_COLOR
#undef GL_OR
#undef GL_OR_INVERTED
#undef GL_OR_REVERSE
#undef GL_OUT_OF_MEMORY
#undef GL_PACK_ALIGNMENT
#undef GL_PACK_IMAGE_HEIGHT
#undef GL_PACK_LSB_FIRST
#undef GL_PACK_ROW_LENGTH
#undef GL_PACK_SKIP_IMAGES
#undef GL_PACK_SKIP_PIXELS
#undef GL_PACK_SKIP_ROWS
#undef GL_PACK_SWAP_BYTES
#undef GL_PATCHES
#undef GL_PATCH_DEFAULT_INNER_LEVEL
#undef GL_PATCH_DEFAULT_OUTER_LEVEL
#undef GL_PATCH_VERTICES
#undef GL_PIXEL_PACK_BUFFER
#undef GL_PIXEL_PACK_BUFFER_BINDING
#undef GL_PIXEL_UNPACK_BUFFER
#undef GL_PIXEL_UNPACK_BUFFER_BINDING
#undef GL_POINT
#undef GL_POINTS
#undef GL_POINT_FADE_THRESHOLD_SIZE
#undef GL_POINT_SIZE
#undef GL_POINT_SIZE_GRANULARITY
#undef GL_POINT_SIZE_RANGE
#undef GL_POINT_SPRITE_COORD_ORIGIN
#undef GL_POLYGON_MODE
#undef GL_POLYGON_OFFSET_FACTOR
#undef GL_POLYGON_OFFSET_FILL
#undef GL_POLYGON_OFFSET_LINE
#undef GL_POLYGON_OFFSET_POINT
#undef GL_POLYGON_OFFSET_UNITS
#undef GL_POLYGON_SMOOTH
#undef GL_POLYGON_SMOOTH_HINT
#undef GL_PRIMITIVES_GENERATED
#undef GL_PRIMITIVE_RESTART
#undef GL_PRIMITIVE_RESTART_INDEX
#undef GL_PROGRAM_BINARY_FORMATS
#undef GL_PROGRAM_BINARY_LENGTH
#undef GL_PROGRAM_BINARY_RETRIEVABLE_HINT
#undef GL_PROGRAM_PIPELINE_BINDING
#undef GL_PROGRAM_POINT_SIZE
#undef GL_PROGRAM_SEPARABLE
#undef GL_PROVOKING_VERTEX
#undef GL_PROXY_TEXTURE_1D
#undef GL_PROXY_TEXTURE_1D_ARRAY
#undef GL_PROXY_TEXTURE_2D
#undef GL_PROXY_TEXTURE_2D_ARRAY
#undef GL_PROXY_TEXTURE_2D_MULTISAMPLE
#undef GL_PROXY_TEXTURE_2D_MULTISAMPLE_ARRAY
#undef GL_PROXY_TEXTURE_3D
#undef GL_PROXY_TEXTURE_CUBE_MAP
#undef GL_PROXY_TEXTURE_CUBE_MAP_ARRAY
#undef GL_PROXY_TEXTURE_RECTANGLE
#undef GL_QUADS
#undef GL_QUADS_FOLLOW_PROVOKING_VERTEX_CONVENTION
#undef GL_QUERY_BY_REGION_NO_WAIT
#undef GL_QUERY_BY_REGION_WAIT
#undef GL_QUERY_COUNTER_BITS
#undef GL_QUERY_NO_WAIT
#undef GL_QUERY_RESULT
#undef GL_QUERY_RESULT_AVAILABLE
#undef GL_QUERY_WAIT
#undef GL_R11F_G11F_B10F
#undef GL_R16
#undef GL_R16F
#undef GL_R16I
#undef GL_R16UI
#undef GL_R16_SNORM
#undef GL_R32F
#undef GL_R32I
#undef GL_R32UI
#undef GL_R3_G3_B2
#undef GL_R8
#undef GL_R8I
#undef GL_R8UI
#undef GL_R8_SNORM
#undef GL_RASTERIZER_DISCARD
#undef GL_READ_BUFFER
#undef GL_READ_FRAMEBUFFER
#undef GL_READ_FRAMEBUFFER_BINDING
#undef GL_READ_ONLY
#undef GL_READ_WRITE
#undef GL_RED
#undef GL_RED_INTEGER
#undef GL_RENDERBUFFER
#undef GL_RENDERBUFFER_ALPHA_SIZE
#undef GL_RENDERBUFFER_BINDING
#undef GL_RENDERBUFFER_BLUE_SIZE
#undef GL_RENDERBUFFER_DEPTH_SIZE
#undef GL_RENDERBUFFER_GREEN_SIZE
#undef GL_RENDERBUFFER_HEIGHT
#undef GL_RENDERBUFFER_INTERNAL_FORMAT
#undef GL_RENDERBUFFER_RED_SIZE
#undef GL_RENDERBUFFER_SAMPLES
#undef GL_RENDERBUFFER_STENCIL_SIZE
#undef GL_RENDERBUFFER_WIDTH
#undef GL_RENDERER
#undef GL_REPEAT
#undef GL_REPLACE
#undef GL_RG
#undef GL_RG16
#undef GL_RG16F
#undef GL_RG16I
#undef GL_RG16UI
#undef GL_RG16_SNORM
#undef GL_RG32F
#undef GL_RG32I
#undef GL_RG32UI
#undef GL_RG8
#undef GL_RG8I
#undef GL_RG8UI
#undef GL_RG8_SNORM
#undef GL_RGB
#undef GL_RGB10
#undef GL_RGB10_A2
#undef GL_RGB10_A2UI
#undef GL_RGB12
#undef GL_RGB16
#undef GL_RGB16F
#undef GL_RGB16I
#undef GL_RGB16UI
#undef GL_RGB16_SNORM
#undef GL_RGB32F
#undef GL_RGB32I
#undef GL_RGB32UI
#undef GL_RGB4
#undef GL_RGB5
#undef GL_RGB565
#undef GL_RGB5_A1
#undef GL_RGB8
#undef GL_RGB8I
#undef GL_RGB8UI
#undef GL_RGB8_SNORM
#undef GL_RGB9_E5
#undef GL_RGBA
#undef GL_RGBA12
#undef GL_RGBA16
#undef GL_RGBA16F
#undef GL_RGBA16I
#undef GL_RGBA16UI
#undef GL_RGBA16_SNORM
#undef GL_RGBA2
#undef GL_RGBA32F
#undef GL_RGBA32I
#undef GL_RGBA32UI
#undef GL_RGBA4
#undef GL_RGBA8
#undef GL_RGBA8I
#undef GL_RGBA8UI
#undef GL_RGBA8_SNORM
#undef GL_RGBA_INTEGER
#undef GL_RGB_INTEGER
#undef GL_RG_INTEGER
#undef GL_RIGHT
#undef GL_SAMPLER_1D
#undef GL_SAMPLER_1D_ARRAY
#undef GL_SAMPLER_1D_ARRAY_SHADOW
#undef GL_SAMPLER_1D_SHADOW
#undef GL_SAMPLER_2D
#undef GL_SAMPLER_2D_ARRAY
#undef GL_SAMPLER_2D_ARRAY_SHADOW
#undef GL_SAMPLER_2D_MULTISAMPLE
#undef GL_SAMPLER_2D_MULTISAMPLE_ARRAY
#undef GL_SAMPLER_2D_RECT
#undef GL_SAMPLER_2D_RECT_SHADOW
#undef GL_SAMPLER_2D_SHADOW
#undef GL_SAMPLER_3D
#undef GL_SAMPLER_BINDING
#undef GL_SAMPLER_BUFFER
#undef GL_SAMPLER_CUBE
#undef GL_SAMPLER_CUBE_MAP_ARRAY
#undef GL_SAMPLER_CUBE_MAP_ARRAY_SHADOW
#undef GL_SAMPLER_CUBE_SHADOW
#undef GL_SAMPLES
#undef GL_SAMPLES_PASSED
#undef GL_SAMPLE_ALPHA_TO_COVERAGE
#undef GL_SAMPLE_ALPHA_TO_ONE
#undef GL_SAMPLE_BUFFERS
#undef GL_SAMPLE_COVERAGE
#undef GL_SAMPLE_COVERAGE_INVERT
#undef GL_SAMPLE_COVERAGE_VALUE
#undef GL_SAMPLE_MASK
#undef GL_SAMPLE_MASK_VALUE
#undef GL_SAMPLE_POSITION
#undef GL_SAMPLE_SHADING
#undef GL_SCISSOR_BOX
#undef GL_SCISSOR_TEST
#undef GL_SEPARATE_ATTRIBS
#undef GL_SET
#undef GL_SHADER_BINARY_FORMATS
#undef GL_SHADER_COMPILER
#undef GL_SHADER_SOURCE_LENGTH
#undef GL_SHADER_TYPE
#undef GL_SHADING_LANGUAGE_VERSION
#undef GL_SHORT
#undef GL_SIGNALED
#undef GL_SIGNED_NORMALIZED
#undef GL_SMOOTH_LINE_WIDTH_GRANULARITY
#undef GL_SMOOTH_LINE_WIDTH_RANGE
#undef GL_SMOOTH_POINT_SIZE_GRANULARITY
#undef GL_SMOOTH_POINT_SIZE_RANGE
#undef GL_SRC1_ALPHA
#undef GL_SRC1_COLOR
#undef GL_SRC_ALPHA
#undef GL_SRC_ALPHA_SATURATE
#undef GL_SRC_COLOR
#undef GL_SRGB
#undef GL_SRGB8
#undef GL_SRGB8_ALPHA8
#undef GL_SRGB_ALPHA
#undef GL_STATIC_COPY
#undef GL_STATIC_DRAW
#undef GL_STATIC_READ
#undef GL_STENCIL
#undef GL_STENCIL_ATTACHMENT
#undef GL_STENCIL_BACK_FAIL
#undef GL_STENCIL_BACK_FUNC
#undef GL_STENCIL_BACK_PASS_DEPTH_FAIL
#undef GL_STENCIL_BACK_PASS_DEPTH_PASS
#undef GL_STENCIL_BACK_REF
#undef GL_STENCIL_BACK_VALUE_MASK
#undef GL_STENCIL_BACK_WRITEMASK
#undef GL_STENCIL_BUFFER_BIT
#undef GL_STENCIL_CLEAR_VALUE
#undef GL_STENCIL_FAIL
#undef GL_STENCIL_FUNC
#undef GL_STENCIL_INDEX
#undef GL_STENCIL_INDEX1
#undef GL_STENCIL_INDEX16
#undef GL_STENCIL_INDEX4
#undef GL_STENCIL_INDEX8
#undef GL_STENCIL_PASS_DEPTH_FAIL
#undef GL_STENCIL_PASS_DEPTH_PASS
#undef GL_STENCIL_REF
#undef GL_STENCIL_TEST
#undef GL_STENCIL_VALUE_MASK
#undef GL_STENCIL_WRITEMASK
#undef GL_STEREO
#undef GL_STREAM_COPY
#undef GL_STREAM_DRAW
#undef GL_STREAM_READ
#undef GL_SUBPIXEL_BITS
#undef GL_SYNC_CONDITION
#undef GL_SYNC_FENCE
#undef GL_SYNC_FLAGS
#undef GL_SYNC_FLUSH_COMMANDS_BIT
#undef GL_SYNC_GPU_COMMANDS_COMPLETE
#undef GL_SYNC_STATUS
#undef GL_TESS_CONTROL_OUTPUT_VERTICES
#undef GL_TESS_CONTROL_SHADER
#undef GL_TESS_CONTROL_SHADER_BIT
#undef GL_TESS_EVALUATION_SHADER
#undef GL_TESS_EVALUATION_SHADER_BIT
#undef GL_TESS_GEN_MODE
#undef GL_TESS_GEN_POINT_MODE
#undef GL_TESS_GEN_SPACING
#undef GL_TESS_GEN_VERTEX_ORDER
#undef GL_TEXTURE
#undef GL_TEXTURE0
#undef GL_TEXTURE1
#undef GL_TEXTURE10
#undef GL_TEXTURE11
#undef GL_TEXTURE12
#undef GL_TEXTURE13
#undef GL_TEXTURE14
#undef GL_TEXTURE15
#undef GL_TEXTURE16
#undef GL_TEXTURE17
#undef GL_TEXTURE18
#undef GL_TEXTURE19
#undef GL_TEXTURE2
#undef GL_TEXTURE20
#undef GL_TEXTURE21
#undef GL_TEXTURE22
#undef GL_TEXTURE23
#undef GL_TEXTURE24
#undef GL_TEXTURE25
#undef GL_TEXTURE26
#undef GL_TEXTURE27
#undef GL_TEXTURE28
#undef GL_TEXTURE29
#undef GL_TEXTURE3
#undef GL_TEXTURE30
#undef GL_TEXTURE31
#undef GL_TEXTURE4
#undef GL_TEXTURE5
#undef GL_TEXTURE6
#undef GL_TEXTURE7
#undef GL_TEXTURE8
#undef GL_TEXTURE9
#undef GL_TEXTURE_1D
#undef GL_TEXTURE_1D_ARRAY
#undef GL_TEXTURE_2D
#undef GL_TEXTURE_2D_ARRAY
#undef GL_TEXTURE_2D_MULTISAMPLE
#undef GL_TEXTURE_2D_MULTISAMPLE_ARRAY
#undef GL_TEXTURE_3D
#undef GL_TEXTURE_ALPHA_SIZE
#undef GL_TEXTURE_ALPHA_TYPE
#undef GL_TEXTURE_BASE_LEVEL
#undef GL_TEXTURE_BINDING_1D
#undef GL_TEXTURE_BINDING_1D_ARRAY
#undef GL_TEXTURE_BINDING_2D
#undef GL_TEXTURE_BINDING_2D_ARRAY
#undef GL_TEXTURE_BINDING_2D_MULTISAMPLE
#undef GL_TEXTURE_BINDING_2D_MULTISAMPLE_ARRAY
#undef GL_TEXTURE_BINDING_3D
#undef GL_TEXTURE_BINDING_BUFFER
#undef GL_TEXTURE_BINDING_CUBE_MAP
#undef GL_TEXTURE_BINDING_CUBE_MAP_ARRAY
#undef GL_TEXTURE_BINDING_RECTANGLE
#undef GL_TEXTURE_BLUE_SIZE
#undef GL_TEXTURE_BLUE_TYPE
#undef GL_TEXTURE_BORDER_COLOR
#undef GL_TEXTURE_BUFFER
#undef GL_TEXTURE_BUFFER_DATA_STORE_BINDING
#undef GL_TEXTURE_COMPARE_FUNC
#undef GL_TEXTURE_COMPARE_MODE
#undef GL_TEXTURE_COMPRESSED
#undef GL_TEXTURE_COMPRESSED_IMAGE_SIZE
#undef GL_TEXTURE_COMPRESSION_HINT
#undef GL_TEXTURE_CUBE_MAP
#undef GL_TEXTURE_CUBE_MAP_ARRAY
#undef GL_TEXTURE_CUBE_MAP_NEGATIVE_X
#undef GL_TEXTURE_CUBE_MAP_NEGATIVE_Y
#undef GL_TEXTURE_CUBE_MAP_NEGATIVE_Z
#undef GL_TEXTURE_CUBE_MAP_POSITIVE_X
#undef GL_TEXTURE_CUBE_MAP_POSITIVE_Y
#undef GL_TEXTURE_CUBE_MAP_POSITIVE_Z
#undef GL_TEXTURE_CUBE_MAP_SEAMLESS
#undef GL_TEXTURE_DEPTH
#undef GL_TEXTURE_DEPTH_SIZE
#undef GL_TEXTURE_DEPTH_TYPE
#undef GL_TEXTURE_FIXED_SAMPLE_LOCATIONS
#undef GL_TEXTURE_GREEN_SIZE
#undef GL_TEXTURE_GREEN_TYPE
#undef GL_TEXTURE_HEIGHT
#undef GL_TEXTURE_INTERNAL_FORMAT
#undef GL_TEXTURE_LOD_BIAS
#undef GL_TEXTURE_MAG_FILTER
#undef GL_TEXTURE_MAX_LEVEL
#undef GL_TEXTURE_MAX_LOD
#undef GL_TEXTURE_MIN_FILTER
#undef GL_TEXTURE_MIN_LOD
#undef GL_TEXTURE_RECTANGLE
#undef GL_TEXTURE_RED_SIZE
#undef GL_TEXTURE_RED_TYPE
#undef GL_TEXTURE_SAMPLES
#undef GL_TEXTURE_SHARED_SIZE
#undef GL_TEXTURE_STENCIL_SIZE
#undef GL_TEXTURE_SWIZZLE_A
#undef GL_TEXTURE_SWIZZLE_B
#undef GL_TEXTURE_SWIZZLE_G
#undef GL_TEXTURE_SWIZZLE_R
#undef GL_TEXTURE_SWIZZLE_RGBA
#undef GL_TEXTURE_WIDTH
#undef GL_TEXTURE_WRAP_R
#undef GL_TEXTURE_WRAP_S
#undef GL_TEXTURE_WRAP_T
#undef GL_TIMEOUT_EXPIRED
#undef GL_TIMEOUT_IGNORED
#undef GL_TIMESTAMP
#undef GL_TIME_ELAPSED
#undef GL_TRANSFORM_FEEDBACK
#undef GL_TRANSFORM_FEEDBACK_BINDING
#undef GL_TRANSFORM_FEEDBACK_BUFFER
#undef GL_TRANSFORM_FEEDBACK_BUFFER_ACTIVE
#undef GL_TRANSFORM_FEEDBACK_BUFFER_BINDING
#undef GL_TRANSFORM_FEEDBACK_BUFFER_MODE
#undef GL_TRANSFORM_FEEDBACK_BUFFER_PAUSED
#undef GL_TRANSFORM_FEEDBACK_BUFFER_SIZE
#undef GL_TRANSFORM_FEEDBACK_BUFFER_START
#undef GL_TRANSFORM_FEEDBACK_PRIMITIVES_WRITTEN
#undef GL_TRANSFORM_FEEDBACK_VARYINGS
#undef GL_TRANSFORM_FEEDBACK_VARYING_MAX_LENGTH
#undef GL_TRIANGLES
#undef GL_TRIANGLES_ADJACENCY
#undef GL_TRIANGLE_FAN
#undef GL_TRIANGLE_STRIP
#undef GL_TRIANGLE_STRIP_ADJACENCY
#undef GL_TRUE
#undef GL_UNDEFINED_VERTEX
#undef GL_UNIFORM_ARRAY_STRIDE
#undef GL_UNIFORM_BLOCK_ACTIVE_UNIFORMS
#undef GL_UNIFORM_BLOCK_ACTIVE_UNIFORM_INDICES
#undef GL_UNIFORM_BLOCK_BINDING
#undef GL_UNIFORM_BLOCK_DATA_SIZE
#undef GL_UNIFORM_BLOCK_INDEX
#undef GL_UNIFORM_BLOCK_NAME_LENGTH
#undef GL_UNIFORM_BLOCK_REFERENCED_BY_FRAGMENT_SHADER
#undef GL_UNIFORM_BLOCK_REFERENCED_BY_GEOMETRY_SHADER
#undef GL_UNIFORM_BLOCK_REFERENCED_BY_TESS_CONTROL_SHADER
#undef GL_UNIFORM_BLOCK_REFERENCED_BY_TESS_EVALUATION_SHADER
#undef GL_UNIFORM_BLOCK_REFERENCED_BY_VERTEX_SHADER
#undef GL_UNIFORM_BUFFER
#undef GL_UNIFORM_BUFFER_BINDING
#undef GL_UNIFORM_BUFFER_OFFSET_ALIGNMENT
#undef GL_UNIFORM_BUFFER_SIZE
#undef GL_UNIFORM_BUFFER_START
#undef GL_UNIFORM_IS_ROW_MAJOR
#undef GL_UNIFORM_MATRIX_STRIDE
#undef GL_UNIFORM_NAME_LENGTH
#undef GL_UNIFORM_OFFSET
#undef GL_UNIFORM_SIZE
#undef GL_UNIFORM_TYPE
#undef GL_UNPACK_ALIGNMENT
#undef GL_UNPACK_IMAGE_HEIGHT
#undef GL_UNPACK_LSB_FIRST
#undef GL_UNPACK_ROW_LENGTH
#undef GL_UNPACK_SKIP_IMAGES
#undef GL_UNPACK_SKIP_PIXELS
#undef GL_UNPACK_SKIP_ROWS
#undef GL_UNPACK_SWAP_BYTES
#undef GL_UNSIGNALED
#undef GL_UNSIGNED_BYTE
#undef GL_UNSIGNED_BYTE_2_3_3_REV
#undef GL_UNSIGNED_BYTE_3_3_2
#undef GL_UNSIGNED_INT
#undef GL_UNSIGNED_INT_10F_11F_11F_REV
#undef GL_UNSIGNED_INT_10_10_10_2
#undef GL_UNSIGNED_INT_24_8
#undef GL_UNSIGNED_INT_2_10_10_10_REV
#undef GL_UNSIGNED_INT_5_9_9_9_REV
#undef GL_UNSIGNED_INT_8_8_8_8
#undef GL_UNSIGNED_INT_8_8_8_8_REV
#undef GL_UNSIGNED_INT_SAMPLER_1D
#undef GL_UNSIGNED_INT_SAMPLER_1D_ARRAY
#undef GL_UNSIGNED_INT_SAMPLER_2D
#undef GL_UNSIGNED_INT_SAMPLER_2D_ARRAY
#undef GL_UNSIGNED_INT_SAMPLER_2D_MULTISAMPLE
#undef GL_UNSIGNED_INT_SAMPLER_2D_MULTISAMPLE_ARRAY
#undef GL_UNSIGNED_INT_SAMPLER_2D_RECT
#undef GL_UNSIGNED_INT_SAMPLER_3D
#undef GL_UNSIGNED_INT_SAMPLER_BUFFER
#undef GL_UNSIGNED_INT_SAMPLER_CUBE
#undef GL_UNSIGNED_INT_SAMPLER_CUBE_MAP_ARRAY
#undef GL_UNSIGNED_INT_VEC2
#undef GL_UNSIGNED_INT_VEC3
#undef GL_UNSIGNED_INT_VEC4
#undef GL_UNSIGNED_NORMALIZED
#undef GL_UNSIGNED_SHORT
#undef GL_UNSIGNED_SHORT_1_5_5_5_REV
#undef GL_UNSIGNED_SHORT_4_4_4_4
#undef GL_UNSIGNED_SHORT_4_4_4_4_REV
#undef GL_UNSIGNED_SHORT_5_5_5_1
#undef GL_UNSIGNED_SHORT_5_6_5
#undef GL_UNSIGNED_SHORT_5_6_5_REV
#undef GL_UPPER_LEFT
#undef GL_VALIDATE_STATUS
#undef GL_VENDOR
#undef GL_VERSION
#undef GL_VERSION_1_0
#undef GL_VERSION_1_1
#undef GL_VERSION_1_2
#undef GL_VERSION_1_3
#undef GL_VERSION_1_4
#undef GL_VERSION_1_5
#undef GL_VERSION_2_0
#undef GL_VERSION_2_1
#undef GL_VERSION_3_0
#undef GL_VERSION_3_1
#undef GL_VERSION_3_2
#undef GL_VERSION_3_3
#undef GL_VERSION_4_0
#undef GL_VERSION_4_1
#undef GL_VERTEX_ARRAY_BINDING
#undef GL_VERTEX_ATTRIB_ARRAY_BUFFER_BINDING
#undef GL_VERTEX_ATTRIB_ARRAY_DIVISOR
#undef GL_VERTEX_ATTRIB_ARRAY_ENABLED
#undef GL_VERTEX_ATTRIB_ARRAY_INTEGER
#undef GL_VERTEX_ATTRIB_ARRAY_NORMALIZED
#undef GL_VERTEX_ATTRIB_ARRAY_POINTER
#undef GL_VERTEX_ATTRIB_ARRAY_SIZE
#undef GL_VERTEX_ATTRIB_ARRAY_STRIDE
#undef GL_VERTEX_ATTRIB_ARRAY_TYPE
#undef GL_VERTEX_PROGRAM_POINT_SIZE
#undef GL_VERTEX_SHADER
#undef GL_VERTEX_SHADER_BIT
#undef GL_VIEWPORT
#undef GL_VIEWPORT_BOUNDS_RANGE
#undef GL_VIEWPORT_INDEX_PROVOKING_VERTEX
#undef GL_VIEWPORT_SUBPIXEL_BITS
#undef GL_WAIT_FAILED
#undef GL_WRITE_ONLY
#undef GL_XOR
#undef GL_ZERO
#undef glActiveShaderProgram
#undef glActiveTexture
#undef glAttachShader
#undef glBeginConditionalRender
#undef glBeginQuery
#undef glBeginQueryIndexed
#undef glBeginTransformFeedback
#undef glBindAttribLocation
#undef glBindBuffer
#undef glBindBufferBase
#undef glBindBufferRange
#undef glBindFragDataLocation
#undef glBindFragDataLocationIndexed
#undef glBindFramebuffer
#undef glBindProgramPipeline
#undef glBindRenderbuffer
#undef glBindSampler
#undef glBindTexture
#undef glBindTransformFeedback
#undef glBindVertexArray
#undef glBlendColor
#undef glBlendEquation
#undef glBlendEquationSeparate
#undef glBlendEquationSeparatei
#undef glBlendEquationi
#undef glBlendFunc
#undef glBlendFuncSeparate
#undef glBlendFuncSeparatei
#undef glBlendFunci
#undef glBlitFramebuffer
#undef glBufferData
#undef glBufferSubData
#undef glCheckFramebufferStatus
#undef glClampColor
#undef glClear
#undef glClearBufferfi
#undef glClearBufferfv
#undef glClearBufferiv
#undef glClearBufferuiv
#undef glClearColor
#undef glClearDepth
#undef glClearDepthf
#undef glClearStencil
#undef glClientWaitSync
#undef glColorMask
#undef glColorMaski
#undef glColorP3ui
#undef glColorP3uiv
#undef glColorP4ui
#undef glColorP4uiv
#undef glCompileShader
#undef glCompressedTexImage1D
#undef glCompressedTexImage2D
#undef glCompressedTexImage3D
#undef glCompressedTexSubImage1D
#undef glCompressedTexSubImage2D
#undef glCompressedTexSubImage3D
#undef glCopyBufferSubData
#undef glCopyTexImage1D
#undef glCopyTexImage2D
#undef glCopyTexSubImage1D
#undef glCopyTexSubImage2D
#undef glCopyTexSubImage3D
#undef glCreateProgram
#undef glCreateShader
#undef glCreateShaderProgramv
#undef glCullFace
#undef glDeleteBuffers
#undef glDeleteFramebuffers
#undef glDeleteProgram
#undef glDeleteProgramPipelines
#undef glDeleteQueries
#undef glDeleteRenderbuffers
#undef glDeleteSamplers
#undef glDeleteShader
#undef glDeleteSync
#undef glDeleteTextures
#undef glDeleteTransformFeedbacks
#undef glDeleteVertexArrays
#undef glDepthFunc
#undef glDepthMask
#undef glDepthRange
#undef glDepthRangeArrayv
#undef glDepthRangeIndexed
#undef glDepthRangef
#undef glDetachShader
#undef glDisable
#undef glDisableVertexAttribArray
#undef glDisablei
#undef glDrawArrays
#undef glDrawArraysIndirect
#undef glDrawArraysInstanced
#undef glDrawBuffer
#undef glDrawBuffers
#undef glDrawElements
#undef glDrawElementsBaseVertex
#undef glDrawElementsIndirect
#undef glDrawElementsInstanced
#undef glDrawElementsInstancedBaseVertex
#undef glDrawRangeElements
#undef glDrawRangeElementsBaseVertex
#undef glDrawTransformFeedback
#undef glDrawTransformFeedbackStream
#undef glEnable
#undef glEnableVertexAttribArray
#undef glEnablei
#undef glEndConditionalRender
#undef glEndQuery
#undef glEndQueryIndexed
#undef glEndTransformFeedback
#undef glFenceSync
#undef glFinish
#undef glFlush
#undef glFlushMappedBufferRange
#undef glFramebufferRenderbuffer
#undef glFramebufferTexture
#undef glFramebufferTexture1D
#undef glFramebufferTexture2D
#undef glFramebufferTexture3D
#undef glFramebufferTextureLayer
#undef glFrontFace
#undef glGenBuffers
#undef glGenFramebuffers
#undef glGenProgramPipelines
#undef glGenQueries
#undef glGenRenderbuffers
#undef glGenSamplers
#undef glGenTextures
#undef glGenTransformFeedbacks
#undef glGenVertexArrays
#undef glGenerateMipmap
#undef glGetActiveAttrib
#undef glGetActiveSubroutineName
#undef glGetActiveSubroutineUniformName
#undef glGetActiveSubroutineUniformiv
#undef glGetActiveUniform
#undef glGetActiveUniformBlockName
#undef glGetActiveUniformBlockiv
#undef glGetActiveUniformName
#undef glGetActiveUniformsiv
#undef glGetAttachedShaders
#undef glGetAttribLocation
#undef glGetBooleani_v
#undef glGetBooleanv
#undef glGetBufferParameteri64v
#undef glGetBufferParameteriv
#undef glGetBufferPointerv
#undef glGetBufferSubData
#undef glGetCompressedTexImage
#undef glGetDoublei_v
#undef glGetDoublev
#undef glGetError
#undef glGetFloati_v
#undef glGetFloatv
#undef glGetFragDataIndex
#undef glGetFragDataLocation
#undef glGetFramebufferAttachmentParameteriv
#undef glGetInteger64i_v
#undef glGetInteger64v
#undef glGetIntegeri_v
#undef glGetIntegerv
#undef glGetMultisamplefv
#undef glGetProgramBinary
#undef glGetProgramInfoLog
#undef glGetProgramPipelineInfoLog
#undef glGetProgramPipelineiv
#undef glGetProgramStageiv
#undef glGetProgramiv
#undef glGetQueryIndexediv
#undef glGetQueryObjecti64v
#undef glGetQueryObjectiv
#undef glGetQueryObjectui64v
#undef glGetQueryObjectuiv
#undef glGetQueryiv
#undef glGetRenderbufferParameteriv
#undef glGetSamplerParameterIiv
#undef glGetSamplerParameterIuiv
#undef glGetSamplerParameterfv
#undef glGetSamplerParameteriv
#undef glGetShaderInfoLog
#undef glGetShaderPrecisionFormat
#undef glGetShaderSource
#undef glGetShaderiv
#undef glGetString
#undef glGetStringi
#undef glGetSubroutineIndex
#undef glGetSubroutineUniformLocation
#undef glGetSynciv
#undef glGetTexImage
#undef glGetTexLevelParameterfv
#undef glGetTexLevelParameteriv
#undef glGetTexParameterIiv
#undef glGetTexParameterIuiv
#undef glGetTexParameterfv
#undef glGetTexParameteriv
#undef glGetTransformFeedbackVarying
#undef glGetUniformBlockIndex
#undef glGetUniformIndices
#undef glGetUniformLocation
#undef glGetUniformSubroutineuiv
#undef glGetUniformdv
#undef glGetUniformfv
#undef glGetUniformiv
#undef glGetUniformuiv
#undef glGetVertexAttribIiv
#undef glGetVertexAttribIuiv
#undef glGetVertexAttribLdv
#undef glGetVertexAttribPointerv
#undef glGetVertexAttribdv
#undef glGetVertexAttribfv
#undef glGetVertexAttribiv
#undef glHint
#undef glIsBuffer
#undef glIsEnabled
#undef glIsEnabledi
#undef glIsFramebuffer
#undef glIsProgram
#undef glIsProgramPipeline
#undef glIsQuery
#undef glIsRenderbuffer
#undef glIsSampler
#undef glIsShader
#undef glIsSync
#undef glIsTexture
#undef glIsTransformFeedback
#undef glIsVertexArray
#undef glLineWidth
#undef glLinkProgram
#undef glLogicOp
#undef glMapBuffer
#undef glMapBufferRange
#undef glMinSampleShading
#undef glMultiDrawArrays
#undef glMultiDrawElements
#undef glMultiDrawElementsBaseVertex
#undef glMultiTexCoordP1ui
#undef glMultiTexCoordP1uiv
#undef glMultiTexCoordP2ui
#undef glMultiTexCoordP2uiv
#undef glMultiTexCoordP3ui
#undef glMultiTexCoordP3uiv
#undef glMultiTexCoordP4ui
#undef glMultiTexCoordP4uiv
#undef glNormalP3ui
#undef glNormalP3uiv
#undef glPatchParameterfv
#undef glPatchParameteri
#undef glPauseTransformFeedback
#undef glPixelStoref
#undef glPixelStorei
#undef glPointParameterf
#undef glPointParameterfv
#undef glPointParameteri
#undef glPointParameteriv
#undef glPointSize
#undef glPolygonMode
#undef glPolygonOffset
#undef glPrimitiveRestartIndex
#undef glProgramBinary
#undef glProgramParameteri
#undef glProgramUniform1d
#undef glProgramUniform1dv
#undef glProgramUniform1f
#undef glProgramUniform1fv
#undef glProgramUniform1i
#undef glProgramUniform1iv
#undef glProgramUniform1ui
#undef glProgramUniform1uiv
#undef glProgramUniform2d
#undef glProgramUniform2dv
#undef glProgramUniform2f
#undef glProgramUniform2fv
#undef glProgramUniform2i
#undef glProgramUniform2iv
#undef glProgramUniform2ui
#undef glProgramUniform2uiv
#undef glProgramUniform3d
#undef glProgramUniform3dv
#undef glProgramUniform3f
#undef glProgramUniform3fv
#undef glProgramUniform3i
#undef glProgramUniform3iv
#undef glProgramUniform3ui
#undef glProgramUniform3uiv
#undef glProgramUniform4d
#undef glProgramUniform4dv
#undef glProgramUniform4f
#undef glProgramUniform4fv
#undef glProgramUniform4i
#undef glProgramUniform4iv
#undef glProgramUniform4ui
#undef glProgramUniform4uiv
#undef glProgramUniformMatrix2dv
#undef glProgramUniformMatrix2fv
#undef glProgramUniformMatrix2x3dv
#undef glProgramUniformMatrix2x3fv
#undef glProgramUniformMatrix2x4dv
#undef glProgramUniformMatrix2x4fv
#undef glProgramUniformMatrix3dv
#undef glProgramUniformMatrix3fv
#undef glProgramUniformMatrix3x2dv
#undef glProgramUniformMatrix3x2fv
#undef glProgramUniformMatrix3x4dv
#undef glProgramUniformMatrix3x4fv
#undef glProgramUniformMatrix4dv
#undef glProgramUniformMatrix4fv
#undef glProgramUniformMatrix4x2dv
#undef glProgramUniformMatrix4x2fv
#undef glProgramUniformMatrix4x3dv
#undef glProgramUniformMatrix4x3fv
#undef glProvokingVertex
#undef glQueryCounter
#undef glReadBuffer
#undef glReadPixels
#undef glReleaseShaderCompiler
#undef glRenderbufferStorage
#undef glRenderbufferStorageMultisample
#undef glResumeTransformFeedback
#undef glSampleCoverage
#undef glSampleMaski
#undef glSamplerParameterIiv
#undef glSamplerParameterIuiv
#undef glSamplerParameterf
#undef glSamplerParameterfv
#undef glSamplerParameteri
#undef glSamplerParameteriv
#undef glScissor
#undef glScissorArrayv
#undef glScissorIndexed
#undef glScissorIndexedv
#undef glSecondaryColorP3ui
#undef glSecondaryColorP3uiv
#undef glShaderBinary
#undef glShaderSource
#undef glStencilFunc
#undef glStencilFuncSeparate
#undef glStencilMask
#undef glStencilMaskSeparate
#undef glStencilOp
#undef glStencilOpSeparate
#undef glTexBuffer
#undef glTexCoordP1ui
#undef glTexCoordP1uiv
#undef glTexCoordP2ui
#undef glTexCoordP2uiv
#undef glTexCoordP3ui
#undef glTexCoordP3uiv
#undef glTexCoordP4ui
#undef glTexCoordP4uiv
#undef glTexImage1D
#undef glTexImage2D
#undef glTexImage2DMultisample
#undef glTexImage3D
#undef glTexImage3DMultisample
#undef glTexParameterIiv
#undef glTexParameterIuiv
#undef glTexParameterf
#undef glTexParameterfv
#undef glTexParameteri
#undef glTexParameteriv
#undef glTexSubImage1D
#undef glTexSubImage2D
#undef glTexSubImage3D
#undef glTransformFeedbackVaryings
#undef glUniform1d
#undef glUniform1dv
#undef glUniform1f
#undef glUniform1fv
#undef glUniform1i
#undef glUniform1iv
#undef glUniform1ui
#undef glUniform1uiv
#undef glUniform2d
#undef glUniform2dv
#undef glUniform2f
#undef glUniform2fv
#undef glUniform2i
#undef glUniform2iv
#undef glUniform2ui
#undef glUniform2uiv
#undef glUniform3d
#undef glUniform3dv
#undef glUniform3f
#undef glUniform3fv
#undef glUniform3i
#undef glUniform3iv
#undef glUniform3ui
#undef glUniform3uiv
#undef glUniform4d
#undef glUniform4dv
#undef glUniform4f
#undef glUniform4fv
#undef glUniform4i
#undef glUniform4iv
#undef glUniform4ui
#undef glUniform4uiv
#undef glUniformBlockBinding
#undef glUniformMatrix2dv
#undef glUniformMatrix2fv
#undef glUniformMatrix2x3dv
#undef glUniformMatrix2x3fv
#undef glUniformMatrix2x4dv
#undef glUniformMatrix2x4fv
#undef glUniformMatrix3dv
#undef glUniformMatrix3fv
#undef glUniformMatrix3x2dv
#undef glUniformMatrix3x2fv
#undef glUniformMatrix3x4dv
#undef glUniformMatrix3x4fv
#undef glUniformMatrix4dv
#undef glUniformMatrix4fv
#undef glUniformMatrix4x2dv
#undef glUniformMatrix4x2fv
#undef glUniformMatrix4x3dv
#undef glUniformMatrix4x3fv
#undef glUniformSubroutinesuiv
#undef glUnmapBuffer
#undef glUseProgram
#undef glUseProgramStages
#undef glValidateProgram
#undef glValidateProgramPipeline
#undef glVertexAttrib1d
#undef glVertexAttrib1dv
#undef glVertexAttrib1f
#undef glVertexAttrib1fv
#undef glVertexAttrib1s
#undef glVertexAttrib1sv
#undef glVertexAttrib2d
#undef glVertexAttrib2dv
#undef glVertexAttrib2f
#undef glVertexAttrib2fv
#undef glVertexAttrib2s
#undef glVertexAttrib2sv
#undef glVertexAttrib3d
#undef glVertexAttrib3dv
#undef glVertexAttrib3f
#undef glVertexAttrib3fv
#undef glVertexAttrib3s
#undef glVertexAttrib3sv
#undef glVertexAttrib4Nbv
#undef glVertexAttrib4Niv
#undef glVertexAttrib4Nsv
#undef glVertexAttrib4Nub
#undef glVertexAttrib4Nubv
#undef glVertexAttrib4Nuiv
#undef glVertexAttrib4Nusv
#undef glVertexAttrib4bv
#undef glVertexAttrib4d
#undef glVertexAttrib4dv
#undef glVertexAttrib4f
#undef glVertexAttrib4fv
#undef glVertexAttrib4iv
#undef glVertexAttrib4s
#undef glVertexAttrib4sv
#undef glVertexAttrib4ubv
#undef glVertexAttrib4uiv
#undef glVertexAttrib4usv
#undef glVertexAttribDivisor
#undef glVertexAttribI1i
#undef glVertexAttribI1iv
#undef glVertexAttribI1ui
#undef glVertexAttribI1uiv
#undef glVertexAttribI2i
#undef glVertexAttribI2iv
#undef glVertexAttribI2ui
#undef glVertexAttribI2uiv
#undef glVertexAttribI3i
#undef glVertexAttribI3iv
#undef glVertexAttribI3ui
#undef glVertexAttribI3uiv
#undef glVertexAttribI4bv
#undef glVertexAttribI4i
#undef glVertexAttribI4iv
#undef glVertexAttribI4sv
#undef glVertexAttribI4ubv
#undef glVertexAttribI4ui
#undef glVertexAttribI4uiv
#undef glVertexAttribI4usv
#undef glVertexAttribIPointer
#undef glVertexAttribL1d
#undef glVertexAttribL1dv
#undef glVertexAttribL2d
#undef glVertexAttribL2dv
#undef glVertexAttribL3d
#undef glVertexAttribL3dv
#undef glVertexAttribL4d
#undef glVertexAttribL4dv
#undef glVertexAttribLPointer
#undef glVertexAttribP1ui
#undef glVertexAttribP1uiv
#undef glVertexAttribP2ui
#undef glVertexAttribP2uiv
#undef glVertexAttribP3ui
#undef glVertexAttribP3uiv
#undef glVertexAttribP4ui
#undef glVertexAttribP4uiv
#undef glVertexAttribPointer
#undef glVertexP2ui
#undef glVertexP2uiv
#undef glVertexP3ui
#undef glVertexP3uiv
#undef glVertexP4ui
#undef glVertexP4uiv
#undef glViewport
#undef glViewportArrayv
#undef glViewportIndexedf
#undef glViewportIndexedfv
#undef glWaitSync

export module mcpplibs.mwrap.glad.macros;

export namespace mcpplibs::mwrap::glad::macros {
inline constexpr auto GL_ACTIVE_ATTRIBUTES = mwrap_glad_capture::value_GL_ACTIVE_ATTRIBUTES;
inline constexpr auto GL_ACTIVE_ATTRIBUTE_MAX_LENGTH = mwrap_glad_capture::value_GL_ACTIVE_ATTRIBUTE_MAX_LENGTH;
inline constexpr auto GL_ACTIVE_PROGRAM = mwrap_glad_capture::value_GL_ACTIVE_PROGRAM;
inline constexpr auto GL_ACTIVE_SUBROUTINES = mwrap_glad_capture::value_GL_ACTIVE_SUBROUTINES;
inline constexpr auto GL_ACTIVE_SUBROUTINE_MAX_LENGTH = mwrap_glad_capture::value_GL_ACTIVE_SUBROUTINE_MAX_LENGTH;
inline constexpr auto GL_ACTIVE_SUBROUTINE_UNIFORMS = mwrap_glad_capture::value_GL_ACTIVE_SUBROUTINE_UNIFORMS;
inline constexpr auto GL_ACTIVE_SUBROUTINE_UNIFORM_LOCATIONS = mwrap_glad_capture::value_GL_ACTIVE_SUBROUTINE_UNIFORM_LOCATIONS;
inline constexpr auto GL_ACTIVE_SUBROUTINE_UNIFORM_MAX_LENGTH = mwrap_glad_capture::value_GL_ACTIVE_SUBROUTINE_UNIFORM_MAX_LENGTH;
inline constexpr auto GL_ACTIVE_TEXTURE = mwrap_glad_capture::value_GL_ACTIVE_TEXTURE;
inline constexpr auto GL_ACTIVE_UNIFORMS = mwrap_glad_capture::value_GL_ACTIVE_UNIFORMS;
inline constexpr auto GL_ACTIVE_UNIFORM_BLOCKS = mwrap_glad_capture::value_GL_ACTIVE_UNIFORM_BLOCKS;
inline constexpr auto GL_ACTIVE_UNIFORM_BLOCK_MAX_NAME_LENGTH = mwrap_glad_capture::value_GL_ACTIVE_UNIFORM_BLOCK_MAX_NAME_LENGTH;
inline constexpr auto GL_ACTIVE_UNIFORM_MAX_LENGTH = mwrap_glad_capture::value_GL_ACTIVE_UNIFORM_MAX_LENGTH;
inline constexpr auto GL_ALIASED_LINE_WIDTH_RANGE = mwrap_glad_capture::value_GL_ALIASED_LINE_WIDTH_RANGE;
inline constexpr auto GL_ALL_SHADER_BITS = mwrap_glad_capture::value_GL_ALL_SHADER_BITS;
inline constexpr auto GL_ALPHA = mwrap_glad_capture::value_GL_ALPHA;
inline constexpr auto GL_ALREADY_SIGNALED = mwrap_glad_capture::value_GL_ALREADY_SIGNALED;
inline constexpr auto GL_ALWAYS = mwrap_glad_capture::value_GL_ALWAYS;
inline constexpr auto GL_AND = mwrap_glad_capture::value_GL_AND;
inline constexpr auto GL_AND_INVERTED = mwrap_glad_capture::value_GL_AND_INVERTED;
inline constexpr auto GL_AND_REVERSE = mwrap_glad_capture::value_GL_AND_REVERSE;
inline constexpr auto GL_ANY_SAMPLES_PASSED = mwrap_glad_capture::value_GL_ANY_SAMPLES_PASSED;
inline constexpr auto GL_ARRAY_BUFFER = mwrap_glad_capture::value_GL_ARRAY_BUFFER;
inline constexpr auto GL_ARRAY_BUFFER_BINDING = mwrap_glad_capture::value_GL_ARRAY_BUFFER_BINDING;
inline constexpr auto GL_ATTACHED_SHADERS = mwrap_glad_capture::value_GL_ATTACHED_SHADERS;
inline constexpr auto GL_BACK = mwrap_glad_capture::value_GL_BACK;
inline constexpr auto GL_BACK_LEFT = mwrap_glad_capture::value_GL_BACK_LEFT;
inline constexpr auto GL_BACK_RIGHT = mwrap_glad_capture::value_GL_BACK_RIGHT;
inline constexpr auto GL_BGR = mwrap_glad_capture::value_GL_BGR;
inline constexpr auto GL_BGRA = mwrap_glad_capture::value_GL_BGRA;
inline constexpr auto GL_BGRA_INTEGER = mwrap_glad_capture::value_GL_BGRA_INTEGER;
inline constexpr auto GL_BGR_INTEGER = mwrap_glad_capture::value_GL_BGR_INTEGER;
inline constexpr auto GL_BLEND = mwrap_glad_capture::value_GL_BLEND;
inline constexpr auto GL_BLEND_COLOR = mwrap_glad_capture::value_GL_BLEND_COLOR;
inline constexpr auto GL_BLEND_DST = mwrap_glad_capture::value_GL_BLEND_DST;
inline constexpr auto GL_BLEND_DST_ALPHA = mwrap_glad_capture::value_GL_BLEND_DST_ALPHA;
inline constexpr auto GL_BLEND_DST_RGB = mwrap_glad_capture::value_GL_BLEND_DST_RGB;
inline constexpr auto GL_BLEND_EQUATION = mwrap_glad_capture::value_GL_BLEND_EQUATION;
inline constexpr auto GL_BLEND_EQUATION_ALPHA = mwrap_glad_capture::value_GL_BLEND_EQUATION_ALPHA;
inline constexpr auto GL_BLEND_EQUATION_RGB = mwrap_glad_capture::value_GL_BLEND_EQUATION_RGB;
inline constexpr auto GL_BLEND_SRC = mwrap_glad_capture::value_GL_BLEND_SRC;
inline constexpr auto GL_BLEND_SRC_ALPHA = mwrap_glad_capture::value_GL_BLEND_SRC_ALPHA;
inline constexpr auto GL_BLEND_SRC_RGB = mwrap_glad_capture::value_GL_BLEND_SRC_RGB;
inline constexpr auto GL_BLUE = mwrap_glad_capture::value_GL_BLUE;
inline constexpr auto GL_BLUE_INTEGER = mwrap_glad_capture::value_GL_BLUE_INTEGER;
inline constexpr auto GL_BOOL = mwrap_glad_capture::value_GL_BOOL;
inline constexpr auto GL_BOOL_VEC2 = mwrap_glad_capture::value_GL_BOOL_VEC2;
inline constexpr auto GL_BOOL_VEC3 = mwrap_glad_capture::value_GL_BOOL_VEC3;
inline constexpr auto GL_BOOL_VEC4 = mwrap_glad_capture::value_GL_BOOL_VEC4;
inline constexpr auto GL_BUFFER_ACCESS = mwrap_glad_capture::value_GL_BUFFER_ACCESS;
inline constexpr auto GL_BUFFER_ACCESS_FLAGS = mwrap_glad_capture::value_GL_BUFFER_ACCESS_FLAGS;
inline constexpr auto GL_BUFFER_MAPPED = mwrap_glad_capture::value_GL_BUFFER_MAPPED;
inline constexpr auto GL_BUFFER_MAP_LENGTH = mwrap_glad_capture::value_GL_BUFFER_MAP_LENGTH;
inline constexpr auto GL_BUFFER_MAP_OFFSET = mwrap_glad_capture::value_GL_BUFFER_MAP_OFFSET;
inline constexpr auto GL_BUFFER_MAP_POINTER = mwrap_glad_capture::value_GL_BUFFER_MAP_POINTER;
inline constexpr auto GL_BUFFER_SIZE = mwrap_glad_capture::value_GL_BUFFER_SIZE;
inline constexpr auto GL_BUFFER_USAGE = mwrap_glad_capture::value_GL_BUFFER_USAGE;
inline constexpr auto GL_BYTE = mwrap_glad_capture::value_GL_BYTE;
inline constexpr auto GL_CCW = mwrap_glad_capture::value_GL_CCW;
inline constexpr auto GL_CLAMP_READ_COLOR = mwrap_glad_capture::value_GL_CLAMP_READ_COLOR;
inline constexpr auto GL_CLAMP_TO_BORDER = mwrap_glad_capture::value_GL_CLAMP_TO_BORDER;
inline constexpr auto GL_CLAMP_TO_EDGE = mwrap_glad_capture::value_GL_CLAMP_TO_EDGE;
inline constexpr auto GL_CLEAR = mwrap_glad_capture::value_GL_CLEAR;
inline constexpr auto GL_CLIP_DISTANCE0 = mwrap_glad_capture::value_GL_CLIP_DISTANCE0;
inline constexpr auto GL_CLIP_DISTANCE1 = mwrap_glad_capture::value_GL_CLIP_DISTANCE1;
inline constexpr auto GL_CLIP_DISTANCE2 = mwrap_glad_capture::value_GL_CLIP_DISTANCE2;
inline constexpr auto GL_CLIP_DISTANCE3 = mwrap_glad_capture::value_GL_CLIP_DISTANCE3;
inline constexpr auto GL_CLIP_DISTANCE4 = mwrap_glad_capture::value_GL_CLIP_DISTANCE4;
inline constexpr auto GL_CLIP_DISTANCE5 = mwrap_glad_capture::value_GL_CLIP_DISTANCE5;
inline constexpr auto GL_CLIP_DISTANCE6 = mwrap_glad_capture::value_GL_CLIP_DISTANCE6;
inline constexpr auto GL_CLIP_DISTANCE7 = mwrap_glad_capture::value_GL_CLIP_DISTANCE7;
inline constexpr auto GL_COLOR = mwrap_glad_capture::value_GL_COLOR;
inline constexpr auto GL_COLOR_ATTACHMENT0 = mwrap_glad_capture::value_GL_COLOR_ATTACHMENT0;
inline constexpr auto GL_COLOR_ATTACHMENT1 = mwrap_glad_capture::value_GL_COLOR_ATTACHMENT1;
inline constexpr auto GL_COLOR_ATTACHMENT10 = mwrap_glad_capture::value_GL_COLOR_ATTACHMENT10;
inline constexpr auto GL_COLOR_ATTACHMENT11 = mwrap_glad_capture::value_GL_COLOR_ATTACHMENT11;
inline constexpr auto GL_COLOR_ATTACHMENT12 = mwrap_glad_capture::value_GL_COLOR_ATTACHMENT12;
inline constexpr auto GL_COLOR_ATTACHMENT13 = mwrap_glad_capture::value_GL_COLOR_ATTACHMENT13;
inline constexpr auto GL_COLOR_ATTACHMENT14 = mwrap_glad_capture::value_GL_COLOR_ATTACHMENT14;
inline constexpr auto GL_COLOR_ATTACHMENT15 = mwrap_glad_capture::value_GL_COLOR_ATTACHMENT15;
inline constexpr auto GL_COLOR_ATTACHMENT16 = mwrap_glad_capture::value_GL_COLOR_ATTACHMENT16;
inline constexpr auto GL_COLOR_ATTACHMENT17 = mwrap_glad_capture::value_GL_COLOR_ATTACHMENT17;
inline constexpr auto GL_COLOR_ATTACHMENT18 = mwrap_glad_capture::value_GL_COLOR_ATTACHMENT18;
inline constexpr auto GL_COLOR_ATTACHMENT19 = mwrap_glad_capture::value_GL_COLOR_ATTACHMENT19;
inline constexpr auto GL_COLOR_ATTACHMENT2 = mwrap_glad_capture::value_GL_COLOR_ATTACHMENT2;
inline constexpr auto GL_COLOR_ATTACHMENT20 = mwrap_glad_capture::value_GL_COLOR_ATTACHMENT20;
inline constexpr auto GL_COLOR_ATTACHMENT21 = mwrap_glad_capture::value_GL_COLOR_ATTACHMENT21;
inline constexpr auto GL_COLOR_ATTACHMENT22 = mwrap_glad_capture::value_GL_COLOR_ATTACHMENT22;
inline constexpr auto GL_COLOR_ATTACHMENT23 = mwrap_glad_capture::value_GL_COLOR_ATTACHMENT23;
inline constexpr auto GL_COLOR_ATTACHMENT24 = mwrap_glad_capture::value_GL_COLOR_ATTACHMENT24;
inline constexpr auto GL_COLOR_ATTACHMENT25 = mwrap_glad_capture::value_GL_COLOR_ATTACHMENT25;
inline constexpr auto GL_COLOR_ATTACHMENT26 = mwrap_glad_capture::value_GL_COLOR_ATTACHMENT26;
inline constexpr auto GL_COLOR_ATTACHMENT27 = mwrap_glad_capture::value_GL_COLOR_ATTACHMENT27;
inline constexpr auto GL_COLOR_ATTACHMENT28 = mwrap_glad_capture::value_GL_COLOR_ATTACHMENT28;
inline constexpr auto GL_COLOR_ATTACHMENT29 = mwrap_glad_capture::value_GL_COLOR_ATTACHMENT29;
inline constexpr auto GL_COLOR_ATTACHMENT3 = mwrap_glad_capture::value_GL_COLOR_ATTACHMENT3;
inline constexpr auto GL_COLOR_ATTACHMENT30 = mwrap_glad_capture::value_GL_COLOR_ATTACHMENT30;
inline constexpr auto GL_COLOR_ATTACHMENT31 = mwrap_glad_capture::value_GL_COLOR_ATTACHMENT31;
inline constexpr auto GL_COLOR_ATTACHMENT4 = mwrap_glad_capture::value_GL_COLOR_ATTACHMENT4;
inline constexpr auto GL_COLOR_ATTACHMENT5 = mwrap_glad_capture::value_GL_COLOR_ATTACHMENT5;
inline constexpr auto GL_COLOR_ATTACHMENT6 = mwrap_glad_capture::value_GL_COLOR_ATTACHMENT6;
inline constexpr auto GL_COLOR_ATTACHMENT7 = mwrap_glad_capture::value_GL_COLOR_ATTACHMENT7;
inline constexpr auto GL_COLOR_ATTACHMENT8 = mwrap_glad_capture::value_GL_COLOR_ATTACHMENT8;
inline constexpr auto GL_COLOR_ATTACHMENT9 = mwrap_glad_capture::value_GL_COLOR_ATTACHMENT9;
inline constexpr auto GL_COLOR_BUFFER_BIT = mwrap_glad_capture::value_GL_COLOR_BUFFER_BIT;
inline constexpr auto GL_COLOR_CLEAR_VALUE = mwrap_glad_capture::value_GL_COLOR_CLEAR_VALUE;
inline constexpr auto GL_COLOR_LOGIC_OP = mwrap_glad_capture::value_GL_COLOR_LOGIC_OP;
inline constexpr auto GL_COLOR_WRITEMASK = mwrap_glad_capture::value_GL_COLOR_WRITEMASK;
inline constexpr auto GL_COMPARE_REF_TO_TEXTURE = mwrap_glad_capture::value_GL_COMPARE_REF_TO_TEXTURE;
inline constexpr auto GL_COMPATIBLE_SUBROUTINES = mwrap_glad_capture::value_GL_COMPATIBLE_SUBROUTINES;
inline constexpr auto GL_COMPILE_STATUS = mwrap_glad_capture::value_GL_COMPILE_STATUS;
inline constexpr auto GL_COMPRESSED_RED = mwrap_glad_capture::value_GL_COMPRESSED_RED;
inline constexpr auto GL_COMPRESSED_RED_RGTC1 = mwrap_glad_capture::value_GL_COMPRESSED_RED_RGTC1;
inline constexpr auto GL_COMPRESSED_RG = mwrap_glad_capture::value_GL_COMPRESSED_RG;
inline constexpr auto GL_COMPRESSED_RGB = mwrap_glad_capture::value_GL_COMPRESSED_RGB;
inline constexpr auto GL_COMPRESSED_RGBA = mwrap_glad_capture::value_GL_COMPRESSED_RGBA;
inline constexpr auto GL_COMPRESSED_RG_RGTC2 = mwrap_glad_capture::value_GL_COMPRESSED_RG_RGTC2;
inline constexpr auto GL_COMPRESSED_SIGNED_RED_RGTC1 = mwrap_glad_capture::value_GL_COMPRESSED_SIGNED_RED_RGTC1;
inline constexpr auto GL_COMPRESSED_SIGNED_RG_RGTC2 = mwrap_glad_capture::value_GL_COMPRESSED_SIGNED_RG_RGTC2;
inline constexpr auto GL_COMPRESSED_SRGB = mwrap_glad_capture::value_GL_COMPRESSED_SRGB;
inline constexpr auto GL_COMPRESSED_SRGB_ALPHA = mwrap_glad_capture::value_GL_COMPRESSED_SRGB_ALPHA;
inline constexpr auto GL_COMPRESSED_TEXTURE_FORMATS = mwrap_glad_capture::value_GL_COMPRESSED_TEXTURE_FORMATS;
inline constexpr auto GL_CONDITION_SATISFIED = mwrap_glad_capture::value_GL_CONDITION_SATISFIED;
inline constexpr auto GL_CONSTANT_ALPHA = mwrap_glad_capture::value_GL_CONSTANT_ALPHA;
inline constexpr auto GL_CONSTANT_COLOR = mwrap_glad_capture::value_GL_CONSTANT_COLOR;
inline constexpr auto GL_CONTEXT_COMPATIBILITY_PROFILE_BIT = mwrap_glad_capture::value_GL_CONTEXT_COMPATIBILITY_PROFILE_BIT;
inline constexpr auto GL_CONTEXT_CORE_PROFILE_BIT = mwrap_glad_capture::value_GL_CONTEXT_CORE_PROFILE_BIT;
inline constexpr auto GL_CONTEXT_FLAGS = mwrap_glad_capture::value_GL_CONTEXT_FLAGS;
inline constexpr auto GL_CONTEXT_FLAG_FORWARD_COMPATIBLE_BIT = mwrap_glad_capture::value_GL_CONTEXT_FLAG_FORWARD_COMPATIBLE_BIT;
inline constexpr auto GL_CONTEXT_PROFILE_MASK = mwrap_glad_capture::value_GL_CONTEXT_PROFILE_MASK;
inline constexpr auto GL_COPY = mwrap_glad_capture::value_GL_COPY;
inline constexpr auto GL_COPY_INVERTED = mwrap_glad_capture::value_GL_COPY_INVERTED;
inline constexpr auto GL_COPY_READ_BUFFER = mwrap_glad_capture::value_GL_COPY_READ_BUFFER;
inline constexpr auto GL_COPY_WRITE_BUFFER = mwrap_glad_capture::value_GL_COPY_WRITE_BUFFER;
inline constexpr auto GL_CULL_FACE = mwrap_glad_capture::value_GL_CULL_FACE;
inline constexpr auto GL_CULL_FACE_MODE = mwrap_glad_capture::value_GL_CULL_FACE_MODE;
inline constexpr auto GL_CURRENT_PROGRAM = mwrap_glad_capture::value_GL_CURRENT_PROGRAM;
inline constexpr auto GL_CURRENT_QUERY = mwrap_glad_capture::value_GL_CURRENT_QUERY;
inline constexpr auto GL_CURRENT_VERTEX_ATTRIB = mwrap_glad_capture::value_GL_CURRENT_VERTEX_ATTRIB;
inline constexpr auto GL_CW = mwrap_glad_capture::value_GL_CW;
inline constexpr auto GL_DECR = mwrap_glad_capture::value_GL_DECR;
inline constexpr auto GL_DECR_WRAP = mwrap_glad_capture::value_GL_DECR_WRAP;
inline constexpr auto GL_DELETE_STATUS = mwrap_glad_capture::value_GL_DELETE_STATUS;
inline constexpr auto GL_DEPTH = mwrap_glad_capture::value_GL_DEPTH;
inline constexpr auto GL_DEPTH24_STENCIL8 = mwrap_glad_capture::value_GL_DEPTH24_STENCIL8;
inline constexpr auto GL_DEPTH32F_STENCIL8 = mwrap_glad_capture::value_GL_DEPTH32F_STENCIL8;
inline constexpr auto GL_DEPTH_ATTACHMENT = mwrap_glad_capture::value_GL_DEPTH_ATTACHMENT;
inline constexpr auto GL_DEPTH_BUFFER_BIT = mwrap_glad_capture::value_GL_DEPTH_BUFFER_BIT;
inline constexpr auto GL_DEPTH_CLAMP = mwrap_glad_capture::value_GL_DEPTH_CLAMP;
inline constexpr auto GL_DEPTH_CLEAR_VALUE = mwrap_glad_capture::value_GL_DEPTH_CLEAR_VALUE;
inline constexpr auto GL_DEPTH_COMPONENT = mwrap_glad_capture::value_GL_DEPTH_COMPONENT;
inline constexpr auto GL_DEPTH_COMPONENT16 = mwrap_glad_capture::value_GL_DEPTH_COMPONENT16;
inline constexpr auto GL_DEPTH_COMPONENT24 = mwrap_glad_capture::value_GL_DEPTH_COMPONENT24;
inline constexpr auto GL_DEPTH_COMPONENT32 = mwrap_glad_capture::value_GL_DEPTH_COMPONENT32;
inline constexpr auto GL_DEPTH_COMPONENT32F = mwrap_glad_capture::value_GL_DEPTH_COMPONENT32F;
inline constexpr auto GL_DEPTH_FUNC = mwrap_glad_capture::value_GL_DEPTH_FUNC;
inline constexpr auto GL_DEPTH_RANGE = mwrap_glad_capture::value_GL_DEPTH_RANGE;
inline constexpr auto GL_DEPTH_STENCIL = mwrap_glad_capture::value_GL_DEPTH_STENCIL;
inline constexpr auto GL_DEPTH_STENCIL_ATTACHMENT = mwrap_glad_capture::value_GL_DEPTH_STENCIL_ATTACHMENT;
inline constexpr auto GL_DEPTH_TEST = mwrap_glad_capture::value_GL_DEPTH_TEST;
inline constexpr auto GL_DEPTH_WRITEMASK = mwrap_glad_capture::value_GL_DEPTH_WRITEMASK;
inline constexpr auto GL_DITHER = mwrap_glad_capture::value_GL_DITHER;
inline constexpr auto GL_DONT_CARE = mwrap_glad_capture::value_GL_DONT_CARE;
inline constexpr auto GL_DOUBLE = mwrap_glad_capture::value_GL_DOUBLE;
inline constexpr auto GL_DOUBLEBUFFER = mwrap_glad_capture::value_GL_DOUBLEBUFFER;
inline constexpr auto GL_DOUBLE_MAT2 = mwrap_glad_capture::value_GL_DOUBLE_MAT2;
inline constexpr auto GL_DOUBLE_MAT2x3 = mwrap_glad_capture::value_GL_DOUBLE_MAT2x3;
inline constexpr auto GL_DOUBLE_MAT2x4 = mwrap_glad_capture::value_GL_DOUBLE_MAT2x4;
inline constexpr auto GL_DOUBLE_MAT3 = mwrap_glad_capture::value_GL_DOUBLE_MAT3;
inline constexpr auto GL_DOUBLE_MAT3x2 = mwrap_glad_capture::value_GL_DOUBLE_MAT3x2;
inline constexpr auto GL_DOUBLE_MAT3x4 = mwrap_glad_capture::value_GL_DOUBLE_MAT3x4;
inline constexpr auto GL_DOUBLE_MAT4 = mwrap_glad_capture::value_GL_DOUBLE_MAT4;
inline constexpr auto GL_DOUBLE_MAT4x2 = mwrap_glad_capture::value_GL_DOUBLE_MAT4x2;
inline constexpr auto GL_DOUBLE_MAT4x3 = mwrap_glad_capture::value_GL_DOUBLE_MAT4x3;
inline constexpr auto GL_DOUBLE_VEC2 = mwrap_glad_capture::value_GL_DOUBLE_VEC2;
inline constexpr auto GL_DOUBLE_VEC3 = mwrap_glad_capture::value_GL_DOUBLE_VEC3;
inline constexpr auto GL_DOUBLE_VEC4 = mwrap_glad_capture::value_GL_DOUBLE_VEC4;
inline constexpr auto GL_DRAW_BUFFER = mwrap_glad_capture::value_GL_DRAW_BUFFER;
inline constexpr auto GL_DRAW_BUFFER0 = mwrap_glad_capture::value_GL_DRAW_BUFFER0;
inline constexpr auto GL_DRAW_BUFFER1 = mwrap_glad_capture::value_GL_DRAW_BUFFER1;
inline constexpr auto GL_DRAW_BUFFER10 = mwrap_glad_capture::value_GL_DRAW_BUFFER10;
inline constexpr auto GL_DRAW_BUFFER11 = mwrap_glad_capture::value_GL_DRAW_BUFFER11;
inline constexpr auto GL_DRAW_BUFFER12 = mwrap_glad_capture::value_GL_DRAW_BUFFER12;
inline constexpr auto GL_DRAW_BUFFER13 = mwrap_glad_capture::value_GL_DRAW_BUFFER13;
inline constexpr auto GL_DRAW_BUFFER14 = mwrap_glad_capture::value_GL_DRAW_BUFFER14;
inline constexpr auto GL_DRAW_BUFFER15 = mwrap_glad_capture::value_GL_DRAW_BUFFER15;
inline constexpr auto GL_DRAW_BUFFER2 = mwrap_glad_capture::value_GL_DRAW_BUFFER2;
inline constexpr auto GL_DRAW_BUFFER3 = mwrap_glad_capture::value_GL_DRAW_BUFFER3;
inline constexpr auto GL_DRAW_BUFFER4 = mwrap_glad_capture::value_GL_DRAW_BUFFER4;
inline constexpr auto GL_DRAW_BUFFER5 = mwrap_glad_capture::value_GL_DRAW_BUFFER5;
inline constexpr auto GL_DRAW_BUFFER6 = mwrap_glad_capture::value_GL_DRAW_BUFFER6;
inline constexpr auto GL_DRAW_BUFFER7 = mwrap_glad_capture::value_GL_DRAW_BUFFER7;
inline constexpr auto GL_DRAW_BUFFER8 = mwrap_glad_capture::value_GL_DRAW_BUFFER8;
inline constexpr auto GL_DRAW_BUFFER9 = mwrap_glad_capture::value_GL_DRAW_BUFFER9;
inline constexpr auto GL_DRAW_FRAMEBUFFER = mwrap_glad_capture::value_GL_DRAW_FRAMEBUFFER;
inline constexpr auto GL_DRAW_FRAMEBUFFER_BINDING = mwrap_glad_capture::value_GL_DRAW_FRAMEBUFFER_BINDING;
inline constexpr auto GL_DRAW_INDIRECT_BUFFER = mwrap_glad_capture::value_GL_DRAW_INDIRECT_BUFFER;
inline constexpr auto GL_DRAW_INDIRECT_BUFFER_BINDING = mwrap_glad_capture::value_GL_DRAW_INDIRECT_BUFFER_BINDING;
inline constexpr auto GL_DST_ALPHA = mwrap_glad_capture::value_GL_DST_ALPHA;
inline constexpr auto GL_DST_COLOR = mwrap_glad_capture::value_GL_DST_COLOR;
inline constexpr auto GL_DYNAMIC_COPY = mwrap_glad_capture::value_GL_DYNAMIC_COPY;
inline constexpr auto GL_DYNAMIC_DRAW = mwrap_glad_capture::value_GL_DYNAMIC_DRAW;
inline constexpr auto GL_DYNAMIC_READ = mwrap_glad_capture::value_GL_DYNAMIC_READ;
inline constexpr auto GL_ELEMENT_ARRAY_BUFFER = mwrap_glad_capture::value_GL_ELEMENT_ARRAY_BUFFER;
inline constexpr auto GL_ELEMENT_ARRAY_BUFFER_BINDING = mwrap_glad_capture::value_GL_ELEMENT_ARRAY_BUFFER_BINDING;
inline constexpr auto GL_EQUAL = mwrap_glad_capture::value_GL_EQUAL;
inline constexpr auto GL_EQUIV = mwrap_glad_capture::value_GL_EQUIV;
inline constexpr auto GL_EXTENSIONS = mwrap_glad_capture::value_GL_EXTENSIONS;
inline constexpr auto GL_FALSE = mwrap_glad_capture::value_GL_FALSE;
inline constexpr auto GL_FASTEST = mwrap_glad_capture::value_GL_FASTEST;
inline constexpr auto GL_FILL = mwrap_glad_capture::value_GL_FILL;
inline constexpr auto GL_FIRST_VERTEX_CONVENTION = mwrap_glad_capture::value_GL_FIRST_VERTEX_CONVENTION;
inline constexpr auto GL_FIXED = mwrap_glad_capture::value_GL_FIXED;
inline constexpr auto GL_FIXED_ONLY = mwrap_glad_capture::value_GL_FIXED_ONLY;
inline constexpr auto GL_FLOAT = mwrap_glad_capture::value_GL_FLOAT;
inline constexpr auto GL_FLOAT_32_UNSIGNED_INT_24_8_REV = mwrap_glad_capture::value_GL_FLOAT_32_UNSIGNED_INT_24_8_REV;
inline constexpr auto GL_FLOAT_MAT2 = mwrap_glad_capture::value_GL_FLOAT_MAT2;
inline constexpr auto GL_FLOAT_MAT2x3 = mwrap_glad_capture::value_GL_FLOAT_MAT2x3;
inline constexpr auto GL_FLOAT_MAT2x4 = mwrap_glad_capture::value_GL_FLOAT_MAT2x4;
inline constexpr auto GL_FLOAT_MAT3 = mwrap_glad_capture::value_GL_FLOAT_MAT3;
inline constexpr auto GL_FLOAT_MAT3x2 = mwrap_glad_capture::value_GL_FLOAT_MAT3x2;
inline constexpr auto GL_FLOAT_MAT3x4 = mwrap_glad_capture::value_GL_FLOAT_MAT3x4;
inline constexpr auto GL_FLOAT_MAT4 = mwrap_glad_capture::value_GL_FLOAT_MAT4;
inline constexpr auto GL_FLOAT_MAT4x2 = mwrap_glad_capture::value_GL_FLOAT_MAT4x2;
inline constexpr auto GL_FLOAT_MAT4x3 = mwrap_glad_capture::value_GL_FLOAT_MAT4x3;
inline constexpr auto GL_FLOAT_VEC2 = mwrap_glad_capture::value_GL_FLOAT_VEC2;
inline constexpr auto GL_FLOAT_VEC3 = mwrap_glad_capture::value_GL_FLOAT_VEC3;
inline constexpr auto GL_FLOAT_VEC4 = mwrap_glad_capture::value_GL_FLOAT_VEC4;
inline constexpr auto GL_FRACTIONAL_EVEN = mwrap_glad_capture::value_GL_FRACTIONAL_EVEN;
inline constexpr auto GL_FRACTIONAL_ODD = mwrap_glad_capture::value_GL_FRACTIONAL_ODD;
inline constexpr auto GL_FRAGMENT_INTERPOLATION_OFFSET_BITS = mwrap_glad_capture::value_GL_FRAGMENT_INTERPOLATION_OFFSET_BITS;
inline constexpr auto GL_FRAGMENT_SHADER = mwrap_glad_capture::value_GL_FRAGMENT_SHADER;
inline constexpr auto GL_FRAGMENT_SHADER_BIT = mwrap_glad_capture::value_GL_FRAGMENT_SHADER_BIT;
inline constexpr auto GL_FRAGMENT_SHADER_DERIVATIVE_HINT = mwrap_glad_capture::value_GL_FRAGMENT_SHADER_DERIVATIVE_HINT;
inline constexpr auto GL_FRAMEBUFFER = mwrap_glad_capture::value_GL_FRAMEBUFFER;
inline constexpr auto GL_FRAMEBUFFER_ATTACHMENT_ALPHA_SIZE = mwrap_glad_capture::value_GL_FRAMEBUFFER_ATTACHMENT_ALPHA_SIZE;
inline constexpr auto GL_FRAMEBUFFER_ATTACHMENT_BLUE_SIZE = mwrap_glad_capture::value_GL_FRAMEBUFFER_ATTACHMENT_BLUE_SIZE;
inline constexpr auto GL_FRAMEBUFFER_ATTACHMENT_COLOR_ENCODING = mwrap_glad_capture::value_GL_FRAMEBUFFER_ATTACHMENT_COLOR_ENCODING;
inline constexpr auto GL_FRAMEBUFFER_ATTACHMENT_COMPONENT_TYPE = mwrap_glad_capture::value_GL_FRAMEBUFFER_ATTACHMENT_COMPONENT_TYPE;
inline constexpr auto GL_FRAMEBUFFER_ATTACHMENT_DEPTH_SIZE = mwrap_glad_capture::value_GL_FRAMEBUFFER_ATTACHMENT_DEPTH_SIZE;
inline constexpr auto GL_FRAMEBUFFER_ATTACHMENT_GREEN_SIZE = mwrap_glad_capture::value_GL_FRAMEBUFFER_ATTACHMENT_GREEN_SIZE;
inline constexpr auto GL_FRAMEBUFFER_ATTACHMENT_LAYERED = mwrap_glad_capture::value_GL_FRAMEBUFFER_ATTACHMENT_LAYERED;
inline constexpr auto GL_FRAMEBUFFER_ATTACHMENT_OBJECT_NAME = mwrap_glad_capture::value_GL_FRAMEBUFFER_ATTACHMENT_OBJECT_NAME;
inline constexpr auto GL_FRAMEBUFFER_ATTACHMENT_OBJECT_TYPE = mwrap_glad_capture::value_GL_FRAMEBUFFER_ATTACHMENT_OBJECT_TYPE;
inline constexpr auto GL_FRAMEBUFFER_ATTACHMENT_RED_SIZE = mwrap_glad_capture::value_GL_FRAMEBUFFER_ATTACHMENT_RED_SIZE;
inline constexpr auto GL_FRAMEBUFFER_ATTACHMENT_STENCIL_SIZE = mwrap_glad_capture::value_GL_FRAMEBUFFER_ATTACHMENT_STENCIL_SIZE;
inline constexpr auto GL_FRAMEBUFFER_ATTACHMENT_TEXTURE_CUBE_MAP_FACE = mwrap_glad_capture::value_GL_FRAMEBUFFER_ATTACHMENT_TEXTURE_CUBE_MAP_FACE;
inline constexpr auto GL_FRAMEBUFFER_ATTACHMENT_TEXTURE_LAYER = mwrap_glad_capture::value_GL_FRAMEBUFFER_ATTACHMENT_TEXTURE_LAYER;
inline constexpr auto GL_FRAMEBUFFER_ATTACHMENT_TEXTURE_LEVEL = mwrap_glad_capture::value_GL_FRAMEBUFFER_ATTACHMENT_TEXTURE_LEVEL;
inline constexpr auto GL_FRAMEBUFFER_BINDING = mwrap_glad_capture::value_GL_FRAMEBUFFER_BINDING;
inline constexpr auto GL_FRAMEBUFFER_COMPLETE = mwrap_glad_capture::value_GL_FRAMEBUFFER_COMPLETE;
inline constexpr auto GL_FRAMEBUFFER_DEFAULT = mwrap_glad_capture::value_GL_FRAMEBUFFER_DEFAULT;
inline constexpr auto GL_FRAMEBUFFER_INCOMPLETE_ATTACHMENT = mwrap_glad_capture::value_GL_FRAMEBUFFER_INCOMPLETE_ATTACHMENT;
inline constexpr auto GL_FRAMEBUFFER_INCOMPLETE_DRAW_BUFFER = mwrap_glad_capture::value_GL_FRAMEBUFFER_INCOMPLETE_DRAW_BUFFER;
inline constexpr auto GL_FRAMEBUFFER_INCOMPLETE_LAYER_TARGETS = mwrap_glad_capture::value_GL_FRAMEBUFFER_INCOMPLETE_LAYER_TARGETS;
inline constexpr auto GL_FRAMEBUFFER_INCOMPLETE_MISSING_ATTACHMENT = mwrap_glad_capture::value_GL_FRAMEBUFFER_INCOMPLETE_MISSING_ATTACHMENT;
inline constexpr auto GL_FRAMEBUFFER_INCOMPLETE_MULTISAMPLE = mwrap_glad_capture::value_GL_FRAMEBUFFER_INCOMPLETE_MULTISAMPLE;
inline constexpr auto GL_FRAMEBUFFER_INCOMPLETE_READ_BUFFER = mwrap_glad_capture::value_GL_FRAMEBUFFER_INCOMPLETE_READ_BUFFER;
inline constexpr auto GL_FRAMEBUFFER_SRGB = mwrap_glad_capture::value_GL_FRAMEBUFFER_SRGB;
inline constexpr auto GL_FRAMEBUFFER_UNDEFINED = mwrap_glad_capture::value_GL_FRAMEBUFFER_UNDEFINED;
inline constexpr auto GL_FRAMEBUFFER_UNSUPPORTED = mwrap_glad_capture::value_GL_FRAMEBUFFER_UNSUPPORTED;
inline constexpr auto GL_FRONT = mwrap_glad_capture::value_GL_FRONT;
inline constexpr auto GL_FRONT_AND_BACK = mwrap_glad_capture::value_GL_FRONT_AND_BACK;
inline constexpr auto GL_FRONT_FACE = mwrap_glad_capture::value_GL_FRONT_FACE;
inline constexpr auto GL_FRONT_LEFT = mwrap_glad_capture::value_GL_FRONT_LEFT;
inline constexpr auto GL_FRONT_RIGHT = mwrap_glad_capture::value_GL_FRONT_RIGHT;
inline constexpr auto GL_FUNC_ADD = mwrap_glad_capture::value_GL_FUNC_ADD;
inline constexpr auto GL_FUNC_REVERSE_SUBTRACT = mwrap_glad_capture::value_GL_FUNC_REVERSE_SUBTRACT;
inline constexpr auto GL_FUNC_SUBTRACT = mwrap_glad_capture::value_GL_FUNC_SUBTRACT;
inline constexpr auto GL_GEOMETRY_INPUT_TYPE = mwrap_glad_capture::value_GL_GEOMETRY_INPUT_TYPE;
inline constexpr auto GL_GEOMETRY_OUTPUT_TYPE = mwrap_glad_capture::value_GL_GEOMETRY_OUTPUT_TYPE;
inline constexpr auto GL_GEOMETRY_SHADER = mwrap_glad_capture::value_GL_GEOMETRY_SHADER;
inline constexpr auto GL_GEOMETRY_SHADER_BIT = mwrap_glad_capture::value_GL_GEOMETRY_SHADER_BIT;
inline constexpr auto GL_GEOMETRY_SHADER_INVOCATIONS = mwrap_glad_capture::value_GL_GEOMETRY_SHADER_INVOCATIONS;
inline constexpr auto GL_GEOMETRY_VERTICES_OUT = mwrap_glad_capture::value_GL_GEOMETRY_VERTICES_OUT;
inline constexpr auto GL_GEQUAL = mwrap_glad_capture::value_GL_GEQUAL;
inline constexpr auto GL_GREATER = mwrap_glad_capture::value_GL_GREATER;
inline constexpr auto GL_GREEN = mwrap_glad_capture::value_GL_GREEN;
inline constexpr auto GL_GREEN_INTEGER = mwrap_glad_capture::value_GL_GREEN_INTEGER;
inline constexpr auto GL_HALF_FLOAT = mwrap_glad_capture::value_GL_HALF_FLOAT;
inline constexpr auto GL_HIGH_FLOAT = mwrap_glad_capture::value_GL_HIGH_FLOAT;
inline constexpr auto GL_HIGH_INT = mwrap_glad_capture::value_GL_HIGH_INT;
inline constexpr auto GL_IMPLEMENTATION_COLOR_READ_FORMAT = mwrap_glad_capture::value_GL_IMPLEMENTATION_COLOR_READ_FORMAT;
inline constexpr auto GL_IMPLEMENTATION_COLOR_READ_TYPE = mwrap_glad_capture::value_GL_IMPLEMENTATION_COLOR_READ_TYPE;
inline constexpr auto GL_INCR = mwrap_glad_capture::value_GL_INCR;
inline constexpr auto GL_INCR_WRAP = mwrap_glad_capture::value_GL_INCR_WRAP;
inline constexpr auto GL_INFO_LOG_LENGTH = mwrap_glad_capture::value_GL_INFO_LOG_LENGTH;
inline constexpr auto GL_INT = mwrap_glad_capture::value_GL_INT;
inline constexpr auto GL_INTERLEAVED_ATTRIBS = mwrap_glad_capture::value_GL_INTERLEAVED_ATTRIBS;
inline constexpr auto GL_INT_2_10_10_10_REV = mwrap_glad_capture::value_GL_INT_2_10_10_10_REV;
inline constexpr auto GL_INT_SAMPLER_1D = mwrap_glad_capture::value_GL_INT_SAMPLER_1D;
inline constexpr auto GL_INT_SAMPLER_1D_ARRAY = mwrap_glad_capture::value_GL_INT_SAMPLER_1D_ARRAY;
inline constexpr auto GL_INT_SAMPLER_2D = mwrap_glad_capture::value_GL_INT_SAMPLER_2D;
inline constexpr auto GL_INT_SAMPLER_2D_ARRAY = mwrap_glad_capture::value_GL_INT_SAMPLER_2D_ARRAY;
inline constexpr auto GL_INT_SAMPLER_2D_MULTISAMPLE = mwrap_glad_capture::value_GL_INT_SAMPLER_2D_MULTISAMPLE;
inline constexpr auto GL_INT_SAMPLER_2D_MULTISAMPLE_ARRAY = mwrap_glad_capture::value_GL_INT_SAMPLER_2D_MULTISAMPLE_ARRAY;
inline constexpr auto GL_INT_SAMPLER_2D_RECT = mwrap_glad_capture::value_GL_INT_SAMPLER_2D_RECT;
inline constexpr auto GL_INT_SAMPLER_3D = mwrap_glad_capture::value_GL_INT_SAMPLER_3D;
inline constexpr auto GL_INT_SAMPLER_BUFFER = mwrap_glad_capture::value_GL_INT_SAMPLER_BUFFER;
inline constexpr auto GL_INT_SAMPLER_CUBE = mwrap_glad_capture::value_GL_INT_SAMPLER_CUBE;
inline constexpr auto GL_INT_SAMPLER_CUBE_MAP_ARRAY = mwrap_glad_capture::value_GL_INT_SAMPLER_CUBE_MAP_ARRAY;
inline constexpr auto GL_INT_VEC2 = mwrap_glad_capture::value_GL_INT_VEC2;
inline constexpr auto GL_INT_VEC3 = mwrap_glad_capture::value_GL_INT_VEC3;
inline constexpr auto GL_INT_VEC4 = mwrap_glad_capture::value_GL_INT_VEC4;
inline constexpr auto GL_INVALID_ENUM = mwrap_glad_capture::value_GL_INVALID_ENUM;
inline constexpr auto GL_INVALID_FRAMEBUFFER_OPERATION = mwrap_glad_capture::value_GL_INVALID_FRAMEBUFFER_OPERATION;
inline constexpr auto GL_INVALID_INDEX = mwrap_glad_capture::value_GL_INVALID_INDEX;
inline constexpr auto GL_INVALID_OPERATION = mwrap_glad_capture::value_GL_INVALID_OPERATION;
inline constexpr auto GL_INVALID_VALUE = mwrap_glad_capture::value_GL_INVALID_VALUE;
inline constexpr auto GL_INVERT = mwrap_glad_capture::value_GL_INVERT;
inline constexpr auto GL_ISOLINES = mwrap_glad_capture::value_GL_ISOLINES;
inline constexpr auto GL_KEEP = mwrap_glad_capture::value_GL_KEEP;
inline constexpr auto GL_LAST_VERTEX_CONVENTION = mwrap_glad_capture::value_GL_LAST_VERTEX_CONVENTION;
inline constexpr auto GL_LAYER_PROVOKING_VERTEX = mwrap_glad_capture::value_GL_LAYER_PROVOKING_VERTEX;
inline constexpr auto GL_LEFT = mwrap_glad_capture::value_GL_LEFT;
inline constexpr auto GL_LEQUAL = mwrap_glad_capture::value_GL_LEQUAL;
inline constexpr auto GL_LESS = mwrap_glad_capture::value_GL_LESS;
inline constexpr auto GL_LINE = mwrap_glad_capture::value_GL_LINE;
inline constexpr auto GL_LINEAR = mwrap_glad_capture::value_GL_LINEAR;
inline constexpr auto GL_LINEAR_MIPMAP_LINEAR = mwrap_glad_capture::value_GL_LINEAR_MIPMAP_LINEAR;
inline constexpr auto GL_LINEAR_MIPMAP_NEAREST = mwrap_glad_capture::value_GL_LINEAR_MIPMAP_NEAREST;
inline constexpr auto GL_LINES = mwrap_glad_capture::value_GL_LINES;
inline constexpr auto GL_LINES_ADJACENCY = mwrap_glad_capture::value_GL_LINES_ADJACENCY;
inline constexpr auto GL_LINE_LOOP = mwrap_glad_capture::value_GL_LINE_LOOP;
inline constexpr auto GL_LINE_SMOOTH = mwrap_glad_capture::value_GL_LINE_SMOOTH;
inline constexpr auto GL_LINE_SMOOTH_HINT = mwrap_glad_capture::value_GL_LINE_SMOOTH_HINT;
inline constexpr auto GL_LINE_STRIP = mwrap_glad_capture::value_GL_LINE_STRIP;
inline constexpr auto GL_LINE_STRIP_ADJACENCY = mwrap_glad_capture::value_GL_LINE_STRIP_ADJACENCY;
inline constexpr auto GL_LINE_WIDTH = mwrap_glad_capture::value_GL_LINE_WIDTH;
inline constexpr auto GL_LINE_WIDTH_GRANULARITY = mwrap_glad_capture::value_GL_LINE_WIDTH_GRANULARITY;
inline constexpr auto GL_LINE_WIDTH_RANGE = mwrap_glad_capture::value_GL_LINE_WIDTH_RANGE;
inline constexpr auto GL_LINK_STATUS = mwrap_glad_capture::value_GL_LINK_STATUS;
inline constexpr auto GL_LOGIC_OP_MODE = mwrap_glad_capture::value_GL_LOGIC_OP_MODE;
inline constexpr auto GL_LOWER_LEFT = mwrap_glad_capture::value_GL_LOWER_LEFT;
inline constexpr auto GL_LOW_FLOAT = mwrap_glad_capture::value_GL_LOW_FLOAT;
inline constexpr auto GL_LOW_INT = mwrap_glad_capture::value_GL_LOW_INT;
inline constexpr auto GL_MAJOR_VERSION = mwrap_glad_capture::value_GL_MAJOR_VERSION;
inline constexpr auto GL_MAP_FLUSH_EXPLICIT_BIT = mwrap_glad_capture::value_GL_MAP_FLUSH_EXPLICIT_BIT;
inline constexpr auto GL_MAP_INVALIDATE_BUFFER_BIT = mwrap_glad_capture::value_GL_MAP_INVALIDATE_BUFFER_BIT;
inline constexpr auto GL_MAP_INVALIDATE_RANGE_BIT = mwrap_glad_capture::value_GL_MAP_INVALIDATE_RANGE_BIT;
inline constexpr auto GL_MAP_READ_BIT = mwrap_glad_capture::value_GL_MAP_READ_BIT;
inline constexpr auto GL_MAP_UNSYNCHRONIZED_BIT = mwrap_glad_capture::value_GL_MAP_UNSYNCHRONIZED_BIT;
inline constexpr auto GL_MAP_WRITE_BIT = mwrap_glad_capture::value_GL_MAP_WRITE_BIT;
inline constexpr auto GL_MAX = mwrap_glad_capture::value_GL_MAX;
inline constexpr auto GL_MAX_3D_TEXTURE_SIZE = mwrap_glad_capture::value_GL_MAX_3D_TEXTURE_SIZE;
inline constexpr auto GL_MAX_ARRAY_TEXTURE_LAYERS = mwrap_glad_capture::value_GL_MAX_ARRAY_TEXTURE_LAYERS;
inline constexpr auto GL_MAX_CLIP_DISTANCES = mwrap_glad_capture::value_GL_MAX_CLIP_DISTANCES;
inline constexpr auto GL_MAX_COLOR_ATTACHMENTS = mwrap_glad_capture::value_GL_MAX_COLOR_ATTACHMENTS;
inline constexpr auto GL_MAX_COLOR_TEXTURE_SAMPLES = mwrap_glad_capture::value_GL_MAX_COLOR_TEXTURE_SAMPLES;
inline constexpr auto GL_MAX_COMBINED_FRAGMENT_UNIFORM_COMPONENTS = mwrap_glad_capture::value_GL_MAX_COMBINED_FRAGMENT_UNIFORM_COMPONENTS;
inline constexpr auto GL_MAX_COMBINED_GEOMETRY_UNIFORM_COMPONENTS = mwrap_glad_capture::value_GL_MAX_COMBINED_GEOMETRY_UNIFORM_COMPONENTS;
inline constexpr auto GL_MAX_COMBINED_TESS_CONTROL_UNIFORM_COMPONENTS = mwrap_glad_capture::value_GL_MAX_COMBINED_TESS_CONTROL_UNIFORM_COMPONENTS;
inline constexpr auto GL_MAX_COMBINED_TESS_EVALUATION_UNIFORM_COMPONENTS = mwrap_glad_capture::value_GL_MAX_COMBINED_TESS_EVALUATION_UNIFORM_COMPONENTS;
inline constexpr auto GL_MAX_COMBINED_TEXTURE_IMAGE_UNITS = mwrap_glad_capture::value_GL_MAX_COMBINED_TEXTURE_IMAGE_UNITS;
inline constexpr auto GL_MAX_COMBINED_UNIFORM_BLOCKS = mwrap_glad_capture::value_GL_MAX_COMBINED_UNIFORM_BLOCKS;
inline constexpr auto GL_MAX_COMBINED_VERTEX_UNIFORM_COMPONENTS = mwrap_glad_capture::value_GL_MAX_COMBINED_VERTEX_UNIFORM_COMPONENTS;
inline constexpr auto GL_MAX_CUBE_MAP_TEXTURE_SIZE = mwrap_glad_capture::value_GL_MAX_CUBE_MAP_TEXTURE_SIZE;
inline constexpr auto GL_MAX_DEPTH_TEXTURE_SAMPLES = mwrap_glad_capture::value_GL_MAX_DEPTH_TEXTURE_SAMPLES;
inline constexpr auto GL_MAX_DRAW_BUFFERS = mwrap_glad_capture::value_GL_MAX_DRAW_BUFFERS;
inline constexpr auto GL_MAX_DUAL_SOURCE_DRAW_BUFFERS = mwrap_glad_capture::value_GL_MAX_DUAL_SOURCE_DRAW_BUFFERS;
inline constexpr auto GL_MAX_ELEMENTS_INDICES = mwrap_glad_capture::value_GL_MAX_ELEMENTS_INDICES;
inline constexpr auto GL_MAX_ELEMENTS_VERTICES = mwrap_glad_capture::value_GL_MAX_ELEMENTS_VERTICES;
inline constexpr auto GL_MAX_FRAGMENT_INPUT_COMPONENTS = mwrap_glad_capture::value_GL_MAX_FRAGMENT_INPUT_COMPONENTS;
inline constexpr auto GL_MAX_FRAGMENT_INTERPOLATION_OFFSET = mwrap_glad_capture::value_GL_MAX_FRAGMENT_INTERPOLATION_OFFSET;
inline constexpr auto GL_MAX_FRAGMENT_UNIFORM_BLOCKS = mwrap_glad_capture::value_GL_MAX_FRAGMENT_UNIFORM_BLOCKS;
inline constexpr auto GL_MAX_FRAGMENT_UNIFORM_COMPONENTS = mwrap_glad_capture::value_GL_MAX_FRAGMENT_UNIFORM_COMPONENTS;
inline constexpr auto GL_MAX_FRAGMENT_UNIFORM_VECTORS = mwrap_glad_capture::value_GL_MAX_FRAGMENT_UNIFORM_VECTORS;
inline constexpr auto GL_MAX_GEOMETRY_INPUT_COMPONENTS = mwrap_glad_capture::value_GL_MAX_GEOMETRY_INPUT_COMPONENTS;
inline constexpr auto GL_MAX_GEOMETRY_OUTPUT_COMPONENTS = mwrap_glad_capture::value_GL_MAX_GEOMETRY_OUTPUT_COMPONENTS;
inline constexpr auto GL_MAX_GEOMETRY_OUTPUT_VERTICES = mwrap_glad_capture::value_GL_MAX_GEOMETRY_OUTPUT_VERTICES;
inline constexpr auto GL_MAX_GEOMETRY_SHADER_INVOCATIONS = mwrap_glad_capture::value_GL_MAX_GEOMETRY_SHADER_INVOCATIONS;
inline constexpr auto GL_MAX_GEOMETRY_TEXTURE_IMAGE_UNITS = mwrap_glad_capture::value_GL_MAX_GEOMETRY_TEXTURE_IMAGE_UNITS;
inline constexpr auto GL_MAX_GEOMETRY_TOTAL_OUTPUT_COMPONENTS = mwrap_glad_capture::value_GL_MAX_GEOMETRY_TOTAL_OUTPUT_COMPONENTS;
inline constexpr auto GL_MAX_GEOMETRY_UNIFORM_BLOCKS = mwrap_glad_capture::value_GL_MAX_GEOMETRY_UNIFORM_BLOCKS;
inline constexpr auto GL_MAX_GEOMETRY_UNIFORM_COMPONENTS = mwrap_glad_capture::value_GL_MAX_GEOMETRY_UNIFORM_COMPONENTS;
inline constexpr auto GL_MAX_INTEGER_SAMPLES = mwrap_glad_capture::value_GL_MAX_INTEGER_SAMPLES;
inline constexpr auto GL_MAX_PATCH_VERTICES = mwrap_glad_capture::value_GL_MAX_PATCH_VERTICES;
inline constexpr auto GL_MAX_PROGRAM_TEXEL_OFFSET = mwrap_glad_capture::value_GL_MAX_PROGRAM_TEXEL_OFFSET;
inline constexpr auto GL_MAX_PROGRAM_TEXTURE_GATHER_OFFSET = mwrap_glad_capture::value_GL_MAX_PROGRAM_TEXTURE_GATHER_OFFSET;
inline constexpr auto GL_MAX_RECTANGLE_TEXTURE_SIZE = mwrap_glad_capture::value_GL_MAX_RECTANGLE_TEXTURE_SIZE;
inline constexpr auto GL_MAX_RENDERBUFFER_SIZE = mwrap_glad_capture::value_GL_MAX_RENDERBUFFER_SIZE;
inline constexpr auto GL_MAX_SAMPLES = mwrap_glad_capture::value_GL_MAX_SAMPLES;
inline constexpr auto GL_MAX_SAMPLE_MASK_WORDS = mwrap_glad_capture::value_GL_MAX_SAMPLE_MASK_WORDS;
inline constexpr auto GL_MAX_SERVER_WAIT_TIMEOUT = mwrap_glad_capture::value_GL_MAX_SERVER_WAIT_TIMEOUT;
inline constexpr auto GL_MAX_SUBROUTINES = mwrap_glad_capture::value_GL_MAX_SUBROUTINES;
inline constexpr auto GL_MAX_SUBROUTINE_UNIFORM_LOCATIONS = mwrap_glad_capture::value_GL_MAX_SUBROUTINE_UNIFORM_LOCATIONS;
inline constexpr auto GL_MAX_TESS_CONTROL_INPUT_COMPONENTS = mwrap_glad_capture::value_GL_MAX_TESS_CONTROL_INPUT_COMPONENTS;
inline constexpr auto GL_MAX_TESS_CONTROL_OUTPUT_COMPONENTS = mwrap_glad_capture::value_GL_MAX_TESS_CONTROL_OUTPUT_COMPONENTS;
inline constexpr auto GL_MAX_TESS_CONTROL_TEXTURE_IMAGE_UNITS = mwrap_glad_capture::value_GL_MAX_TESS_CONTROL_TEXTURE_IMAGE_UNITS;
inline constexpr auto GL_MAX_TESS_CONTROL_TOTAL_OUTPUT_COMPONENTS = mwrap_glad_capture::value_GL_MAX_TESS_CONTROL_TOTAL_OUTPUT_COMPONENTS;
inline constexpr auto GL_MAX_TESS_CONTROL_UNIFORM_BLOCKS = mwrap_glad_capture::value_GL_MAX_TESS_CONTROL_UNIFORM_BLOCKS;
inline constexpr auto GL_MAX_TESS_CONTROL_UNIFORM_COMPONENTS = mwrap_glad_capture::value_GL_MAX_TESS_CONTROL_UNIFORM_COMPONENTS;
inline constexpr auto GL_MAX_TESS_EVALUATION_INPUT_COMPONENTS = mwrap_glad_capture::value_GL_MAX_TESS_EVALUATION_INPUT_COMPONENTS;
inline constexpr auto GL_MAX_TESS_EVALUATION_OUTPUT_COMPONENTS = mwrap_glad_capture::value_GL_MAX_TESS_EVALUATION_OUTPUT_COMPONENTS;
inline constexpr auto GL_MAX_TESS_EVALUATION_TEXTURE_IMAGE_UNITS = mwrap_glad_capture::value_GL_MAX_TESS_EVALUATION_TEXTURE_IMAGE_UNITS;
inline constexpr auto GL_MAX_TESS_EVALUATION_UNIFORM_BLOCKS = mwrap_glad_capture::value_GL_MAX_TESS_EVALUATION_UNIFORM_BLOCKS;
inline constexpr auto GL_MAX_TESS_EVALUATION_UNIFORM_COMPONENTS = mwrap_glad_capture::value_GL_MAX_TESS_EVALUATION_UNIFORM_COMPONENTS;
inline constexpr auto GL_MAX_TESS_GEN_LEVEL = mwrap_glad_capture::value_GL_MAX_TESS_GEN_LEVEL;
inline constexpr auto GL_MAX_TESS_PATCH_COMPONENTS = mwrap_glad_capture::value_GL_MAX_TESS_PATCH_COMPONENTS;
inline constexpr auto GL_MAX_TEXTURE_BUFFER_SIZE = mwrap_glad_capture::value_GL_MAX_TEXTURE_BUFFER_SIZE;
inline constexpr auto GL_MAX_TEXTURE_IMAGE_UNITS = mwrap_glad_capture::value_GL_MAX_TEXTURE_IMAGE_UNITS;
inline constexpr auto GL_MAX_TEXTURE_LOD_BIAS = mwrap_glad_capture::value_GL_MAX_TEXTURE_LOD_BIAS;
inline constexpr auto GL_MAX_TEXTURE_SIZE = mwrap_glad_capture::value_GL_MAX_TEXTURE_SIZE;
inline constexpr auto GL_MAX_TRANSFORM_FEEDBACK_BUFFERS = mwrap_glad_capture::value_GL_MAX_TRANSFORM_FEEDBACK_BUFFERS;
inline constexpr auto GL_MAX_TRANSFORM_FEEDBACK_INTERLEAVED_COMPONENTS = mwrap_glad_capture::value_GL_MAX_TRANSFORM_FEEDBACK_INTERLEAVED_COMPONENTS;
inline constexpr auto GL_MAX_TRANSFORM_FEEDBACK_SEPARATE_ATTRIBS = mwrap_glad_capture::value_GL_MAX_TRANSFORM_FEEDBACK_SEPARATE_ATTRIBS;
inline constexpr auto GL_MAX_TRANSFORM_FEEDBACK_SEPARATE_COMPONENTS = mwrap_glad_capture::value_GL_MAX_TRANSFORM_FEEDBACK_SEPARATE_COMPONENTS;
inline constexpr auto GL_MAX_UNIFORM_BLOCK_SIZE = mwrap_glad_capture::value_GL_MAX_UNIFORM_BLOCK_SIZE;
inline constexpr auto GL_MAX_UNIFORM_BUFFER_BINDINGS = mwrap_glad_capture::value_GL_MAX_UNIFORM_BUFFER_BINDINGS;
inline constexpr auto GL_MAX_VARYING_COMPONENTS = mwrap_glad_capture::value_GL_MAX_VARYING_COMPONENTS;
inline constexpr auto GL_MAX_VARYING_FLOATS = mwrap_glad_capture::value_GL_MAX_VARYING_FLOATS;
inline constexpr auto GL_MAX_VARYING_VECTORS = mwrap_glad_capture::value_GL_MAX_VARYING_VECTORS;
inline constexpr auto GL_MAX_VERTEX_ATTRIBS = mwrap_glad_capture::value_GL_MAX_VERTEX_ATTRIBS;
inline constexpr auto GL_MAX_VERTEX_OUTPUT_COMPONENTS = mwrap_glad_capture::value_GL_MAX_VERTEX_OUTPUT_COMPONENTS;
inline constexpr auto GL_MAX_VERTEX_STREAMS = mwrap_glad_capture::value_GL_MAX_VERTEX_STREAMS;
inline constexpr auto GL_MAX_VERTEX_TEXTURE_IMAGE_UNITS = mwrap_glad_capture::value_GL_MAX_VERTEX_TEXTURE_IMAGE_UNITS;
inline constexpr auto GL_MAX_VERTEX_UNIFORM_BLOCKS = mwrap_glad_capture::value_GL_MAX_VERTEX_UNIFORM_BLOCKS;
inline constexpr auto GL_MAX_VERTEX_UNIFORM_COMPONENTS = mwrap_glad_capture::value_GL_MAX_VERTEX_UNIFORM_COMPONENTS;
inline constexpr auto GL_MAX_VERTEX_UNIFORM_VECTORS = mwrap_glad_capture::value_GL_MAX_VERTEX_UNIFORM_VECTORS;
inline constexpr auto GL_MAX_VIEWPORTS = mwrap_glad_capture::value_GL_MAX_VIEWPORTS;
inline constexpr auto GL_MAX_VIEWPORT_DIMS = mwrap_glad_capture::value_GL_MAX_VIEWPORT_DIMS;
inline constexpr auto GL_MEDIUM_FLOAT = mwrap_glad_capture::value_GL_MEDIUM_FLOAT;
inline constexpr auto GL_MEDIUM_INT = mwrap_glad_capture::value_GL_MEDIUM_INT;
inline constexpr auto GL_MIN = mwrap_glad_capture::value_GL_MIN;
inline constexpr auto GL_MINOR_VERSION = mwrap_glad_capture::value_GL_MINOR_VERSION;
inline constexpr auto GL_MIN_FRAGMENT_INTERPOLATION_OFFSET = mwrap_glad_capture::value_GL_MIN_FRAGMENT_INTERPOLATION_OFFSET;
inline constexpr auto GL_MIN_PROGRAM_TEXEL_OFFSET = mwrap_glad_capture::value_GL_MIN_PROGRAM_TEXEL_OFFSET;
inline constexpr auto GL_MIN_PROGRAM_TEXTURE_GATHER_OFFSET = mwrap_glad_capture::value_GL_MIN_PROGRAM_TEXTURE_GATHER_OFFSET;
inline constexpr auto GL_MIN_SAMPLE_SHADING_VALUE = mwrap_glad_capture::value_GL_MIN_SAMPLE_SHADING_VALUE;
inline constexpr auto GL_MIRRORED_REPEAT = mwrap_glad_capture::value_GL_MIRRORED_REPEAT;
inline constexpr auto GL_MULTISAMPLE = mwrap_glad_capture::value_GL_MULTISAMPLE;
inline constexpr auto GL_NAND = mwrap_glad_capture::value_GL_NAND;
inline constexpr auto GL_NEAREST = mwrap_glad_capture::value_GL_NEAREST;
inline constexpr auto GL_NEAREST_MIPMAP_LINEAR = mwrap_glad_capture::value_GL_NEAREST_MIPMAP_LINEAR;
inline constexpr auto GL_NEAREST_MIPMAP_NEAREST = mwrap_glad_capture::value_GL_NEAREST_MIPMAP_NEAREST;
inline constexpr auto GL_NEVER = mwrap_glad_capture::value_GL_NEVER;
inline constexpr auto GL_NICEST = mwrap_glad_capture::value_GL_NICEST;
inline constexpr auto GL_NONE = mwrap_glad_capture::value_GL_NONE;
inline constexpr auto GL_NOOP = mwrap_glad_capture::value_GL_NOOP;
inline constexpr auto GL_NOR = mwrap_glad_capture::value_GL_NOR;
inline constexpr auto GL_NOTEQUAL = mwrap_glad_capture::value_GL_NOTEQUAL;
inline constexpr auto GL_NO_ERROR = mwrap_glad_capture::value_GL_NO_ERROR;
inline constexpr auto GL_NUM_COMPATIBLE_SUBROUTINES = mwrap_glad_capture::value_GL_NUM_COMPATIBLE_SUBROUTINES;
inline constexpr auto GL_NUM_COMPRESSED_TEXTURE_FORMATS = mwrap_glad_capture::value_GL_NUM_COMPRESSED_TEXTURE_FORMATS;
inline constexpr auto GL_NUM_EXTENSIONS = mwrap_glad_capture::value_GL_NUM_EXTENSIONS;
inline constexpr auto GL_NUM_PROGRAM_BINARY_FORMATS = mwrap_glad_capture::value_GL_NUM_PROGRAM_BINARY_FORMATS;
inline constexpr auto GL_NUM_SHADER_BINARY_FORMATS = mwrap_glad_capture::value_GL_NUM_SHADER_BINARY_FORMATS;
inline constexpr auto GL_OBJECT_TYPE = mwrap_glad_capture::value_GL_OBJECT_TYPE;
inline constexpr auto GL_ONE = mwrap_glad_capture::value_GL_ONE;
inline constexpr auto GL_ONE_MINUS_CONSTANT_ALPHA = mwrap_glad_capture::value_GL_ONE_MINUS_CONSTANT_ALPHA;
inline constexpr auto GL_ONE_MINUS_CONSTANT_COLOR = mwrap_glad_capture::value_GL_ONE_MINUS_CONSTANT_COLOR;
inline constexpr auto GL_ONE_MINUS_DST_ALPHA = mwrap_glad_capture::value_GL_ONE_MINUS_DST_ALPHA;
inline constexpr auto GL_ONE_MINUS_DST_COLOR = mwrap_glad_capture::value_GL_ONE_MINUS_DST_COLOR;
inline constexpr auto GL_ONE_MINUS_SRC1_ALPHA = mwrap_glad_capture::value_GL_ONE_MINUS_SRC1_ALPHA;
inline constexpr auto GL_ONE_MINUS_SRC1_COLOR = mwrap_glad_capture::value_GL_ONE_MINUS_SRC1_COLOR;
inline constexpr auto GL_ONE_MINUS_SRC_ALPHA = mwrap_glad_capture::value_GL_ONE_MINUS_SRC_ALPHA;
inline constexpr auto GL_ONE_MINUS_SRC_COLOR = mwrap_glad_capture::value_GL_ONE_MINUS_SRC_COLOR;
inline constexpr auto GL_OR = mwrap_glad_capture::value_GL_OR;
inline constexpr auto GL_OR_INVERTED = mwrap_glad_capture::value_GL_OR_INVERTED;
inline constexpr auto GL_OR_REVERSE = mwrap_glad_capture::value_GL_OR_REVERSE;
inline constexpr auto GL_OUT_OF_MEMORY = mwrap_glad_capture::value_GL_OUT_OF_MEMORY;
inline constexpr auto GL_PACK_ALIGNMENT = mwrap_glad_capture::value_GL_PACK_ALIGNMENT;
inline constexpr auto GL_PACK_IMAGE_HEIGHT = mwrap_glad_capture::value_GL_PACK_IMAGE_HEIGHT;
inline constexpr auto GL_PACK_LSB_FIRST = mwrap_glad_capture::value_GL_PACK_LSB_FIRST;
inline constexpr auto GL_PACK_ROW_LENGTH = mwrap_glad_capture::value_GL_PACK_ROW_LENGTH;
inline constexpr auto GL_PACK_SKIP_IMAGES = mwrap_glad_capture::value_GL_PACK_SKIP_IMAGES;
inline constexpr auto GL_PACK_SKIP_PIXELS = mwrap_glad_capture::value_GL_PACK_SKIP_PIXELS;
inline constexpr auto GL_PACK_SKIP_ROWS = mwrap_glad_capture::value_GL_PACK_SKIP_ROWS;
inline constexpr auto GL_PACK_SWAP_BYTES = mwrap_glad_capture::value_GL_PACK_SWAP_BYTES;
inline constexpr auto GL_PATCHES = mwrap_glad_capture::value_GL_PATCHES;
inline constexpr auto GL_PATCH_DEFAULT_INNER_LEVEL = mwrap_glad_capture::value_GL_PATCH_DEFAULT_INNER_LEVEL;
inline constexpr auto GL_PATCH_DEFAULT_OUTER_LEVEL = mwrap_glad_capture::value_GL_PATCH_DEFAULT_OUTER_LEVEL;
inline constexpr auto GL_PATCH_VERTICES = mwrap_glad_capture::value_GL_PATCH_VERTICES;
inline constexpr auto GL_PIXEL_PACK_BUFFER = mwrap_glad_capture::value_GL_PIXEL_PACK_BUFFER;
inline constexpr auto GL_PIXEL_PACK_BUFFER_BINDING = mwrap_glad_capture::value_GL_PIXEL_PACK_BUFFER_BINDING;
inline constexpr auto GL_PIXEL_UNPACK_BUFFER = mwrap_glad_capture::value_GL_PIXEL_UNPACK_BUFFER;
inline constexpr auto GL_PIXEL_UNPACK_BUFFER_BINDING = mwrap_glad_capture::value_GL_PIXEL_UNPACK_BUFFER_BINDING;
inline constexpr auto GL_POINT = mwrap_glad_capture::value_GL_POINT;
inline constexpr auto GL_POINTS = mwrap_glad_capture::value_GL_POINTS;
inline constexpr auto GL_POINT_FADE_THRESHOLD_SIZE = mwrap_glad_capture::value_GL_POINT_FADE_THRESHOLD_SIZE;
inline constexpr auto GL_POINT_SIZE = mwrap_glad_capture::value_GL_POINT_SIZE;
inline constexpr auto GL_POINT_SIZE_GRANULARITY = mwrap_glad_capture::value_GL_POINT_SIZE_GRANULARITY;
inline constexpr auto GL_POINT_SIZE_RANGE = mwrap_glad_capture::value_GL_POINT_SIZE_RANGE;
inline constexpr auto GL_POINT_SPRITE_COORD_ORIGIN = mwrap_glad_capture::value_GL_POINT_SPRITE_COORD_ORIGIN;
inline constexpr auto GL_POLYGON_MODE = mwrap_glad_capture::value_GL_POLYGON_MODE;
inline constexpr auto GL_POLYGON_OFFSET_FACTOR = mwrap_glad_capture::value_GL_POLYGON_OFFSET_FACTOR;
inline constexpr auto GL_POLYGON_OFFSET_FILL = mwrap_glad_capture::value_GL_POLYGON_OFFSET_FILL;
inline constexpr auto GL_POLYGON_OFFSET_LINE = mwrap_glad_capture::value_GL_POLYGON_OFFSET_LINE;
inline constexpr auto GL_POLYGON_OFFSET_POINT = mwrap_glad_capture::value_GL_POLYGON_OFFSET_POINT;
inline constexpr auto GL_POLYGON_OFFSET_UNITS = mwrap_glad_capture::value_GL_POLYGON_OFFSET_UNITS;
inline constexpr auto GL_POLYGON_SMOOTH = mwrap_glad_capture::value_GL_POLYGON_SMOOTH;
inline constexpr auto GL_POLYGON_SMOOTH_HINT = mwrap_glad_capture::value_GL_POLYGON_SMOOTH_HINT;
inline constexpr auto GL_PRIMITIVES_GENERATED = mwrap_glad_capture::value_GL_PRIMITIVES_GENERATED;
inline constexpr auto GL_PRIMITIVE_RESTART = mwrap_glad_capture::value_GL_PRIMITIVE_RESTART;
inline constexpr auto GL_PRIMITIVE_RESTART_INDEX = mwrap_glad_capture::value_GL_PRIMITIVE_RESTART_INDEX;
inline constexpr auto GL_PROGRAM_BINARY_FORMATS = mwrap_glad_capture::value_GL_PROGRAM_BINARY_FORMATS;
inline constexpr auto GL_PROGRAM_BINARY_LENGTH = mwrap_glad_capture::value_GL_PROGRAM_BINARY_LENGTH;
inline constexpr auto GL_PROGRAM_BINARY_RETRIEVABLE_HINT = mwrap_glad_capture::value_GL_PROGRAM_BINARY_RETRIEVABLE_HINT;
inline constexpr auto GL_PROGRAM_PIPELINE_BINDING = mwrap_glad_capture::value_GL_PROGRAM_PIPELINE_BINDING;
inline constexpr auto GL_PROGRAM_POINT_SIZE = mwrap_glad_capture::value_GL_PROGRAM_POINT_SIZE;
inline constexpr auto GL_PROGRAM_SEPARABLE = mwrap_glad_capture::value_GL_PROGRAM_SEPARABLE;
inline constexpr auto GL_PROVOKING_VERTEX = mwrap_glad_capture::value_GL_PROVOKING_VERTEX;
inline constexpr auto GL_PROXY_TEXTURE_1D = mwrap_glad_capture::value_GL_PROXY_TEXTURE_1D;
inline constexpr auto GL_PROXY_TEXTURE_1D_ARRAY = mwrap_glad_capture::value_GL_PROXY_TEXTURE_1D_ARRAY;
inline constexpr auto GL_PROXY_TEXTURE_2D = mwrap_glad_capture::value_GL_PROXY_TEXTURE_2D;
inline constexpr auto GL_PROXY_TEXTURE_2D_ARRAY = mwrap_glad_capture::value_GL_PROXY_TEXTURE_2D_ARRAY;
inline constexpr auto GL_PROXY_TEXTURE_2D_MULTISAMPLE = mwrap_glad_capture::value_GL_PROXY_TEXTURE_2D_MULTISAMPLE;
inline constexpr auto GL_PROXY_TEXTURE_2D_MULTISAMPLE_ARRAY = mwrap_glad_capture::value_GL_PROXY_TEXTURE_2D_MULTISAMPLE_ARRAY;
inline constexpr auto GL_PROXY_TEXTURE_3D = mwrap_glad_capture::value_GL_PROXY_TEXTURE_3D;
inline constexpr auto GL_PROXY_TEXTURE_CUBE_MAP = mwrap_glad_capture::value_GL_PROXY_TEXTURE_CUBE_MAP;
inline constexpr auto GL_PROXY_TEXTURE_CUBE_MAP_ARRAY = mwrap_glad_capture::value_GL_PROXY_TEXTURE_CUBE_MAP_ARRAY;
inline constexpr auto GL_PROXY_TEXTURE_RECTANGLE = mwrap_glad_capture::value_GL_PROXY_TEXTURE_RECTANGLE;
inline constexpr auto GL_QUADS = mwrap_glad_capture::value_GL_QUADS;
inline constexpr auto GL_QUADS_FOLLOW_PROVOKING_VERTEX_CONVENTION = mwrap_glad_capture::value_GL_QUADS_FOLLOW_PROVOKING_VERTEX_CONVENTION;
inline constexpr auto GL_QUERY_BY_REGION_NO_WAIT = mwrap_glad_capture::value_GL_QUERY_BY_REGION_NO_WAIT;
inline constexpr auto GL_QUERY_BY_REGION_WAIT = mwrap_glad_capture::value_GL_QUERY_BY_REGION_WAIT;
inline constexpr auto GL_QUERY_COUNTER_BITS = mwrap_glad_capture::value_GL_QUERY_COUNTER_BITS;
inline constexpr auto GL_QUERY_NO_WAIT = mwrap_glad_capture::value_GL_QUERY_NO_WAIT;
inline constexpr auto GL_QUERY_RESULT = mwrap_glad_capture::value_GL_QUERY_RESULT;
inline constexpr auto GL_QUERY_RESULT_AVAILABLE = mwrap_glad_capture::value_GL_QUERY_RESULT_AVAILABLE;
inline constexpr auto GL_QUERY_WAIT = mwrap_glad_capture::value_GL_QUERY_WAIT;
inline constexpr auto GL_R11F_G11F_B10F = mwrap_glad_capture::value_GL_R11F_G11F_B10F;
inline constexpr auto GL_R16 = mwrap_glad_capture::value_GL_R16;
inline constexpr auto GL_R16F = mwrap_glad_capture::value_GL_R16F;
inline constexpr auto GL_R16I = mwrap_glad_capture::value_GL_R16I;
inline constexpr auto GL_R16UI = mwrap_glad_capture::value_GL_R16UI;
inline constexpr auto GL_R16_SNORM = mwrap_glad_capture::value_GL_R16_SNORM;
inline constexpr auto GL_R32F = mwrap_glad_capture::value_GL_R32F;
inline constexpr auto GL_R32I = mwrap_glad_capture::value_GL_R32I;
inline constexpr auto GL_R32UI = mwrap_glad_capture::value_GL_R32UI;
inline constexpr auto GL_R3_G3_B2 = mwrap_glad_capture::value_GL_R3_G3_B2;
inline constexpr auto GL_R8 = mwrap_glad_capture::value_GL_R8;
inline constexpr auto GL_R8I = mwrap_glad_capture::value_GL_R8I;
inline constexpr auto GL_R8UI = mwrap_glad_capture::value_GL_R8UI;
inline constexpr auto GL_R8_SNORM = mwrap_glad_capture::value_GL_R8_SNORM;
inline constexpr auto GL_RASTERIZER_DISCARD = mwrap_glad_capture::value_GL_RASTERIZER_DISCARD;
inline constexpr auto GL_READ_BUFFER = mwrap_glad_capture::value_GL_READ_BUFFER;
inline constexpr auto GL_READ_FRAMEBUFFER = mwrap_glad_capture::value_GL_READ_FRAMEBUFFER;
inline constexpr auto GL_READ_FRAMEBUFFER_BINDING = mwrap_glad_capture::value_GL_READ_FRAMEBUFFER_BINDING;
inline constexpr auto GL_READ_ONLY = mwrap_glad_capture::value_GL_READ_ONLY;
inline constexpr auto GL_READ_WRITE = mwrap_glad_capture::value_GL_READ_WRITE;
inline constexpr auto GL_RED = mwrap_glad_capture::value_GL_RED;
inline constexpr auto GL_RED_INTEGER = mwrap_glad_capture::value_GL_RED_INTEGER;
inline constexpr auto GL_RENDERBUFFER = mwrap_glad_capture::value_GL_RENDERBUFFER;
inline constexpr auto GL_RENDERBUFFER_ALPHA_SIZE = mwrap_glad_capture::value_GL_RENDERBUFFER_ALPHA_SIZE;
inline constexpr auto GL_RENDERBUFFER_BINDING = mwrap_glad_capture::value_GL_RENDERBUFFER_BINDING;
inline constexpr auto GL_RENDERBUFFER_BLUE_SIZE = mwrap_glad_capture::value_GL_RENDERBUFFER_BLUE_SIZE;
inline constexpr auto GL_RENDERBUFFER_DEPTH_SIZE = mwrap_glad_capture::value_GL_RENDERBUFFER_DEPTH_SIZE;
inline constexpr auto GL_RENDERBUFFER_GREEN_SIZE = mwrap_glad_capture::value_GL_RENDERBUFFER_GREEN_SIZE;
inline constexpr auto GL_RENDERBUFFER_HEIGHT = mwrap_glad_capture::value_GL_RENDERBUFFER_HEIGHT;
inline constexpr auto GL_RENDERBUFFER_INTERNAL_FORMAT = mwrap_glad_capture::value_GL_RENDERBUFFER_INTERNAL_FORMAT;
inline constexpr auto GL_RENDERBUFFER_RED_SIZE = mwrap_glad_capture::value_GL_RENDERBUFFER_RED_SIZE;
inline constexpr auto GL_RENDERBUFFER_SAMPLES = mwrap_glad_capture::value_GL_RENDERBUFFER_SAMPLES;
inline constexpr auto GL_RENDERBUFFER_STENCIL_SIZE = mwrap_glad_capture::value_GL_RENDERBUFFER_STENCIL_SIZE;
inline constexpr auto GL_RENDERBUFFER_WIDTH = mwrap_glad_capture::value_GL_RENDERBUFFER_WIDTH;
inline constexpr auto GL_RENDERER = mwrap_glad_capture::value_GL_RENDERER;
inline constexpr auto GL_REPEAT = mwrap_glad_capture::value_GL_REPEAT;
inline constexpr auto GL_REPLACE = mwrap_glad_capture::value_GL_REPLACE;
inline constexpr auto GL_RG = mwrap_glad_capture::value_GL_RG;
inline constexpr auto GL_RG16 = mwrap_glad_capture::value_GL_RG16;
inline constexpr auto GL_RG16F = mwrap_glad_capture::value_GL_RG16F;
inline constexpr auto GL_RG16I = mwrap_glad_capture::value_GL_RG16I;
inline constexpr auto GL_RG16UI = mwrap_glad_capture::value_GL_RG16UI;
inline constexpr auto GL_RG16_SNORM = mwrap_glad_capture::value_GL_RG16_SNORM;
inline constexpr auto GL_RG32F = mwrap_glad_capture::value_GL_RG32F;
inline constexpr auto GL_RG32I = mwrap_glad_capture::value_GL_RG32I;
inline constexpr auto GL_RG32UI = mwrap_glad_capture::value_GL_RG32UI;
inline constexpr auto GL_RG8 = mwrap_glad_capture::value_GL_RG8;
inline constexpr auto GL_RG8I = mwrap_glad_capture::value_GL_RG8I;
inline constexpr auto GL_RG8UI = mwrap_glad_capture::value_GL_RG8UI;
inline constexpr auto GL_RG8_SNORM = mwrap_glad_capture::value_GL_RG8_SNORM;
inline constexpr auto GL_RGB = mwrap_glad_capture::value_GL_RGB;
inline constexpr auto GL_RGB10 = mwrap_glad_capture::value_GL_RGB10;
inline constexpr auto GL_RGB10_A2 = mwrap_glad_capture::value_GL_RGB10_A2;
inline constexpr auto GL_RGB10_A2UI = mwrap_glad_capture::value_GL_RGB10_A2UI;
inline constexpr auto GL_RGB12 = mwrap_glad_capture::value_GL_RGB12;
inline constexpr auto GL_RGB16 = mwrap_glad_capture::value_GL_RGB16;
inline constexpr auto GL_RGB16F = mwrap_glad_capture::value_GL_RGB16F;
inline constexpr auto GL_RGB16I = mwrap_glad_capture::value_GL_RGB16I;
inline constexpr auto GL_RGB16UI = mwrap_glad_capture::value_GL_RGB16UI;
inline constexpr auto GL_RGB16_SNORM = mwrap_glad_capture::value_GL_RGB16_SNORM;
inline constexpr auto GL_RGB32F = mwrap_glad_capture::value_GL_RGB32F;
inline constexpr auto GL_RGB32I = mwrap_glad_capture::value_GL_RGB32I;
inline constexpr auto GL_RGB32UI = mwrap_glad_capture::value_GL_RGB32UI;
inline constexpr auto GL_RGB4 = mwrap_glad_capture::value_GL_RGB4;
inline constexpr auto GL_RGB5 = mwrap_glad_capture::value_GL_RGB5;
inline constexpr auto GL_RGB565 = mwrap_glad_capture::value_GL_RGB565;
inline constexpr auto GL_RGB5_A1 = mwrap_glad_capture::value_GL_RGB5_A1;
inline constexpr auto GL_RGB8 = mwrap_glad_capture::value_GL_RGB8;
inline constexpr auto GL_RGB8I = mwrap_glad_capture::value_GL_RGB8I;
inline constexpr auto GL_RGB8UI = mwrap_glad_capture::value_GL_RGB8UI;
inline constexpr auto GL_RGB8_SNORM = mwrap_glad_capture::value_GL_RGB8_SNORM;
inline constexpr auto GL_RGB9_E5 = mwrap_glad_capture::value_GL_RGB9_E5;
inline constexpr auto GL_RGBA = mwrap_glad_capture::value_GL_RGBA;
inline constexpr auto GL_RGBA12 = mwrap_glad_capture::value_GL_RGBA12;
inline constexpr auto GL_RGBA16 = mwrap_glad_capture::value_GL_RGBA16;
inline constexpr auto GL_RGBA16F = mwrap_glad_capture::value_GL_RGBA16F;
inline constexpr auto GL_RGBA16I = mwrap_glad_capture::value_GL_RGBA16I;
inline constexpr auto GL_RGBA16UI = mwrap_glad_capture::value_GL_RGBA16UI;
inline constexpr auto GL_RGBA16_SNORM = mwrap_glad_capture::value_GL_RGBA16_SNORM;
inline constexpr auto GL_RGBA2 = mwrap_glad_capture::value_GL_RGBA2;
inline constexpr auto GL_RGBA32F = mwrap_glad_capture::value_GL_RGBA32F;
inline constexpr auto GL_RGBA32I = mwrap_glad_capture::value_GL_RGBA32I;
inline constexpr auto GL_RGBA32UI = mwrap_glad_capture::value_GL_RGBA32UI;
inline constexpr auto GL_RGBA4 = mwrap_glad_capture::value_GL_RGBA4;
inline constexpr auto GL_RGBA8 = mwrap_glad_capture::value_GL_RGBA8;
inline constexpr auto GL_RGBA8I = mwrap_glad_capture::value_GL_RGBA8I;
inline constexpr auto GL_RGBA8UI = mwrap_glad_capture::value_GL_RGBA8UI;
inline constexpr auto GL_RGBA8_SNORM = mwrap_glad_capture::value_GL_RGBA8_SNORM;
inline constexpr auto GL_RGBA_INTEGER = mwrap_glad_capture::value_GL_RGBA_INTEGER;
inline constexpr auto GL_RGB_INTEGER = mwrap_glad_capture::value_GL_RGB_INTEGER;
inline constexpr auto GL_RG_INTEGER = mwrap_glad_capture::value_GL_RG_INTEGER;
inline constexpr auto GL_RIGHT = mwrap_glad_capture::value_GL_RIGHT;
inline constexpr auto GL_SAMPLER_1D = mwrap_glad_capture::value_GL_SAMPLER_1D;
inline constexpr auto GL_SAMPLER_1D_ARRAY = mwrap_glad_capture::value_GL_SAMPLER_1D_ARRAY;
inline constexpr auto GL_SAMPLER_1D_ARRAY_SHADOW = mwrap_glad_capture::value_GL_SAMPLER_1D_ARRAY_SHADOW;
inline constexpr auto GL_SAMPLER_1D_SHADOW = mwrap_glad_capture::value_GL_SAMPLER_1D_SHADOW;
inline constexpr auto GL_SAMPLER_2D = mwrap_glad_capture::value_GL_SAMPLER_2D;
inline constexpr auto GL_SAMPLER_2D_ARRAY = mwrap_glad_capture::value_GL_SAMPLER_2D_ARRAY;
inline constexpr auto GL_SAMPLER_2D_ARRAY_SHADOW = mwrap_glad_capture::value_GL_SAMPLER_2D_ARRAY_SHADOW;
inline constexpr auto GL_SAMPLER_2D_MULTISAMPLE = mwrap_glad_capture::value_GL_SAMPLER_2D_MULTISAMPLE;
inline constexpr auto GL_SAMPLER_2D_MULTISAMPLE_ARRAY = mwrap_glad_capture::value_GL_SAMPLER_2D_MULTISAMPLE_ARRAY;
inline constexpr auto GL_SAMPLER_2D_RECT = mwrap_glad_capture::value_GL_SAMPLER_2D_RECT;
inline constexpr auto GL_SAMPLER_2D_RECT_SHADOW = mwrap_glad_capture::value_GL_SAMPLER_2D_RECT_SHADOW;
inline constexpr auto GL_SAMPLER_2D_SHADOW = mwrap_glad_capture::value_GL_SAMPLER_2D_SHADOW;
inline constexpr auto GL_SAMPLER_3D = mwrap_glad_capture::value_GL_SAMPLER_3D;
inline constexpr auto GL_SAMPLER_BINDING = mwrap_glad_capture::value_GL_SAMPLER_BINDING;
inline constexpr auto GL_SAMPLER_BUFFER = mwrap_glad_capture::value_GL_SAMPLER_BUFFER;
inline constexpr auto GL_SAMPLER_CUBE = mwrap_glad_capture::value_GL_SAMPLER_CUBE;
inline constexpr auto GL_SAMPLER_CUBE_MAP_ARRAY = mwrap_glad_capture::value_GL_SAMPLER_CUBE_MAP_ARRAY;
inline constexpr auto GL_SAMPLER_CUBE_MAP_ARRAY_SHADOW = mwrap_glad_capture::value_GL_SAMPLER_CUBE_MAP_ARRAY_SHADOW;
inline constexpr auto GL_SAMPLER_CUBE_SHADOW = mwrap_glad_capture::value_GL_SAMPLER_CUBE_SHADOW;
inline constexpr auto GL_SAMPLES = mwrap_glad_capture::value_GL_SAMPLES;
inline constexpr auto GL_SAMPLES_PASSED = mwrap_glad_capture::value_GL_SAMPLES_PASSED;
inline constexpr auto GL_SAMPLE_ALPHA_TO_COVERAGE = mwrap_glad_capture::value_GL_SAMPLE_ALPHA_TO_COVERAGE;
inline constexpr auto GL_SAMPLE_ALPHA_TO_ONE = mwrap_glad_capture::value_GL_SAMPLE_ALPHA_TO_ONE;
inline constexpr auto GL_SAMPLE_BUFFERS = mwrap_glad_capture::value_GL_SAMPLE_BUFFERS;
inline constexpr auto GL_SAMPLE_COVERAGE = mwrap_glad_capture::value_GL_SAMPLE_COVERAGE;
inline constexpr auto GL_SAMPLE_COVERAGE_INVERT = mwrap_glad_capture::value_GL_SAMPLE_COVERAGE_INVERT;
inline constexpr auto GL_SAMPLE_COVERAGE_VALUE = mwrap_glad_capture::value_GL_SAMPLE_COVERAGE_VALUE;
inline constexpr auto GL_SAMPLE_MASK = mwrap_glad_capture::value_GL_SAMPLE_MASK;
inline constexpr auto GL_SAMPLE_MASK_VALUE = mwrap_glad_capture::value_GL_SAMPLE_MASK_VALUE;
inline constexpr auto GL_SAMPLE_POSITION = mwrap_glad_capture::value_GL_SAMPLE_POSITION;
inline constexpr auto GL_SAMPLE_SHADING = mwrap_glad_capture::value_GL_SAMPLE_SHADING;
inline constexpr auto GL_SCISSOR_BOX = mwrap_glad_capture::value_GL_SCISSOR_BOX;
inline constexpr auto GL_SCISSOR_TEST = mwrap_glad_capture::value_GL_SCISSOR_TEST;
inline constexpr auto GL_SEPARATE_ATTRIBS = mwrap_glad_capture::value_GL_SEPARATE_ATTRIBS;
inline constexpr auto GL_SET = mwrap_glad_capture::value_GL_SET;
inline constexpr auto GL_SHADER_BINARY_FORMATS = mwrap_glad_capture::value_GL_SHADER_BINARY_FORMATS;
inline constexpr auto GL_SHADER_COMPILER = mwrap_glad_capture::value_GL_SHADER_COMPILER;
inline constexpr auto GL_SHADER_SOURCE_LENGTH = mwrap_glad_capture::value_GL_SHADER_SOURCE_LENGTH;
inline constexpr auto GL_SHADER_TYPE = mwrap_glad_capture::value_GL_SHADER_TYPE;
inline constexpr auto GL_SHADING_LANGUAGE_VERSION = mwrap_glad_capture::value_GL_SHADING_LANGUAGE_VERSION;
inline constexpr auto GL_SHORT = mwrap_glad_capture::value_GL_SHORT;
inline constexpr auto GL_SIGNALED = mwrap_glad_capture::value_GL_SIGNALED;
inline constexpr auto GL_SIGNED_NORMALIZED = mwrap_glad_capture::value_GL_SIGNED_NORMALIZED;
inline constexpr auto GL_SMOOTH_LINE_WIDTH_GRANULARITY = mwrap_glad_capture::value_GL_SMOOTH_LINE_WIDTH_GRANULARITY;
inline constexpr auto GL_SMOOTH_LINE_WIDTH_RANGE = mwrap_glad_capture::value_GL_SMOOTH_LINE_WIDTH_RANGE;
inline constexpr auto GL_SMOOTH_POINT_SIZE_GRANULARITY = mwrap_glad_capture::value_GL_SMOOTH_POINT_SIZE_GRANULARITY;
inline constexpr auto GL_SMOOTH_POINT_SIZE_RANGE = mwrap_glad_capture::value_GL_SMOOTH_POINT_SIZE_RANGE;
inline constexpr auto GL_SRC1_ALPHA = mwrap_glad_capture::value_GL_SRC1_ALPHA;
inline constexpr auto GL_SRC1_COLOR = mwrap_glad_capture::value_GL_SRC1_COLOR;
inline constexpr auto GL_SRC_ALPHA = mwrap_glad_capture::value_GL_SRC_ALPHA;
inline constexpr auto GL_SRC_ALPHA_SATURATE = mwrap_glad_capture::value_GL_SRC_ALPHA_SATURATE;
inline constexpr auto GL_SRC_COLOR = mwrap_glad_capture::value_GL_SRC_COLOR;
inline constexpr auto GL_SRGB = mwrap_glad_capture::value_GL_SRGB;
inline constexpr auto GL_SRGB8 = mwrap_glad_capture::value_GL_SRGB8;
inline constexpr auto GL_SRGB8_ALPHA8 = mwrap_glad_capture::value_GL_SRGB8_ALPHA8;
inline constexpr auto GL_SRGB_ALPHA = mwrap_glad_capture::value_GL_SRGB_ALPHA;
inline constexpr auto GL_STATIC_COPY = mwrap_glad_capture::value_GL_STATIC_COPY;
inline constexpr auto GL_STATIC_DRAW = mwrap_glad_capture::value_GL_STATIC_DRAW;
inline constexpr auto GL_STATIC_READ = mwrap_glad_capture::value_GL_STATIC_READ;
inline constexpr auto GL_STENCIL = mwrap_glad_capture::value_GL_STENCIL;
inline constexpr auto GL_STENCIL_ATTACHMENT = mwrap_glad_capture::value_GL_STENCIL_ATTACHMENT;
inline constexpr auto GL_STENCIL_BACK_FAIL = mwrap_glad_capture::value_GL_STENCIL_BACK_FAIL;
inline constexpr auto GL_STENCIL_BACK_FUNC = mwrap_glad_capture::value_GL_STENCIL_BACK_FUNC;
inline constexpr auto GL_STENCIL_BACK_PASS_DEPTH_FAIL = mwrap_glad_capture::value_GL_STENCIL_BACK_PASS_DEPTH_FAIL;
inline constexpr auto GL_STENCIL_BACK_PASS_DEPTH_PASS = mwrap_glad_capture::value_GL_STENCIL_BACK_PASS_DEPTH_PASS;
inline constexpr auto GL_STENCIL_BACK_REF = mwrap_glad_capture::value_GL_STENCIL_BACK_REF;
inline constexpr auto GL_STENCIL_BACK_VALUE_MASK = mwrap_glad_capture::value_GL_STENCIL_BACK_VALUE_MASK;
inline constexpr auto GL_STENCIL_BACK_WRITEMASK = mwrap_glad_capture::value_GL_STENCIL_BACK_WRITEMASK;
inline constexpr auto GL_STENCIL_BUFFER_BIT = mwrap_glad_capture::value_GL_STENCIL_BUFFER_BIT;
inline constexpr auto GL_STENCIL_CLEAR_VALUE = mwrap_glad_capture::value_GL_STENCIL_CLEAR_VALUE;
inline constexpr auto GL_STENCIL_FAIL = mwrap_glad_capture::value_GL_STENCIL_FAIL;
inline constexpr auto GL_STENCIL_FUNC = mwrap_glad_capture::value_GL_STENCIL_FUNC;
inline constexpr auto GL_STENCIL_INDEX = mwrap_glad_capture::value_GL_STENCIL_INDEX;
inline constexpr auto GL_STENCIL_INDEX1 = mwrap_glad_capture::value_GL_STENCIL_INDEX1;
inline constexpr auto GL_STENCIL_INDEX16 = mwrap_glad_capture::value_GL_STENCIL_INDEX16;
inline constexpr auto GL_STENCIL_INDEX4 = mwrap_glad_capture::value_GL_STENCIL_INDEX4;
inline constexpr auto GL_STENCIL_INDEX8 = mwrap_glad_capture::value_GL_STENCIL_INDEX8;
inline constexpr auto GL_STENCIL_PASS_DEPTH_FAIL = mwrap_glad_capture::value_GL_STENCIL_PASS_DEPTH_FAIL;
inline constexpr auto GL_STENCIL_PASS_DEPTH_PASS = mwrap_glad_capture::value_GL_STENCIL_PASS_DEPTH_PASS;
inline constexpr auto GL_STENCIL_REF = mwrap_glad_capture::value_GL_STENCIL_REF;
inline constexpr auto GL_STENCIL_TEST = mwrap_glad_capture::value_GL_STENCIL_TEST;
inline constexpr auto GL_STENCIL_VALUE_MASK = mwrap_glad_capture::value_GL_STENCIL_VALUE_MASK;
inline constexpr auto GL_STENCIL_WRITEMASK = mwrap_glad_capture::value_GL_STENCIL_WRITEMASK;
inline constexpr auto GL_STEREO = mwrap_glad_capture::value_GL_STEREO;
inline constexpr auto GL_STREAM_COPY = mwrap_glad_capture::value_GL_STREAM_COPY;
inline constexpr auto GL_STREAM_DRAW = mwrap_glad_capture::value_GL_STREAM_DRAW;
inline constexpr auto GL_STREAM_READ = mwrap_glad_capture::value_GL_STREAM_READ;
inline constexpr auto GL_SUBPIXEL_BITS = mwrap_glad_capture::value_GL_SUBPIXEL_BITS;
inline constexpr auto GL_SYNC_CONDITION = mwrap_glad_capture::value_GL_SYNC_CONDITION;
inline constexpr auto GL_SYNC_FENCE = mwrap_glad_capture::value_GL_SYNC_FENCE;
inline constexpr auto GL_SYNC_FLAGS = mwrap_glad_capture::value_GL_SYNC_FLAGS;
inline constexpr auto GL_SYNC_FLUSH_COMMANDS_BIT = mwrap_glad_capture::value_GL_SYNC_FLUSH_COMMANDS_BIT;
inline constexpr auto GL_SYNC_GPU_COMMANDS_COMPLETE = mwrap_glad_capture::value_GL_SYNC_GPU_COMMANDS_COMPLETE;
inline constexpr auto GL_SYNC_STATUS = mwrap_glad_capture::value_GL_SYNC_STATUS;
inline constexpr auto GL_TESS_CONTROL_OUTPUT_VERTICES = mwrap_glad_capture::value_GL_TESS_CONTROL_OUTPUT_VERTICES;
inline constexpr auto GL_TESS_CONTROL_SHADER = mwrap_glad_capture::value_GL_TESS_CONTROL_SHADER;
inline constexpr auto GL_TESS_CONTROL_SHADER_BIT = mwrap_glad_capture::value_GL_TESS_CONTROL_SHADER_BIT;
inline constexpr auto GL_TESS_EVALUATION_SHADER = mwrap_glad_capture::value_GL_TESS_EVALUATION_SHADER;
inline constexpr auto GL_TESS_EVALUATION_SHADER_BIT = mwrap_glad_capture::value_GL_TESS_EVALUATION_SHADER_BIT;
inline constexpr auto GL_TESS_GEN_MODE = mwrap_glad_capture::value_GL_TESS_GEN_MODE;
inline constexpr auto GL_TESS_GEN_POINT_MODE = mwrap_glad_capture::value_GL_TESS_GEN_POINT_MODE;
inline constexpr auto GL_TESS_GEN_SPACING = mwrap_glad_capture::value_GL_TESS_GEN_SPACING;
inline constexpr auto GL_TESS_GEN_VERTEX_ORDER = mwrap_glad_capture::value_GL_TESS_GEN_VERTEX_ORDER;
inline constexpr auto GL_TEXTURE = mwrap_glad_capture::value_GL_TEXTURE;
inline constexpr auto GL_TEXTURE0 = mwrap_glad_capture::value_GL_TEXTURE0;
inline constexpr auto GL_TEXTURE1 = mwrap_glad_capture::value_GL_TEXTURE1;
inline constexpr auto GL_TEXTURE10 = mwrap_glad_capture::value_GL_TEXTURE10;
inline constexpr auto GL_TEXTURE11 = mwrap_glad_capture::value_GL_TEXTURE11;
inline constexpr auto GL_TEXTURE12 = mwrap_glad_capture::value_GL_TEXTURE12;
inline constexpr auto GL_TEXTURE13 = mwrap_glad_capture::value_GL_TEXTURE13;
inline constexpr auto GL_TEXTURE14 = mwrap_glad_capture::value_GL_TEXTURE14;
inline constexpr auto GL_TEXTURE15 = mwrap_glad_capture::value_GL_TEXTURE15;
inline constexpr auto GL_TEXTURE16 = mwrap_glad_capture::value_GL_TEXTURE16;
inline constexpr auto GL_TEXTURE17 = mwrap_glad_capture::value_GL_TEXTURE17;
inline constexpr auto GL_TEXTURE18 = mwrap_glad_capture::value_GL_TEXTURE18;
inline constexpr auto GL_TEXTURE19 = mwrap_glad_capture::value_GL_TEXTURE19;
inline constexpr auto GL_TEXTURE2 = mwrap_glad_capture::value_GL_TEXTURE2;
inline constexpr auto GL_TEXTURE20 = mwrap_glad_capture::value_GL_TEXTURE20;
inline constexpr auto GL_TEXTURE21 = mwrap_glad_capture::value_GL_TEXTURE21;
inline constexpr auto GL_TEXTURE22 = mwrap_glad_capture::value_GL_TEXTURE22;
inline constexpr auto GL_TEXTURE23 = mwrap_glad_capture::value_GL_TEXTURE23;
inline constexpr auto GL_TEXTURE24 = mwrap_glad_capture::value_GL_TEXTURE24;
inline constexpr auto GL_TEXTURE25 = mwrap_glad_capture::value_GL_TEXTURE25;
inline constexpr auto GL_TEXTURE26 = mwrap_glad_capture::value_GL_TEXTURE26;
inline constexpr auto GL_TEXTURE27 = mwrap_glad_capture::value_GL_TEXTURE27;
inline constexpr auto GL_TEXTURE28 = mwrap_glad_capture::value_GL_TEXTURE28;
inline constexpr auto GL_TEXTURE29 = mwrap_glad_capture::value_GL_TEXTURE29;
inline constexpr auto GL_TEXTURE3 = mwrap_glad_capture::value_GL_TEXTURE3;
inline constexpr auto GL_TEXTURE30 = mwrap_glad_capture::value_GL_TEXTURE30;
inline constexpr auto GL_TEXTURE31 = mwrap_glad_capture::value_GL_TEXTURE31;
inline constexpr auto GL_TEXTURE4 = mwrap_glad_capture::value_GL_TEXTURE4;
inline constexpr auto GL_TEXTURE5 = mwrap_glad_capture::value_GL_TEXTURE5;
inline constexpr auto GL_TEXTURE6 = mwrap_glad_capture::value_GL_TEXTURE6;
inline constexpr auto GL_TEXTURE7 = mwrap_glad_capture::value_GL_TEXTURE7;
inline constexpr auto GL_TEXTURE8 = mwrap_glad_capture::value_GL_TEXTURE8;
inline constexpr auto GL_TEXTURE9 = mwrap_glad_capture::value_GL_TEXTURE9;
inline constexpr auto GL_TEXTURE_1D = mwrap_glad_capture::value_GL_TEXTURE_1D;
inline constexpr auto GL_TEXTURE_1D_ARRAY = mwrap_glad_capture::value_GL_TEXTURE_1D_ARRAY;
inline constexpr auto GL_TEXTURE_2D = mwrap_glad_capture::value_GL_TEXTURE_2D;
inline constexpr auto GL_TEXTURE_2D_ARRAY = mwrap_glad_capture::value_GL_TEXTURE_2D_ARRAY;
inline constexpr auto GL_TEXTURE_2D_MULTISAMPLE = mwrap_glad_capture::value_GL_TEXTURE_2D_MULTISAMPLE;
inline constexpr auto GL_TEXTURE_2D_MULTISAMPLE_ARRAY = mwrap_glad_capture::value_GL_TEXTURE_2D_MULTISAMPLE_ARRAY;
inline constexpr auto GL_TEXTURE_3D = mwrap_glad_capture::value_GL_TEXTURE_3D;
inline constexpr auto GL_TEXTURE_ALPHA_SIZE = mwrap_glad_capture::value_GL_TEXTURE_ALPHA_SIZE;
inline constexpr auto GL_TEXTURE_ALPHA_TYPE = mwrap_glad_capture::value_GL_TEXTURE_ALPHA_TYPE;
inline constexpr auto GL_TEXTURE_BASE_LEVEL = mwrap_glad_capture::value_GL_TEXTURE_BASE_LEVEL;
inline constexpr auto GL_TEXTURE_BINDING_1D = mwrap_glad_capture::value_GL_TEXTURE_BINDING_1D;
inline constexpr auto GL_TEXTURE_BINDING_1D_ARRAY = mwrap_glad_capture::value_GL_TEXTURE_BINDING_1D_ARRAY;
inline constexpr auto GL_TEXTURE_BINDING_2D = mwrap_glad_capture::value_GL_TEXTURE_BINDING_2D;
inline constexpr auto GL_TEXTURE_BINDING_2D_ARRAY = mwrap_glad_capture::value_GL_TEXTURE_BINDING_2D_ARRAY;
inline constexpr auto GL_TEXTURE_BINDING_2D_MULTISAMPLE = mwrap_glad_capture::value_GL_TEXTURE_BINDING_2D_MULTISAMPLE;
inline constexpr auto GL_TEXTURE_BINDING_2D_MULTISAMPLE_ARRAY = mwrap_glad_capture::value_GL_TEXTURE_BINDING_2D_MULTISAMPLE_ARRAY;
inline constexpr auto GL_TEXTURE_BINDING_3D = mwrap_glad_capture::value_GL_TEXTURE_BINDING_3D;
inline constexpr auto GL_TEXTURE_BINDING_BUFFER = mwrap_glad_capture::value_GL_TEXTURE_BINDING_BUFFER;
inline constexpr auto GL_TEXTURE_BINDING_CUBE_MAP = mwrap_glad_capture::value_GL_TEXTURE_BINDING_CUBE_MAP;
inline constexpr auto GL_TEXTURE_BINDING_CUBE_MAP_ARRAY = mwrap_glad_capture::value_GL_TEXTURE_BINDING_CUBE_MAP_ARRAY;
inline constexpr auto GL_TEXTURE_BINDING_RECTANGLE = mwrap_glad_capture::value_GL_TEXTURE_BINDING_RECTANGLE;
inline constexpr auto GL_TEXTURE_BLUE_SIZE = mwrap_glad_capture::value_GL_TEXTURE_BLUE_SIZE;
inline constexpr auto GL_TEXTURE_BLUE_TYPE = mwrap_glad_capture::value_GL_TEXTURE_BLUE_TYPE;
inline constexpr auto GL_TEXTURE_BORDER_COLOR = mwrap_glad_capture::value_GL_TEXTURE_BORDER_COLOR;
inline constexpr auto GL_TEXTURE_BUFFER = mwrap_glad_capture::value_GL_TEXTURE_BUFFER;
inline constexpr auto GL_TEXTURE_BUFFER_DATA_STORE_BINDING = mwrap_glad_capture::value_GL_TEXTURE_BUFFER_DATA_STORE_BINDING;
inline constexpr auto GL_TEXTURE_COMPARE_FUNC = mwrap_glad_capture::value_GL_TEXTURE_COMPARE_FUNC;
inline constexpr auto GL_TEXTURE_COMPARE_MODE = mwrap_glad_capture::value_GL_TEXTURE_COMPARE_MODE;
inline constexpr auto GL_TEXTURE_COMPRESSED = mwrap_glad_capture::value_GL_TEXTURE_COMPRESSED;
inline constexpr auto GL_TEXTURE_COMPRESSED_IMAGE_SIZE = mwrap_glad_capture::value_GL_TEXTURE_COMPRESSED_IMAGE_SIZE;
inline constexpr auto GL_TEXTURE_COMPRESSION_HINT = mwrap_glad_capture::value_GL_TEXTURE_COMPRESSION_HINT;
inline constexpr auto GL_TEXTURE_CUBE_MAP = mwrap_glad_capture::value_GL_TEXTURE_CUBE_MAP;
inline constexpr auto GL_TEXTURE_CUBE_MAP_ARRAY = mwrap_glad_capture::value_GL_TEXTURE_CUBE_MAP_ARRAY;
inline constexpr auto GL_TEXTURE_CUBE_MAP_NEGATIVE_X = mwrap_glad_capture::value_GL_TEXTURE_CUBE_MAP_NEGATIVE_X;
inline constexpr auto GL_TEXTURE_CUBE_MAP_NEGATIVE_Y = mwrap_glad_capture::value_GL_TEXTURE_CUBE_MAP_NEGATIVE_Y;
inline constexpr auto GL_TEXTURE_CUBE_MAP_NEGATIVE_Z = mwrap_glad_capture::value_GL_TEXTURE_CUBE_MAP_NEGATIVE_Z;
inline constexpr auto GL_TEXTURE_CUBE_MAP_POSITIVE_X = mwrap_glad_capture::value_GL_TEXTURE_CUBE_MAP_POSITIVE_X;
inline constexpr auto GL_TEXTURE_CUBE_MAP_POSITIVE_Y = mwrap_glad_capture::value_GL_TEXTURE_CUBE_MAP_POSITIVE_Y;
inline constexpr auto GL_TEXTURE_CUBE_MAP_POSITIVE_Z = mwrap_glad_capture::value_GL_TEXTURE_CUBE_MAP_POSITIVE_Z;
inline constexpr auto GL_TEXTURE_CUBE_MAP_SEAMLESS = mwrap_glad_capture::value_GL_TEXTURE_CUBE_MAP_SEAMLESS;
inline constexpr auto GL_TEXTURE_DEPTH = mwrap_glad_capture::value_GL_TEXTURE_DEPTH;
inline constexpr auto GL_TEXTURE_DEPTH_SIZE = mwrap_glad_capture::value_GL_TEXTURE_DEPTH_SIZE;
inline constexpr auto GL_TEXTURE_DEPTH_TYPE = mwrap_glad_capture::value_GL_TEXTURE_DEPTH_TYPE;
inline constexpr auto GL_TEXTURE_FIXED_SAMPLE_LOCATIONS = mwrap_glad_capture::value_GL_TEXTURE_FIXED_SAMPLE_LOCATIONS;
inline constexpr auto GL_TEXTURE_GREEN_SIZE = mwrap_glad_capture::value_GL_TEXTURE_GREEN_SIZE;
inline constexpr auto GL_TEXTURE_GREEN_TYPE = mwrap_glad_capture::value_GL_TEXTURE_GREEN_TYPE;
inline constexpr auto GL_TEXTURE_HEIGHT = mwrap_glad_capture::value_GL_TEXTURE_HEIGHT;
inline constexpr auto GL_TEXTURE_INTERNAL_FORMAT = mwrap_glad_capture::value_GL_TEXTURE_INTERNAL_FORMAT;
inline constexpr auto GL_TEXTURE_LOD_BIAS = mwrap_glad_capture::value_GL_TEXTURE_LOD_BIAS;
inline constexpr auto GL_TEXTURE_MAG_FILTER = mwrap_glad_capture::value_GL_TEXTURE_MAG_FILTER;
inline constexpr auto GL_TEXTURE_MAX_LEVEL = mwrap_glad_capture::value_GL_TEXTURE_MAX_LEVEL;
inline constexpr auto GL_TEXTURE_MAX_LOD = mwrap_glad_capture::value_GL_TEXTURE_MAX_LOD;
inline constexpr auto GL_TEXTURE_MIN_FILTER = mwrap_glad_capture::value_GL_TEXTURE_MIN_FILTER;
inline constexpr auto GL_TEXTURE_MIN_LOD = mwrap_glad_capture::value_GL_TEXTURE_MIN_LOD;
inline constexpr auto GL_TEXTURE_RECTANGLE = mwrap_glad_capture::value_GL_TEXTURE_RECTANGLE;
inline constexpr auto GL_TEXTURE_RED_SIZE = mwrap_glad_capture::value_GL_TEXTURE_RED_SIZE;
inline constexpr auto GL_TEXTURE_RED_TYPE = mwrap_glad_capture::value_GL_TEXTURE_RED_TYPE;
inline constexpr auto GL_TEXTURE_SAMPLES = mwrap_glad_capture::value_GL_TEXTURE_SAMPLES;
inline constexpr auto GL_TEXTURE_SHARED_SIZE = mwrap_glad_capture::value_GL_TEXTURE_SHARED_SIZE;
inline constexpr auto GL_TEXTURE_STENCIL_SIZE = mwrap_glad_capture::value_GL_TEXTURE_STENCIL_SIZE;
inline constexpr auto GL_TEXTURE_SWIZZLE_A = mwrap_glad_capture::value_GL_TEXTURE_SWIZZLE_A;
inline constexpr auto GL_TEXTURE_SWIZZLE_B = mwrap_glad_capture::value_GL_TEXTURE_SWIZZLE_B;
inline constexpr auto GL_TEXTURE_SWIZZLE_G = mwrap_glad_capture::value_GL_TEXTURE_SWIZZLE_G;
inline constexpr auto GL_TEXTURE_SWIZZLE_R = mwrap_glad_capture::value_GL_TEXTURE_SWIZZLE_R;
inline constexpr auto GL_TEXTURE_SWIZZLE_RGBA = mwrap_glad_capture::value_GL_TEXTURE_SWIZZLE_RGBA;
inline constexpr auto GL_TEXTURE_WIDTH = mwrap_glad_capture::value_GL_TEXTURE_WIDTH;
inline constexpr auto GL_TEXTURE_WRAP_R = mwrap_glad_capture::value_GL_TEXTURE_WRAP_R;
inline constexpr auto GL_TEXTURE_WRAP_S = mwrap_glad_capture::value_GL_TEXTURE_WRAP_S;
inline constexpr auto GL_TEXTURE_WRAP_T = mwrap_glad_capture::value_GL_TEXTURE_WRAP_T;
inline constexpr auto GL_TIMEOUT_EXPIRED = mwrap_glad_capture::value_GL_TIMEOUT_EXPIRED;
inline constexpr auto GL_TIMEOUT_IGNORED = mwrap_glad_capture::value_GL_TIMEOUT_IGNORED;
inline constexpr auto GL_TIMESTAMP = mwrap_glad_capture::value_GL_TIMESTAMP;
inline constexpr auto GL_TIME_ELAPSED = mwrap_glad_capture::value_GL_TIME_ELAPSED;
inline constexpr auto GL_TRANSFORM_FEEDBACK = mwrap_glad_capture::value_GL_TRANSFORM_FEEDBACK;
inline constexpr auto GL_TRANSFORM_FEEDBACK_BINDING = mwrap_glad_capture::value_GL_TRANSFORM_FEEDBACK_BINDING;
inline constexpr auto GL_TRANSFORM_FEEDBACK_BUFFER = mwrap_glad_capture::value_GL_TRANSFORM_FEEDBACK_BUFFER;
inline constexpr auto GL_TRANSFORM_FEEDBACK_BUFFER_ACTIVE = mwrap_glad_capture::value_GL_TRANSFORM_FEEDBACK_BUFFER_ACTIVE;
inline constexpr auto GL_TRANSFORM_FEEDBACK_BUFFER_BINDING = mwrap_glad_capture::value_GL_TRANSFORM_FEEDBACK_BUFFER_BINDING;
inline constexpr auto GL_TRANSFORM_FEEDBACK_BUFFER_MODE = mwrap_glad_capture::value_GL_TRANSFORM_FEEDBACK_BUFFER_MODE;
inline constexpr auto GL_TRANSFORM_FEEDBACK_BUFFER_PAUSED = mwrap_glad_capture::value_GL_TRANSFORM_FEEDBACK_BUFFER_PAUSED;
inline constexpr auto GL_TRANSFORM_FEEDBACK_BUFFER_SIZE = mwrap_glad_capture::value_GL_TRANSFORM_FEEDBACK_BUFFER_SIZE;
inline constexpr auto GL_TRANSFORM_FEEDBACK_BUFFER_START = mwrap_glad_capture::value_GL_TRANSFORM_FEEDBACK_BUFFER_START;
inline constexpr auto GL_TRANSFORM_FEEDBACK_PRIMITIVES_WRITTEN = mwrap_glad_capture::value_GL_TRANSFORM_FEEDBACK_PRIMITIVES_WRITTEN;
inline constexpr auto GL_TRANSFORM_FEEDBACK_VARYINGS = mwrap_glad_capture::value_GL_TRANSFORM_FEEDBACK_VARYINGS;
inline constexpr auto GL_TRANSFORM_FEEDBACK_VARYING_MAX_LENGTH = mwrap_glad_capture::value_GL_TRANSFORM_FEEDBACK_VARYING_MAX_LENGTH;
inline constexpr auto GL_TRIANGLES = mwrap_glad_capture::value_GL_TRIANGLES;
inline constexpr auto GL_TRIANGLES_ADJACENCY = mwrap_glad_capture::value_GL_TRIANGLES_ADJACENCY;
inline constexpr auto GL_TRIANGLE_FAN = mwrap_glad_capture::value_GL_TRIANGLE_FAN;
inline constexpr auto GL_TRIANGLE_STRIP = mwrap_glad_capture::value_GL_TRIANGLE_STRIP;
inline constexpr auto GL_TRIANGLE_STRIP_ADJACENCY = mwrap_glad_capture::value_GL_TRIANGLE_STRIP_ADJACENCY;
inline constexpr auto GL_TRUE = mwrap_glad_capture::value_GL_TRUE;
inline constexpr auto GL_UNDEFINED_VERTEX = mwrap_glad_capture::value_GL_UNDEFINED_VERTEX;
inline constexpr auto GL_UNIFORM_ARRAY_STRIDE = mwrap_glad_capture::value_GL_UNIFORM_ARRAY_STRIDE;
inline constexpr auto GL_UNIFORM_BLOCK_ACTIVE_UNIFORMS = mwrap_glad_capture::value_GL_UNIFORM_BLOCK_ACTIVE_UNIFORMS;
inline constexpr auto GL_UNIFORM_BLOCK_ACTIVE_UNIFORM_INDICES = mwrap_glad_capture::value_GL_UNIFORM_BLOCK_ACTIVE_UNIFORM_INDICES;
inline constexpr auto GL_UNIFORM_BLOCK_BINDING = mwrap_glad_capture::value_GL_UNIFORM_BLOCK_BINDING;
inline constexpr auto GL_UNIFORM_BLOCK_DATA_SIZE = mwrap_glad_capture::value_GL_UNIFORM_BLOCK_DATA_SIZE;
inline constexpr auto GL_UNIFORM_BLOCK_INDEX = mwrap_glad_capture::value_GL_UNIFORM_BLOCK_INDEX;
inline constexpr auto GL_UNIFORM_BLOCK_NAME_LENGTH = mwrap_glad_capture::value_GL_UNIFORM_BLOCK_NAME_LENGTH;
inline constexpr auto GL_UNIFORM_BLOCK_REFERENCED_BY_FRAGMENT_SHADER = mwrap_glad_capture::value_GL_UNIFORM_BLOCK_REFERENCED_BY_FRAGMENT_SHADER;
inline constexpr auto GL_UNIFORM_BLOCK_REFERENCED_BY_GEOMETRY_SHADER = mwrap_glad_capture::value_GL_UNIFORM_BLOCK_REFERENCED_BY_GEOMETRY_SHADER;
inline constexpr auto GL_UNIFORM_BLOCK_REFERENCED_BY_TESS_CONTROL_SHADER = mwrap_glad_capture::value_GL_UNIFORM_BLOCK_REFERENCED_BY_TESS_CONTROL_SHADER;
inline constexpr auto GL_UNIFORM_BLOCK_REFERENCED_BY_TESS_EVALUATION_SHADER = mwrap_glad_capture::value_GL_UNIFORM_BLOCK_REFERENCED_BY_TESS_EVALUATION_SHADER;
inline constexpr auto GL_UNIFORM_BLOCK_REFERENCED_BY_VERTEX_SHADER = mwrap_glad_capture::value_GL_UNIFORM_BLOCK_REFERENCED_BY_VERTEX_SHADER;
inline constexpr auto GL_UNIFORM_BUFFER = mwrap_glad_capture::value_GL_UNIFORM_BUFFER;
inline constexpr auto GL_UNIFORM_BUFFER_BINDING = mwrap_glad_capture::value_GL_UNIFORM_BUFFER_BINDING;
inline constexpr auto GL_UNIFORM_BUFFER_OFFSET_ALIGNMENT = mwrap_glad_capture::value_GL_UNIFORM_BUFFER_OFFSET_ALIGNMENT;
inline constexpr auto GL_UNIFORM_BUFFER_SIZE = mwrap_glad_capture::value_GL_UNIFORM_BUFFER_SIZE;
inline constexpr auto GL_UNIFORM_BUFFER_START = mwrap_glad_capture::value_GL_UNIFORM_BUFFER_START;
inline constexpr auto GL_UNIFORM_IS_ROW_MAJOR = mwrap_glad_capture::value_GL_UNIFORM_IS_ROW_MAJOR;
inline constexpr auto GL_UNIFORM_MATRIX_STRIDE = mwrap_glad_capture::value_GL_UNIFORM_MATRIX_STRIDE;
inline constexpr auto GL_UNIFORM_NAME_LENGTH = mwrap_glad_capture::value_GL_UNIFORM_NAME_LENGTH;
inline constexpr auto GL_UNIFORM_OFFSET = mwrap_glad_capture::value_GL_UNIFORM_OFFSET;
inline constexpr auto GL_UNIFORM_SIZE = mwrap_glad_capture::value_GL_UNIFORM_SIZE;
inline constexpr auto GL_UNIFORM_TYPE = mwrap_glad_capture::value_GL_UNIFORM_TYPE;
inline constexpr auto GL_UNPACK_ALIGNMENT = mwrap_glad_capture::value_GL_UNPACK_ALIGNMENT;
inline constexpr auto GL_UNPACK_IMAGE_HEIGHT = mwrap_glad_capture::value_GL_UNPACK_IMAGE_HEIGHT;
inline constexpr auto GL_UNPACK_LSB_FIRST = mwrap_glad_capture::value_GL_UNPACK_LSB_FIRST;
inline constexpr auto GL_UNPACK_ROW_LENGTH = mwrap_glad_capture::value_GL_UNPACK_ROW_LENGTH;
inline constexpr auto GL_UNPACK_SKIP_IMAGES = mwrap_glad_capture::value_GL_UNPACK_SKIP_IMAGES;
inline constexpr auto GL_UNPACK_SKIP_PIXELS = mwrap_glad_capture::value_GL_UNPACK_SKIP_PIXELS;
inline constexpr auto GL_UNPACK_SKIP_ROWS = mwrap_glad_capture::value_GL_UNPACK_SKIP_ROWS;
inline constexpr auto GL_UNPACK_SWAP_BYTES = mwrap_glad_capture::value_GL_UNPACK_SWAP_BYTES;
inline constexpr auto GL_UNSIGNALED = mwrap_glad_capture::value_GL_UNSIGNALED;
inline constexpr auto GL_UNSIGNED_BYTE = mwrap_glad_capture::value_GL_UNSIGNED_BYTE;
inline constexpr auto GL_UNSIGNED_BYTE_2_3_3_REV = mwrap_glad_capture::value_GL_UNSIGNED_BYTE_2_3_3_REV;
inline constexpr auto GL_UNSIGNED_BYTE_3_3_2 = mwrap_glad_capture::value_GL_UNSIGNED_BYTE_3_3_2;
inline constexpr auto GL_UNSIGNED_INT = mwrap_glad_capture::value_GL_UNSIGNED_INT;
inline constexpr auto GL_UNSIGNED_INT_10F_11F_11F_REV = mwrap_glad_capture::value_GL_UNSIGNED_INT_10F_11F_11F_REV;
inline constexpr auto GL_UNSIGNED_INT_10_10_10_2 = mwrap_glad_capture::value_GL_UNSIGNED_INT_10_10_10_2;
inline constexpr auto GL_UNSIGNED_INT_24_8 = mwrap_glad_capture::value_GL_UNSIGNED_INT_24_8;
inline constexpr auto GL_UNSIGNED_INT_2_10_10_10_REV = mwrap_glad_capture::value_GL_UNSIGNED_INT_2_10_10_10_REV;
inline constexpr auto GL_UNSIGNED_INT_5_9_9_9_REV = mwrap_glad_capture::value_GL_UNSIGNED_INT_5_9_9_9_REV;
inline constexpr auto GL_UNSIGNED_INT_8_8_8_8 = mwrap_glad_capture::value_GL_UNSIGNED_INT_8_8_8_8;
inline constexpr auto GL_UNSIGNED_INT_8_8_8_8_REV = mwrap_glad_capture::value_GL_UNSIGNED_INT_8_8_8_8_REV;
inline constexpr auto GL_UNSIGNED_INT_SAMPLER_1D = mwrap_glad_capture::value_GL_UNSIGNED_INT_SAMPLER_1D;
inline constexpr auto GL_UNSIGNED_INT_SAMPLER_1D_ARRAY = mwrap_glad_capture::value_GL_UNSIGNED_INT_SAMPLER_1D_ARRAY;
inline constexpr auto GL_UNSIGNED_INT_SAMPLER_2D = mwrap_glad_capture::value_GL_UNSIGNED_INT_SAMPLER_2D;
inline constexpr auto GL_UNSIGNED_INT_SAMPLER_2D_ARRAY = mwrap_glad_capture::value_GL_UNSIGNED_INT_SAMPLER_2D_ARRAY;
inline constexpr auto GL_UNSIGNED_INT_SAMPLER_2D_MULTISAMPLE = mwrap_glad_capture::value_GL_UNSIGNED_INT_SAMPLER_2D_MULTISAMPLE;
inline constexpr auto GL_UNSIGNED_INT_SAMPLER_2D_MULTISAMPLE_ARRAY = mwrap_glad_capture::value_GL_UNSIGNED_INT_SAMPLER_2D_MULTISAMPLE_ARRAY;
inline constexpr auto GL_UNSIGNED_INT_SAMPLER_2D_RECT = mwrap_glad_capture::value_GL_UNSIGNED_INT_SAMPLER_2D_RECT;
inline constexpr auto GL_UNSIGNED_INT_SAMPLER_3D = mwrap_glad_capture::value_GL_UNSIGNED_INT_SAMPLER_3D;
inline constexpr auto GL_UNSIGNED_INT_SAMPLER_BUFFER = mwrap_glad_capture::value_GL_UNSIGNED_INT_SAMPLER_BUFFER;
inline constexpr auto GL_UNSIGNED_INT_SAMPLER_CUBE = mwrap_glad_capture::value_GL_UNSIGNED_INT_SAMPLER_CUBE;
inline constexpr auto GL_UNSIGNED_INT_SAMPLER_CUBE_MAP_ARRAY = mwrap_glad_capture::value_GL_UNSIGNED_INT_SAMPLER_CUBE_MAP_ARRAY;
inline constexpr auto GL_UNSIGNED_INT_VEC2 = mwrap_glad_capture::value_GL_UNSIGNED_INT_VEC2;
inline constexpr auto GL_UNSIGNED_INT_VEC3 = mwrap_glad_capture::value_GL_UNSIGNED_INT_VEC3;
inline constexpr auto GL_UNSIGNED_INT_VEC4 = mwrap_glad_capture::value_GL_UNSIGNED_INT_VEC4;
inline constexpr auto GL_UNSIGNED_NORMALIZED = mwrap_glad_capture::value_GL_UNSIGNED_NORMALIZED;
inline constexpr auto GL_UNSIGNED_SHORT = mwrap_glad_capture::value_GL_UNSIGNED_SHORT;
inline constexpr auto GL_UNSIGNED_SHORT_1_5_5_5_REV = mwrap_glad_capture::value_GL_UNSIGNED_SHORT_1_5_5_5_REV;
inline constexpr auto GL_UNSIGNED_SHORT_4_4_4_4 = mwrap_glad_capture::value_GL_UNSIGNED_SHORT_4_4_4_4;
inline constexpr auto GL_UNSIGNED_SHORT_4_4_4_4_REV = mwrap_glad_capture::value_GL_UNSIGNED_SHORT_4_4_4_4_REV;
inline constexpr auto GL_UNSIGNED_SHORT_5_5_5_1 = mwrap_glad_capture::value_GL_UNSIGNED_SHORT_5_5_5_1;
inline constexpr auto GL_UNSIGNED_SHORT_5_6_5 = mwrap_glad_capture::value_GL_UNSIGNED_SHORT_5_6_5;
inline constexpr auto GL_UNSIGNED_SHORT_5_6_5_REV = mwrap_glad_capture::value_GL_UNSIGNED_SHORT_5_6_5_REV;
inline constexpr auto GL_UPPER_LEFT = mwrap_glad_capture::value_GL_UPPER_LEFT;
inline constexpr auto GL_VALIDATE_STATUS = mwrap_glad_capture::value_GL_VALIDATE_STATUS;
inline constexpr auto GL_VENDOR = mwrap_glad_capture::value_GL_VENDOR;
inline constexpr auto GL_VERSION = mwrap_glad_capture::value_GL_VERSION;
inline constexpr auto GL_VERSION_1_0 = mwrap_glad_capture::value_GL_VERSION_1_0;
inline constexpr auto GL_VERSION_1_1 = mwrap_glad_capture::value_GL_VERSION_1_1;
inline constexpr auto GL_VERSION_1_2 = mwrap_glad_capture::value_GL_VERSION_1_2;
inline constexpr auto GL_VERSION_1_3 = mwrap_glad_capture::value_GL_VERSION_1_3;
inline constexpr auto GL_VERSION_1_4 = mwrap_glad_capture::value_GL_VERSION_1_4;
inline constexpr auto GL_VERSION_1_5 = mwrap_glad_capture::value_GL_VERSION_1_5;
inline constexpr auto GL_VERSION_2_0 = mwrap_glad_capture::value_GL_VERSION_2_0;
inline constexpr auto GL_VERSION_2_1 = mwrap_glad_capture::value_GL_VERSION_2_1;
inline constexpr auto GL_VERSION_3_0 = mwrap_glad_capture::value_GL_VERSION_3_0;
inline constexpr auto GL_VERSION_3_1 = mwrap_glad_capture::value_GL_VERSION_3_1;
inline constexpr auto GL_VERSION_3_2 = mwrap_glad_capture::value_GL_VERSION_3_2;
inline constexpr auto GL_VERSION_3_3 = mwrap_glad_capture::value_GL_VERSION_3_3;
inline constexpr auto GL_VERSION_4_0 = mwrap_glad_capture::value_GL_VERSION_4_0;
inline constexpr auto GL_VERSION_4_1 = mwrap_glad_capture::value_GL_VERSION_4_1;
inline constexpr auto GL_VERTEX_ARRAY_BINDING = mwrap_glad_capture::value_GL_VERTEX_ARRAY_BINDING;
inline constexpr auto GL_VERTEX_ATTRIB_ARRAY_BUFFER_BINDING = mwrap_glad_capture::value_GL_VERTEX_ATTRIB_ARRAY_BUFFER_BINDING;
inline constexpr auto GL_VERTEX_ATTRIB_ARRAY_DIVISOR = mwrap_glad_capture::value_GL_VERTEX_ATTRIB_ARRAY_DIVISOR;
inline constexpr auto GL_VERTEX_ATTRIB_ARRAY_ENABLED = mwrap_glad_capture::value_GL_VERTEX_ATTRIB_ARRAY_ENABLED;
inline constexpr auto GL_VERTEX_ATTRIB_ARRAY_INTEGER = mwrap_glad_capture::value_GL_VERTEX_ATTRIB_ARRAY_INTEGER;
inline constexpr auto GL_VERTEX_ATTRIB_ARRAY_NORMALIZED = mwrap_glad_capture::value_GL_VERTEX_ATTRIB_ARRAY_NORMALIZED;
inline constexpr auto GL_VERTEX_ATTRIB_ARRAY_POINTER = mwrap_glad_capture::value_GL_VERTEX_ATTRIB_ARRAY_POINTER;
inline constexpr auto GL_VERTEX_ATTRIB_ARRAY_SIZE = mwrap_glad_capture::value_GL_VERTEX_ATTRIB_ARRAY_SIZE;
inline constexpr auto GL_VERTEX_ATTRIB_ARRAY_STRIDE = mwrap_glad_capture::value_GL_VERTEX_ATTRIB_ARRAY_STRIDE;
inline constexpr auto GL_VERTEX_ATTRIB_ARRAY_TYPE = mwrap_glad_capture::value_GL_VERTEX_ATTRIB_ARRAY_TYPE;
inline constexpr auto GL_VERTEX_PROGRAM_POINT_SIZE = mwrap_glad_capture::value_GL_VERTEX_PROGRAM_POINT_SIZE;
inline constexpr auto GL_VERTEX_SHADER = mwrap_glad_capture::value_GL_VERTEX_SHADER;
inline constexpr auto GL_VERTEX_SHADER_BIT = mwrap_glad_capture::value_GL_VERTEX_SHADER_BIT;
inline constexpr auto GL_VIEWPORT = mwrap_glad_capture::value_GL_VIEWPORT;
inline constexpr auto GL_VIEWPORT_BOUNDS_RANGE = mwrap_glad_capture::value_GL_VIEWPORT_BOUNDS_RANGE;
inline constexpr auto GL_VIEWPORT_INDEX_PROVOKING_VERTEX = mwrap_glad_capture::value_GL_VIEWPORT_INDEX_PROVOKING_VERTEX;
inline constexpr auto GL_VIEWPORT_SUBPIXEL_BITS = mwrap_glad_capture::value_GL_VIEWPORT_SUBPIXEL_BITS;
inline constexpr auto GL_WAIT_FAILED = mwrap_glad_capture::value_GL_WAIT_FAILED;
inline constexpr auto GL_WRITE_ONLY = mwrap_glad_capture::value_GL_WRITE_ONLY;
inline constexpr auto GL_XOR = mwrap_glad_capture::value_GL_XOR;
inline constexpr auto GL_ZERO = mwrap_glad_capture::value_GL_ZERO;
inline auto& glActiveShaderProgram = mwrap_glad_capture::value_glActiveShaderProgram;
inline auto& glActiveTexture = mwrap_glad_capture::value_glActiveTexture;
inline auto& glAttachShader = mwrap_glad_capture::value_glAttachShader;
inline auto& glBeginConditionalRender = mwrap_glad_capture::value_glBeginConditionalRender;
inline auto& glBeginQuery = mwrap_glad_capture::value_glBeginQuery;
inline auto& glBeginQueryIndexed = mwrap_glad_capture::value_glBeginQueryIndexed;
inline auto& glBeginTransformFeedback = mwrap_glad_capture::value_glBeginTransformFeedback;
inline auto& glBindAttribLocation = mwrap_glad_capture::value_glBindAttribLocation;
inline auto& glBindBuffer = mwrap_glad_capture::value_glBindBuffer;
inline auto& glBindBufferBase = mwrap_glad_capture::value_glBindBufferBase;
inline auto& glBindBufferRange = mwrap_glad_capture::value_glBindBufferRange;
inline auto& glBindFragDataLocation = mwrap_glad_capture::value_glBindFragDataLocation;
inline auto& glBindFragDataLocationIndexed = mwrap_glad_capture::value_glBindFragDataLocationIndexed;
inline auto& glBindFramebuffer = mwrap_glad_capture::value_glBindFramebuffer;
inline auto& glBindProgramPipeline = mwrap_glad_capture::value_glBindProgramPipeline;
inline auto& glBindRenderbuffer = mwrap_glad_capture::value_glBindRenderbuffer;
inline auto& glBindSampler = mwrap_glad_capture::value_glBindSampler;
inline auto& glBindTexture = mwrap_glad_capture::value_glBindTexture;
inline auto& glBindTransformFeedback = mwrap_glad_capture::value_glBindTransformFeedback;
inline auto& glBindVertexArray = mwrap_glad_capture::value_glBindVertexArray;
inline auto& glBlendColor = mwrap_glad_capture::value_glBlendColor;
inline auto& glBlendEquation = mwrap_glad_capture::value_glBlendEquation;
inline auto& glBlendEquationSeparate = mwrap_glad_capture::value_glBlendEquationSeparate;
inline auto& glBlendEquationSeparatei = mwrap_glad_capture::value_glBlendEquationSeparatei;
inline auto& glBlendEquationi = mwrap_glad_capture::value_glBlendEquationi;
inline auto& glBlendFunc = mwrap_glad_capture::value_glBlendFunc;
inline auto& glBlendFuncSeparate = mwrap_glad_capture::value_glBlendFuncSeparate;
inline auto& glBlendFuncSeparatei = mwrap_glad_capture::value_glBlendFuncSeparatei;
inline auto& glBlendFunci = mwrap_glad_capture::value_glBlendFunci;
inline auto& glBlitFramebuffer = mwrap_glad_capture::value_glBlitFramebuffer;
inline auto& glBufferData = mwrap_glad_capture::value_glBufferData;
inline auto& glBufferSubData = mwrap_glad_capture::value_glBufferSubData;
inline auto& glCheckFramebufferStatus = mwrap_glad_capture::value_glCheckFramebufferStatus;
inline auto& glClampColor = mwrap_glad_capture::value_glClampColor;
inline auto& glClear = mwrap_glad_capture::value_glClear;
inline auto& glClearBufferfi = mwrap_glad_capture::value_glClearBufferfi;
inline auto& glClearBufferfv = mwrap_glad_capture::value_glClearBufferfv;
inline auto& glClearBufferiv = mwrap_glad_capture::value_glClearBufferiv;
inline auto& glClearBufferuiv = mwrap_glad_capture::value_glClearBufferuiv;
inline auto& glClearColor = mwrap_glad_capture::value_glClearColor;
inline auto& glClearDepth = mwrap_glad_capture::value_glClearDepth;
inline auto& glClearDepthf = mwrap_glad_capture::value_glClearDepthf;
inline auto& glClearStencil = mwrap_glad_capture::value_glClearStencil;
inline auto& glClientWaitSync = mwrap_glad_capture::value_glClientWaitSync;
inline auto& glColorMask = mwrap_glad_capture::value_glColorMask;
inline auto& glColorMaski = mwrap_glad_capture::value_glColorMaski;
inline auto& glColorP3ui = mwrap_glad_capture::value_glColorP3ui;
inline auto& glColorP3uiv = mwrap_glad_capture::value_glColorP3uiv;
inline auto& glColorP4ui = mwrap_glad_capture::value_glColorP4ui;
inline auto& glColorP4uiv = mwrap_glad_capture::value_glColorP4uiv;
inline auto& glCompileShader = mwrap_glad_capture::value_glCompileShader;
inline auto& glCompressedTexImage1D = mwrap_glad_capture::value_glCompressedTexImage1D;
inline auto& glCompressedTexImage2D = mwrap_glad_capture::value_glCompressedTexImage2D;
inline auto& glCompressedTexImage3D = mwrap_glad_capture::value_glCompressedTexImage3D;
inline auto& glCompressedTexSubImage1D = mwrap_glad_capture::value_glCompressedTexSubImage1D;
inline auto& glCompressedTexSubImage2D = mwrap_glad_capture::value_glCompressedTexSubImage2D;
inline auto& glCompressedTexSubImage3D = mwrap_glad_capture::value_glCompressedTexSubImage3D;
inline auto& glCopyBufferSubData = mwrap_glad_capture::value_glCopyBufferSubData;
inline auto& glCopyTexImage1D = mwrap_glad_capture::value_glCopyTexImage1D;
inline auto& glCopyTexImage2D = mwrap_glad_capture::value_glCopyTexImage2D;
inline auto& glCopyTexSubImage1D = mwrap_glad_capture::value_glCopyTexSubImage1D;
inline auto& glCopyTexSubImage2D = mwrap_glad_capture::value_glCopyTexSubImage2D;
inline auto& glCopyTexSubImage3D = mwrap_glad_capture::value_glCopyTexSubImage3D;
inline auto& glCreateProgram = mwrap_glad_capture::value_glCreateProgram;
inline auto& glCreateShader = mwrap_glad_capture::value_glCreateShader;
inline auto& glCreateShaderProgramv = mwrap_glad_capture::value_glCreateShaderProgramv;
inline auto& glCullFace = mwrap_glad_capture::value_glCullFace;
inline auto& glDeleteBuffers = mwrap_glad_capture::value_glDeleteBuffers;
inline auto& glDeleteFramebuffers = mwrap_glad_capture::value_glDeleteFramebuffers;
inline auto& glDeleteProgram = mwrap_glad_capture::value_glDeleteProgram;
inline auto& glDeleteProgramPipelines = mwrap_glad_capture::value_glDeleteProgramPipelines;
inline auto& glDeleteQueries = mwrap_glad_capture::value_glDeleteQueries;
inline auto& glDeleteRenderbuffers = mwrap_glad_capture::value_glDeleteRenderbuffers;
inline auto& glDeleteSamplers = mwrap_glad_capture::value_glDeleteSamplers;
inline auto& glDeleteShader = mwrap_glad_capture::value_glDeleteShader;
inline auto& glDeleteSync = mwrap_glad_capture::value_glDeleteSync;
inline auto& glDeleteTextures = mwrap_glad_capture::value_glDeleteTextures;
inline auto& glDeleteTransformFeedbacks = mwrap_glad_capture::value_glDeleteTransformFeedbacks;
inline auto& glDeleteVertexArrays = mwrap_glad_capture::value_glDeleteVertexArrays;
inline auto& glDepthFunc = mwrap_glad_capture::value_glDepthFunc;
inline auto& glDepthMask = mwrap_glad_capture::value_glDepthMask;
inline auto& glDepthRange = mwrap_glad_capture::value_glDepthRange;
inline auto& glDepthRangeArrayv = mwrap_glad_capture::value_glDepthRangeArrayv;
inline auto& glDepthRangeIndexed = mwrap_glad_capture::value_glDepthRangeIndexed;
inline auto& glDepthRangef = mwrap_glad_capture::value_glDepthRangef;
inline auto& glDetachShader = mwrap_glad_capture::value_glDetachShader;
inline auto& glDisable = mwrap_glad_capture::value_glDisable;
inline auto& glDisableVertexAttribArray = mwrap_glad_capture::value_glDisableVertexAttribArray;
inline auto& glDisablei = mwrap_glad_capture::value_glDisablei;
inline auto& glDrawArrays = mwrap_glad_capture::value_glDrawArrays;
inline auto& glDrawArraysIndirect = mwrap_glad_capture::value_glDrawArraysIndirect;
inline auto& glDrawArraysInstanced = mwrap_glad_capture::value_glDrawArraysInstanced;
inline auto& glDrawBuffer = mwrap_glad_capture::value_glDrawBuffer;
inline auto& glDrawBuffers = mwrap_glad_capture::value_glDrawBuffers;
inline auto& glDrawElements = mwrap_glad_capture::value_glDrawElements;
inline auto& glDrawElementsBaseVertex = mwrap_glad_capture::value_glDrawElementsBaseVertex;
inline auto& glDrawElementsIndirect = mwrap_glad_capture::value_glDrawElementsIndirect;
inline auto& glDrawElementsInstanced = mwrap_glad_capture::value_glDrawElementsInstanced;
inline auto& glDrawElementsInstancedBaseVertex = mwrap_glad_capture::value_glDrawElementsInstancedBaseVertex;
inline auto& glDrawRangeElements = mwrap_glad_capture::value_glDrawRangeElements;
inline auto& glDrawRangeElementsBaseVertex = mwrap_glad_capture::value_glDrawRangeElementsBaseVertex;
inline auto& glDrawTransformFeedback = mwrap_glad_capture::value_glDrawTransformFeedback;
inline auto& glDrawTransformFeedbackStream = mwrap_glad_capture::value_glDrawTransformFeedbackStream;
inline auto& glEnable = mwrap_glad_capture::value_glEnable;
inline auto& glEnableVertexAttribArray = mwrap_glad_capture::value_glEnableVertexAttribArray;
inline auto& glEnablei = mwrap_glad_capture::value_glEnablei;
inline auto& glEndConditionalRender = mwrap_glad_capture::value_glEndConditionalRender;
inline auto& glEndQuery = mwrap_glad_capture::value_glEndQuery;
inline auto& glEndQueryIndexed = mwrap_glad_capture::value_glEndQueryIndexed;
inline auto& glEndTransformFeedback = mwrap_glad_capture::value_glEndTransformFeedback;
inline auto& glFenceSync = mwrap_glad_capture::value_glFenceSync;
inline auto& glFinish = mwrap_glad_capture::value_glFinish;
inline auto& glFlush = mwrap_glad_capture::value_glFlush;
inline auto& glFlushMappedBufferRange = mwrap_glad_capture::value_glFlushMappedBufferRange;
inline auto& glFramebufferRenderbuffer = mwrap_glad_capture::value_glFramebufferRenderbuffer;
inline auto& glFramebufferTexture = mwrap_glad_capture::value_glFramebufferTexture;
inline auto& glFramebufferTexture1D = mwrap_glad_capture::value_glFramebufferTexture1D;
inline auto& glFramebufferTexture2D = mwrap_glad_capture::value_glFramebufferTexture2D;
inline auto& glFramebufferTexture3D = mwrap_glad_capture::value_glFramebufferTexture3D;
inline auto& glFramebufferTextureLayer = mwrap_glad_capture::value_glFramebufferTextureLayer;
inline auto& glFrontFace = mwrap_glad_capture::value_glFrontFace;
inline auto& glGenBuffers = mwrap_glad_capture::value_glGenBuffers;
inline auto& glGenFramebuffers = mwrap_glad_capture::value_glGenFramebuffers;
inline auto& glGenProgramPipelines = mwrap_glad_capture::value_glGenProgramPipelines;
inline auto& glGenQueries = mwrap_glad_capture::value_glGenQueries;
inline auto& glGenRenderbuffers = mwrap_glad_capture::value_glGenRenderbuffers;
inline auto& glGenSamplers = mwrap_glad_capture::value_glGenSamplers;
inline auto& glGenTextures = mwrap_glad_capture::value_glGenTextures;
inline auto& glGenTransformFeedbacks = mwrap_glad_capture::value_glGenTransformFeedbacks;
inline auto& glGenVertexArrays = mwrap_glad_capture::value_glGenVertexArrays;
inline auto& glGenerateMipmap = mwrap_glad_capture::value_glGenerateMipmap;
inline auto& glGetActiveAttrib = mwrap_glad_capture::value_glGetActiveAttrib;
inline auto& glGetActiveSubroutineName = mwrap_glad_capture::value_glGetActiveSubroutineName;
inline auto& glGetActiveSubroutineUniformName = mwrap_glad_capture::value_glGetActiveSubroutineUniformName;
inline auto& glGetActiveSubroutineUniformiv = mwrap_glad_capture::value_glGetActiveSubroutineUniformiv;
inline auto& glGetActiveUniform = mwrap_glad_capture::value_glGetActiveUniform;
inline auto& glGetActiveUniformBlockName = mwrap_glad_capture::value_glGetActiveUniformBlockName;
inline auto& glGetActiveUniformBlockiv = mwrap_glad_capture::value_glGetActiveUniformBlockiv;
inline auto& glGetActiveUniformName = mwrap_glad_capture::value_glGetActiveUniformName;
inline auto& glGetActiveUniformsiv = mwrap_glad_capture::value_glGetActiveUniformsiv;
inline auto& glGetAttachedShaders = mwrap_glad_capture::value_glGetAttachedShaders;
inline auto& glGetAttribLocation = mwrap_glad_capture::value_glGetAttribLocation;
inline auto& glGetBooleani_v = mwrap_glad_capture::value_glGetBooleani_v;
inline auto& glGetBooleanv = mwrap_glad_capture::value_glGetBooleanv;
inline auto& glGetBufferParameteri64v = mwrap_glad_capture::value_glGetBufferParameteri64v;
inline auto& glGetBufferParameteriv = mwrap_glad_capture::value_glGetBufferParameteriv;
inline auto& glGetBufferPointerv = mwrap_glad_capture::value_glGetBufferPointerv;
inline auto& glGetBufferSubData = mwrap_glad_capture::value_glGetBufferSubData;
inline auto& glGetCompressedTexImage = mwrap_glad_capture::value_glGetCompressedTexImage;
inline auto& glGetDoublei_v = mwrap_glad_capture::value_glGetDoublei_v;
inline auto& glGetDoublev = mwrap_glad_capture::value_glGetDoublev;
inline auto& glGetError = mwrap_glad_capture::value_glGetError;
inline auto& glGetFloati_v = mwrap_glad_capture::value_glGetFloati_v;
inline auto& glGetFloatv = mwrap_glad_capture::value_glGetFloatv;
inline auto& glGetFragDataIndex = mwrap_glad_capture::value_glGetFragDataIndex;
inline auto& glGetFragDataLocation = mwrap_glad_capture::value_glGetFragDataLocation;
inline auto& glGetFramebufferAttachmentParameteriv = mwrap_glad_capture::value_glGetFramebufferAttachmentParameteriv;
inline auto& glGetInteger64i_v = mwrap_glad_capture::value_glGetInteger64i_v;
inline auto& glGetInteger64v = mwrap_glad_capture::value_glGetInteger64v;
inline auto& glGetIntegeri_v = mwrap_glad_capture::value_glGetIntegeri_v;
inline auto& glGetIntegerv = mwrap_glad_capture::value_glGetIntegerv;
inline auto& glGetMultisamplefv = mwrap_glad_capture::value_glGetMultisamplefv;
inline auto& glGetProgramBinary = mwrap_glad_capture::value_glGetProgramBinary;
inline auto& glGetProgramInfoLog = mwrap_glad_capture::value_glGetProgramInfoLog;
inline auto& glGetProgramPipelineInfoLog = mwrap_glad_capture::value_glGetProgramPipelineInfoLog;
inline auto& glGetProgramPipelineiv = mwrap_glad_capture::value_glGetProgramPipelineiv;
inline auto& glGetProgramStageiv = mwrap_glad_capture::value_glGetProgramStageiv;
inline auto& glGetProgramiv = mwrap_glad_capture::value_glGetProgramiv;
inline auto& glGetQueryIndexediv = mwrap_glad_capture::value_glGetQueryIndexediv;
inline auto& glGetQueryObjecti64v = mwrap_glad_capture::value_glGetQueryObjecti64v;
inline auto& glGetQueryObjectiv = mwrap_glad_capture::value_glGetQueryObjectiv;
inline auto& glGetQueryObjectui64v = mwrap_glad_capture::value_glGetQueryObjectui64v;
inline auto& glGetQueryObjectuiv = mwrap_glad_capture::value_glGetQueryObjectuiv;
inline auto& glGetQueryiv = mwrap_glad_capture::value_glGetQueryiv;
inline auto& glGetRenderbufferParameteriv = mwrap_glad_capture::value_glGetRenderbufferParameteriv;
inline auto& glGetSamplerParameterIiv = mwrap_glad_capture::value_glGetSamplerParameterIiv;
inline auto& glGetSamplerParameterIuiv = mwrap_glad_capture::value_glGetSamplerParameterIuiv;
inline auto& glGetSamplerParameterfv = mwrap_glad_capture::value_glGetSamplerParameterfv;
inline auto& glGetSamplerParameteriv = mwrap_glad_capture::value_glGetSamplerParameteriv;
inline auto& glGetShaderInfoLog = mwrap_glad_capture::value_glGetShaderInfoLog;
inline auto& glGetShaderPrecisionFormat = mwrap_glad_capture::value_glGetShaderPrecisionFormat;
inline auto& glGetShaderSource = mwrap_glad_capture::value_glGetShaderSource;
inline auto& glGetShaderiv = mwrap_glad_capture::value_glGetShaderiv;
inline auto& glGetString = mwrap_glad_capture::value_glGetString;
inline auto& glGetStringi = mwrap_glad_capture::value_glGetStringi;
inline auto& glGetSubroutineIndex = mwrap_glad_capture::value_glGetSubroutineIndex;
inline auto& glGetSubroutineUniformLocation = mwrap_glad_capture::value_glGetSubroutineUniformLocation;
inline auto& glGetSynciv = mwrap_glad_capture::value_glGetSynciv;
inline auto& glGetTexImage = mwrap_glad_capture::value_glGetTexImage;
inline auto& glGetTexLevelParameterfv = mwrap_glad_capture::value_glGetTexLevelParameterfv;
inline auto& glGetTexLevelParameteriv = mwrap_glad_capture::value_glGetTexLevelParameteriv;
inline auto& glGetTexParameterIiv = mwrap_glad_capture::value_glGetTexParameterIiv;
inline auto& glGetTexParameterIuiv = mwrap_glad_capture::value_glGetTexParameterIuiv;
inline auto& glGetTexParameterfv = mwrap_glad_capture::value_glGetTexParameterfv;
inline auto& glGetTexParameteriv = mwrap_glad_capture::value_glGetTexParameteriv;
inline auto& glGetTransformFeedbackVarying = mwrap_glad_capture::value_glGetTransformFeedbackVarying;
inline auto& glGetUniformBlockIndex = mwrap_glad_capture::value_glGetUniformBlockIndex;
inline auto& glGetUniformIndices = mwrap_glad_capture::value_glGetUniformIndices;
inline auto& glGetUniformLocation = mwrap_glad_capture::value_glGetUniformLocation;
inline auto& glGetUniformSubroutineuiv = mwrap_glad_capture::value_glGetUniformSubroutineuiv;
inline auto& glGetUniformdv = mwrap_glad_capture::value_glGetUniformdv;
inline auto& glGetUniformfv = mwrap_glad_capture::value_glGetUniformfv;
inline auto& glGetUniformiv = mwrap_glad_capture::value_glGetUniformiv;
inline auto& glGetUniformuiv = mwrap_glad_capture::value_glGetUniformuiv;
inline auto& glGetVertexAttribIiv = mwrap_glad_capture::value_glGetVertexAttribIiv;
inline auto& glGetVertexAttribIuiv = mwrap_glad_capture::value_glGetVertexAttribIuiv;
inline auto& glGetVertexAttribLdv = mwrap_glad_capture::value_glGetVertexAttribLdv;
inline auto& glGetVertexAttribPointerv = mwrap_glad_capture::value_glGetVertexAttribPointerv;
inline auto& glGetVertexAttribdv = mwrap_glad_capture::value_glGetVertexAttribdv;
inline auto& glGetVertexAttribfv = mwrap_glad_capture::value_glGetVertexAttribfv;
inline auto& glGetVertexAttribiv = mwrap_glad_capture::value_glGetVertexAttribiv;
inline auto& glHint = mwrap_glad_capture::value_glHint;
inline auto& glIsBuffer = mwrap_glad_capture::value_glIsBuffer;
inline auto& glIsEnabled = mwrap_glad_capture::value_glIsEnabled;
inline auto& glIsEnabledi = mwrap_glad_capture::value_glIsEnabledi;
inline auto& glIsFramebuffer = mwrap_glad_capture::value_glIsFramebuffer;
inline auto& glIsProgram = mwrap_glad_capture::value_glIsProgram;
inline auto& glIsProgramPipeline = mwrap_glad_capture::value_glIsProgramPipeline;
inline auto& glIsQuery = mwrap_glad_capture::value_glIsQuery;
inline auto& glIsRenderbuffer = mwrap_glad_capture::value_glIsRenderbuffer;
inline auto& glIsSampler = mwrap_glad_capture::value_glIsSampler;
inline auto& glIsShader = mwrap_glad_capture::value_glIsShader;
inline auto& glIsSync = mwrap_glad_capture::value_glIsSync;
inline auto& glIsTexture = mwrap_glad_capture::value_glIsTexture;
inline auto& glIsTransformFeedback = mwrap_glad_capture::value_glIsTransformFeedback;
inline auto& glIsVertexArray = mwrap_glad_capture::value_glIsVertexArray;
inline auto& glLineWidth = mwrap_glad_capture::value_glLineWidth;
inline auto& glLinkProgram = mwrap_glad_capture::value_glLinkProgram;
inline auto& glLogicOp = mwrap_glad_capture::value_glLogicOp;
inline auto& glMapBuffer = mwrap_glad_capture::value_glMapBuffer;
inline auto& glMapBufferRange = mwrap_glad_capture::value_glMapBufferRange;
inline auto& glMinSampleShading = mwrap_glad_capture::value_glMinSampleShading;
inline auto& glMultiDrawArrays = mwrap_glad_capture::value_glMultiDrawArrays;
inline auto& glMultiDrawElements = mwrap_glad_capture::value_glMultiDrawElements;
inline auto& glMultiDrawElementsBaseVertex = mwrap_glad_capture::value_glMultiDrawElementsBaseVertex;
inline auto& glMultiTexCoordP1ui = mwrap_glad_capture::value_glMultiTexCoordP1ui;
inline auto& glMultiTexCoordP1uiv = mwrap_glad_capture::value_glMultiTexCoordP1uiv;
inline auto& glMultiTexCoordP2ui = mwrap_glad_capture::value_glMultiTexCoordP2ui;
inline auto& glMultiTexCoordP2uiv = mwrap_glad_capture::value_glMultiTexCoordP2uiv;
inline auto& glMultiTexCoordP3ui = mwrap_glad_capture::value_glMultiTexCoordP3ui;
inline auto& glMultiTexCoordP3uiv = mwrap_glad_capture::value_glMultiTexCoordP3uiv;
inline auto& glMultiTexCoordP4ui = mwrap_glad_capture::value_glMultiTexCoordP4ui;
inline auto& glMultiTexCoordP4uiv = mwrap_glad_capture::value_glMultiTexCoordP4uiv;
inline auto& glNormalP3ui = mwrap_glad_capture::value_glNormalP3ui;
inline auto& glNormalP3uiv = mwrap_glad_capture::value_glNormalP3uiv;
inline auto& glPatchParameterfv = mwrap_glad_capture::value_glPatchParameterfv;
inline auto& glPatchParameteri = mwrap_glad_capture::value_glPatchParameteri;
inline auto& glPauseTransformFeedback = mwrap_glad_capture::value_glPauseTransformFeedback;
inline auto& glPixelStoref = mwrap_glad_capture::value_glPixelStoref;
inline auto& glPixelStorei = mwrap_glad_capture::value_glPixelStorei;
inline auto& glPointParameterf = mwrap_glad_capture::value_glPointParameterf;
inline auto& glPointParameterfv = mwrap_glad_capture::value_glPointParameterfv;
inline auto& glPointParameteri = mwrap_glad_capture::value_glPointParameteri;
inline auto& glPointParameteriv = mwrap_glad_capture::value_glPointParameteriv;
inline auto& glPointSize = mwrap_glad_capture::value_glPointSize;
inline auto& glPolygonMode = mwrap_glad_capture::value_glPolygonMode;
inline auto& glPolygonOffset = mwrap_glad_capture::value_glPolygonOffset;
inline auto& glPrimitiveRestartIndex = mwrap_glad_capture::value_glPrimitiveRestartIndex;
inline auto& glProgramBinary = mwrap_glad_capture::value_glProgramBinary;
inline auto& glProgramParameteri = mwrap_glad_capture::value_glProgramParameteri;
inline auto& glProgramUniform1d = mwrap_glad_capture::value_glProgramUniform1d;
inline auto& glProgramUniform1dv = mwrap_glad_capture::value_glProgramUniform1dv;
inline auto& glProgramUniform1f = mwrap_glad_capture::value_glProgramUniform1f;
inline auto& glProgramUniform1fv = mwrap_glad_capture::value_glProgramUniform1fv;
inline auto& glProgramUniform1i = mwrap_glad_capture::value_glProgramUniform1i;
inline auto& glProgramUniform1iv = mwrap_glad_capture::value_glProgramUniform1iv;
inline auto& glProgramUniform1ui = mwrap_glad_capture::value_glProgramUniform1ui;
inline auto& glProgramUniform1uiv = mwrap_glad_capture::value_glProgramUniform1uiv;
inline auto& glProgramUniform2d = mwrap_glad_capture::value_glProgramUniform2d;
inline auto& glProgramUniform2dv = mwrap_glad_capture::value_glProgramUniform2dv;
inline auto& glProgramUniform2f = mwrap_glad_capture::value_glProgramUniform2f;
inline auto& glProgramUniform2fv = mwrap_glad_capture::value_glProgramUniform2fv;
inline auto& glProgramUniform2i = mwrap_glad_capture::value_glProgramUniform2i;
inline auto& glProgramUniform2iv = mwrap_glad_capture::value_glProgramUniform2iv;
inline auto& glProgramUniform2ui = mwrap_glad_capture::value_glProgramUniform2ui;
inline auto& glProgramUniform2uiv = mwrap_glad_capture::value_glProgramUniform2uiv;
inline auto& glProgramUniform3d = mwrap_glad_capture::value_glProgramUniform3d;
inline auto& glProgramUniform3dv = mwrap_glad_capture::value_glProgramUniform3dv;
inline auto& glProgramUniform3f = mwrap_glad_capture::value_glProgramUniform3f;
inline auto& glProgramUniform3fv = mwrap_glad_capture::value_glProgramUniform3fv;
inline auto& glProgramUniform3i = mwrap_glad_capture::value_glProgramUniform3i;
inline auto& glProgramUniform3iv = mwrap_glad_capture::value_glProgramUniform3iv;
inline auto& glProgramUniform3ui = mwrap_glad_capture::value_glProgramUniform3ui;
inline auto& glProgramUniform3uiv = mwrap_glad_capture::value_glProgramUniform3uiv;
inline auto& glProgramUniform4d = mwrap_glad_capture::value_glProgramUniform4d;
inline auto& glProgramUniform4dv = mwrap_glad_capture::value_glProgramUniform4dv;
inline auto& glProgramUniform4f = mwrap_glad_capture::value_glProgramUniform4f;
inline auto& glProgramUniform4fv = mwrap_glad_capture::value_glProgramUniform4fv;
inline auto& glProgramUniform4i = mwrap_glad_capture::value_glProgramUniform4i;
inline auto& glProgramUniform4iv = mwrap_glad_capture::value_glProgramUniform4iv;
inline auto& glProgramUniform4ui = mwrap_glad_capture::value_glProgramUniform4ui;
inline auto& glProgramUniform4uiv = mwrap_glad_capture::value_glProgramUniform4uiv;
inline auto& glProgramUniformMatrix2dv = mwrap_glad_capture::value_glProgramUniformMatrix2dv;
inline auto& glProgramUniformMatrix2fv = mwrap_glad_capture::value_glProgramUniformMatrix2fv;
inline auto& glProgramUniformMatrix2x3dv = mwrap_glad_capture::value_glProgramUniformMatrix2x3dv;
inline auto& glProgramUniformMatrix2x3fv = mwrap_glad_capture::value_glProgramUniformMatrix2x3fv;
inline auto& glProgramUniformMatrix2x4dv = mwrap_glad_capture::value_glProgramUniformMatrix2x4dv;
inline auto& glProgramUniformMatrix2x4fv = mwrap_glad_capture::value_glProgramUniformMatrix2x4fv;
inline auto& glProgramUniformMatrix3dv = mwrap_glad_capture::value_glProgramUniformMatrix3dv;
inline auto& glProgramUniformMatrix3fv = mwrap_glad_capture::value_glProgramUniformMatrix3fv;
inline auto& glProgramUniformMatrix3x2dv = mwrap_glad_capture::value_glProgramUniformMatrix3x2dv;
inline auto& glProgramUniformMatrix3x2fv = mwrap_glad_capture::value_glProgramUniformMatrix3x2fv;
inline auto& glProgramUniformMatrix3x4dv = mwrap_glad_capture::value_glProgramUniformMatrix3x4dv;
inline auto& glProgramUniformMatrix3x4fv = mwrap_glad_capture::value_glProgramUniformMatrix3x4fv;
inline auto& glProgramUniformMatrix4dv = mwrap_glad_capture::value_glProgramUniformMatrix4dv;
inline auto& glProgramUniformMatrix4fv = mwrap_glad_capture::value_glProgramUniformMatrix4fv;
inline auto& glProgramUniformMatrix4x2dv = mwrap_glad_capture::value_glProgramUniformMatrix4x2dv;
inline auto& glProgramUniformMatrix4x2fv = mwrap_glad_capture::value_glProgramUniformMatrix4x2fv;
inline auto& glProgramUniformMatrix4x3dv = mwrap_glad_capture::value_glProgramUniformMatrix4x3dv;
inline auto& glProgramUniformMatrix4x3fv = mwrap_glad_capture::value_glProgramUniformMatrix4x3fv;
inline auto& glProvokingVertex = mwrap_glad_capture::value_glProvokingVertex;
inline auto& glQueryCounter = mwrap_glad_capture::value_glQueryCounter;
inline auto& glReadBuffer = mwrap_glad_capture::value_glReadBuffer;
inline auto& glReadPixels = mwrap_glad_capture::value_glReadPixels;
inline auto& glReleaseShaderCompiler = mwrap_glad_capture::value_glReleaseShaderCompiler;
inline auto& glRenderbufferStorage = mwrap_glad_capture::value_glRenderbufferStorage;
inline auto& glRenderbufferStorageMultisample = mwrap_glad_capture::value_glRenderbufferStorageMultisample;
inline auto& glResumeTransformFeedback = mwrap_glad_capture::value_glResumeTransformFeedback;
inline auto& glSampleCoverage = mwrap_glad_capture::value_glSampleCoverage;
inline auto& glSampleMaski = mwrap_glad_capture::value_glSampleMaski;
inline auto& glSamplerParameterIiv = mwrap_glad_capture::value_glSamplerParameterIiv;
inline auto& glSamplerParameterIuiv = mwrap_glad_capture::value_glSamplerParameterIuiv;
inline auto& glSamplerParameterf = mwrap_glad_capture::value_glSamplerParameterf;
inline auto& glSamplerParameterfv = mwrap_glad_capture::value_glSamplerParameterfv;
inline auto& glSamplerParameteri = mwrap_glad_capture::value_glSamplerParameteri;
inline auto& glSamplerParameteriv = mwrap_glad_capture::value_glSamplerParameteriv;
inline auto& glScissor = mwrap_glad_capture::value_glScissor;
inline auto& glScissorArrayv = mwrap_glad_capture::value_glScissorArrayv;
inline auto& glScissorIndexed = mwrap_glad_capture::value_glScissorIndexed;
inline auto& glScissorIndexedv = mwrap_glad_capture::value_glScissorIndexedv;
inline auto& glSecondaryColorP3ui = mwrap_glad_capture::value_glSecondaryColorP3ui;
inline auto& glSecondaryColorP3uiv = mwrap_glad_capture::value_glSecondaryColorP3uiv;
inline auto& glShaderBinary = mwrap_glad_capture::value_glShaderBinary;
inline auto& glShaderSource = mwrap_glad_capture::value_glShaderSource;
inline auto& glStencilFunc = mwrap_glad_capture::value_glStencilFunc;
inline auto& glStencilFuncSeparate = mwrap_glad_capture::value_glStencilFuncSeparate;
inline auto& glStencilMask = mwrap_glad_capture::value_glStencilMask;
inline auto& glStencilMaskSeparate = mwrap_glad_capture::value_glStencilMaskSeparate;
inline auto& glStencilOp = mwrap_glad_capture::value_glStencilOp;
inline auto& glStencilOpSeparate = mwrap_glad_capture::value_glStencilOpSeparate;
inline auto& glTexBuffer = mwrap_glad_capture::value_glTexBuffer;
inline auto& glTexCoordP1ui = mwrap_glad_capture::value_glTexCoordP1ui;
inline auto& glTexCoordP1uiv = mwrap_glad_capture::value_glTexCoordP1uiv;
inline auto& glTexCoordP2ui = mwrap_glad_capture::value_glTexCoordP2ui;
inline auto& glTexCoordP2uiv = mwrap_glad_capture::value_glTexCoordP2uiv;
inline auto& glTexCoordP3ui = mwrap_glad_capture::value_glTexCoordP3ui;
inline auto& glTexCoordP3uiv = mwrap_glad_capture::value_glTexCoordP3uiv;
inline auto& glTexCoordP4ui = mwrap_glad_capture::value_glTexCoordP4ui;
inline auto& glTexCoordP4uiv = mwrap_glad_capture::value_glTexCoordP4uiv;
inline auto& glTexImage1D = mwrap_glad_capture::value_glTexImage1D;
inline auto& glTexImage2D = mwrap_glad_capture::value_glTexImage2D;
inline auto& glTexImage2DMultisample = mwrap_glad_capture::value_glTexImage2DMultisample;
inline auto& glTexImage3D = mwrap_glad_capture::value_glTexImage3D;
inline auto& glTexImage3DMultisample = mwrap_glad_capture::value_glTexImage3DMultisample;
inline auto& glTexParameterIiv = mwrap_glad_capture::value_glTexParameterIiv;
inline auto& glTexParameterIuiv = mwrap_glad_capture::value_glTexParameterIuiv;
inline auto& glTexParameterf = mwrap_glad_capture::value_glTexParameterf;
inline auto& glTexParameterfv = mwrap_glad_capture::value_glTexParameterfv;
inline auto& glTexParameteri = mwrap_glad_capture::value_glTexParameteri;
inline auto& glTexParameteriv = mwrap_glad_capture::value_glTexParameteriv;
inline auto& glTexSubImage1D = mwrap_glad_capture::value_glTexSubImage1D;
inline auto& glTexSubImage2D = mwrap_glad_capture::value_glTexSubImage2D;
inline auto& glTexSubImage3D = mwrap_glad_capture::value_glTexSubImage3D;
inline auto& glTransformFeedbackVaryings = mwrap_glad_capture::value_glTransformFeedbackVaryings;
inline auto& glUniform1d = mwrap_glad_capture::value_glUniform1d;
inline auto& glUniform1dv = mwrap_glad_capture::value_glUniform1dv;
inline auto& glUniform1f = mwrap_glad_capture::value_glUniform1f;
inline auto& glUniform1fv = mwrap_glad_capture::value_glUniform1fv;
inline auto& glUniform1i = mwrap_glad_capture::value_glUniform1i;
inline auto& glUniform1iv = mwrap_glad_capture::value_glUniform1iv;
inline auto& glUniform1ui = mwrap_glad_capture::value_glUniform1ui;
inline auto& glUniform1uiv = mwrap_glad_capture::value_glUniform1uiv;
inline auto& glUniform2d = mwrap_glad_capture::value_glUniform2d;
inline auto& glUniform2dv = mwrap_glad_capture::value_glUniform2dv;
inline auto& glUniform2f = mwrap_glad_capture::value_glUniform2f;
inline auto& glUniform2fv = mwrap_glad_capture::value_glUniform2fv;
inline auto& glUniform2i = mwrap_glad_capture::value_glUniform2i;
inline auto& glUniform2iv = mwrap_glad_capture::value_glUniform2iv;
inline auto& glUniform2ui = mwrap_glad_capture::value_glUniform2ui;
inline auto& glUniform2uiv = mwrap_glad_capture::value_glUniform2uiv;
inline auto& glUniform3d = mwrap_glad_capture::value_glUniform3d;
inline auto& glUniform3dv = mwrap_glad_capture::value_glUniform3dv;
inline auto& glUniform3f = mwrap_glad_capture::value_glUniform3f;
inline auto& glUniform3fv = mwrap_glad_capture::value_glUniform3fv;
inline auto& glUniform3i = mwrap_glad_capture::value_glUniform3i;
inline auto& glUniform3iv = mwrap_glad_capture::value_glUniform3iv;
inline auto& glUniform3ui = mwrap_glad_capture::value_glUniform3ui;
inline auto& glUniform3uiv = mwrap_glad_capture::value_glUniform3uiv;
inline auto& glUniform4d = mwrap_glad_capture::value_glUniform4d;
inline auto& glUniform4dv = mwrap_glad_capture::value_glUniform4dv;
inline auto& glUniform4f = mwrap_glad_capture::value_glUniform4f;
inline auto& glUniform4fv = mwrap_glad_capture::value_glUniform4fv;
inline auto& glUniform4i = mwrap_glad_capture::value_glUniform4i;
inline auto& glUniform4iv = mwrap_glad_capture::value_glUniform4iv;
inline auto& glUniform4ui = mwrap_glad_capture::value_glUniform4ui;
inline auto& glUniform4uiv = mwrap_glad_capture::value_glUniform4uiv;
inline auto& glUniformBlockBinding = mwrap_glad_capture::value_glUniformBlockBinding;
inline auto& glUniformMatrix2dv = mwrap_glad_capture::value_glUniformMatrix2dv;
inline auto& glUniformMatrix2fv = mwrap_glad_capture::value_glUniformMatrix2fv;
inline auto& glUniformMatrix2x3dv = mwrap_glad_capture::value_glUniformMatrix2x3dv;
inline auto& glUniformMatrix2x3fv = mwrap_glad_capture::value_glUniformMatrix2x3fv;
inline auto& glUniformMatrix2x4dv = mwrap_glad_capture::value_glUniformMatrix2x4dv;
inline auto& glUniformMatrix2x4fv = mwrap_glad_capture::value_glUniformMatrix2x4fv;
inline auto& glUniformMatrix3dv = mwrap_glad_capture::value_glUniformMatrix3dv;
inline auto& glUniformMatrix3fv = mwrap_glad_capture::value_glUniformMatrix3fv;
inline auto& glUniformMatrix3x2dv = mwrap_glad_capture::value_glUniformMatrix3x2dv;
inline auto& glUniformMatrix3x2fv = mwrap_glad_capture::value_glUniformMatrix3x2fv;
inline auto& glUniformMatrix3x4dv = mwrap_glad_capture::value_glUniformMatrix3x4dv;
inline auto& glUniformMatrix3x4fv = mwrap_glad_capture::value_glUniformMatrix3x4fv;
inline auto& glUniformMatrix4dv = mwrap_glad_capture::value_glUniformMatrix4dv;
inline auto& glUniformMatrix4fv = mwrap_glad_capture::value_glUniformMatrix4fv;
inline auto& glUniformMatrix4x2dv = mwrap_glad_capture::value_glUniformMatrix4x2dv;
inline auto& glUniformMatrix4x2fv = mwrap_glad_capture::value_glUniformMatrix4x2fv;
inline auto& glUniformMatrix4x3dv = mwrap_glad_capture::value_glUniformMatrix4x3dv;
inline auto& glUniformMatrix4x3fv = mwrap_glad_capture::value_glUniformMatrix4x3fv;
inline auto& glUniformSubroutinesuiv = mwrap_glad_capture::value_glUniformSubroutinesuiv;
inline auto& glUnmapBuffer = mwrap_glad_capture::value_glUnmapBuffer;
inline auto& glUseProgram = mwrap_glad_capture::value_glUseProgram;
inline auto& glUseProgramStages = mwrap_glad_capture::value_glUseProgramStages;
inline auto& glValidateProgram = mwrap_glad_capture::value_glValidateProgram;
inline auto& glValidateProgramPipeline = mwrap_glad_capture::value_glValidateProgramPipeline;
inline auto& glVertexAttrib1d = mwrap_glad_capture::value_glVertexAttrib1d;
inline auto& glVertexAttrib1dv = mwrap_glad_capture::value_glVertexAttrib1dv;
inline auto& glVertexAttrib1f = mwrap_glad_capture::value_glVertexAttrib1f;
inline auto& glVertexAttrib1fv = mwrap_glad_capture::value_glVertexAttrib1fv;
inline auto& glVertexAttrib1s = mwrap_glad_capture::value_glVertexAttrib1s;
inline auto& glVertexAttrib1sv = mwrap_glad_capture::value_glVertexAttrib1sv;
inline auto& glVertexAttrib2d = mwrap_glad_capture::value_glVertexAttrib2d;
inline auto& glVertexAttrib2dv = mwrap_glad_capture::value_glVertexAttrib2dv;
inline auto& glVertexAttrib2f = mwrap_glad_capture::value_glVertexAttrib2f;
inline auto& glVertexAttrib2fv = mwrap_glad_capture::value_glVertexAttrib2fv;
inline auto& glVertexAttrib2s = mwrap_glad_capture::value_glVertexAttrib2s;
inline auto& glVertexAttrib2sv = mwrap_glad_capture::value_glVertexAttrib2sv;
inline auto& glVertexAttrib3d = mwrap_glad_capture::value_glVertexAttrib3d;
inline auto& glVertexAttrib3dv = mwrap_glad_capture::value_glVertexAttrib3dv;
inline auto& glVertexAttrib3f = mwrap_glad_capture::value_glVertexAttrib3f;
inline auto& glVertexAttrib3fv = mwrap_glad_capture::value_glVertexAttrib3fv;
inline auto& glVertexAttrib3s = mwrap_glad_capture::value_glVertexAttrib3s;
inline auto& glVertexAttrib3sv = mwrap_glad_capture::value_glVertexAttrib3sv;
inline auto& glVertexAttrib4Nbv = mwrap_glad_capture::value_glVertexAttrib4Nbv;
inline auto& glVertexAttrib4Niv = mwrap_glad_capture::value_glVertexAttrib4Niv;
inline auto& glVertexAttrib4Nsv = mwrap_glad_capture::value_glVertexAttrib4Nsv;
inline auto& glVertexAttrib4Nub = mwrap_glad_capture::value_glVertexAttrib4Nub;
inline auto& glVertexAttrib4Nubv = mwrap_glad_capture::value_glVertexAttrib4Nubv;
inline auto& glVertexAttrib4Nuiv = mwrap_glad_capture::value_glVertexAttrib4Nuiv;
inline auto& glVertexAttrib4Nusv = mwrap_glad_capture::value_glVertexAttrib4Nusv;
inline auto& glVertexAttrib4bv = mwrap_glad_capture::value_glVertexAttrib4bv;
inline auto& glVertexAttrib4d = mwrap_glad_capture::value_glVertexAttrib4d;
inline auto& glVertexAttrib4dv = mwrap_glad_capture::value_glVertexAttrib4dv;
inline auto& glVertexAttrib4f = mwrap_glad_capture::value_glVertexAttrib4f;
inline auto& glVertexAttrib4fv = mwrap_glad_capture::value_glVertexAttrib4fv;
inline auto& glVertexAttrib4iv = mwrap_glad_capture::value_glVertexAttrib4iv;
inline auto& glVertexAttrib4s = mwrap_glad_capture::value_glVertexAttrib4s;
inline auto& glVertexAttrib4sv = mwrap_glad_capture::value_glVertexAttrib4sv;
inline auto& glVertexAttrib4ubv = mwrap_glad_capture::value_glVertexAttrib4ubv;
inline auto& glVertexAttrib4uiv = mwrap_glad_capture::value_glVertexAttrib4uiv;
inline auto& glVertexAttrib4usv = mwrap_glad_capture::value_glVertexAttrib4usv;
inline auto& glVertexAttribDivisor = mwrap_glad_capture::value_glVertexAttribDivisor;
inline auto& glVertexAttribI1i = mwrap_glad_capture::value_glVertexAttribI1i;
inline auto& glVertexAttribI1iv = mwrap_glad_capture::value_glVertexAttribI1iv;
inline auto& glVertexAttribI1ui = mwrap_glad_capture::value_glVertexAttribI1ui;
inline auto& glVertexAttribI1uiv = mwrap_glad_capture::value_glVertexAttribI1uiv;
inline auto& glVertexAttribI2i = mwrap_glad_capture::value_glVertexAttribI2i;
inline auto& glVertexAttribI2iv = mwrap_glad_capture::value_glVertexAttribI2iv;
inline auto& glVertexAttribI2ui = mwrap_glad_capture::value_glVertexAttribI2ui;
inline auto& glVertexAttribI2uiv = mwrap_glad_capture::value_glVertexAttribI2uiv;
inline auto& glVertexAttribI3i = mwrap_glad_capture::value_glVertexAttribI3i;
inline auto& glVertexAttribI3iv = mwrap_glad_capture::value_glVertexAttribI3iv;
inline auto& glVertexAttribI3ui = mwrap_glad_capture::value_glVertexAttribI3ui;
inline auto& glVertexAttribI3uiv = mwrap_glad_capture::value_glVertexAttribI3uiv;
inline auto& glVertexAttribI4bv = mwrap_glad_capture::value_glVertexAttribI4bv;
inline auto& glVertexAttribI4i = mwrap_glad_capture::value_glVertexAttribI4i;
inline auto& glVertexAttribI4iv = mwrap_glad_capture::value_glVertexAttribI4iv;
inline auto& glVertexAttribI4sv = mwrap_glad_capture::value_glVertexAttribI4sv;
inline auto& glVertexAttribI4ubv = mwrap_glad_capture::value_glVertexAttribI4ubv;
inline auto& glVertexAttribI4ui = mwrap_glad_capture::value_glVertexAttribI4ui;
inline auto& glVertexAttribI4uiv = mwrap_glad_capture::value_glVertexAttribI4uiv;
inline auto& glVertexAttribI4usv = mwrap_glad_capture::value_glVertexAttribI4usv;
inline auto& glVertexAttribIPointer = mwrap_glad_capture::value_glVertexAttribIPointer;
inline auto& glVertexAttribL1d = mwrap_glad_capture::value_glVertexAttribL1d;
inline auto& glVertexAttribL1dv = mwrap_glad_capture::value_glVertexAttribL1dv;
inline auto& glVertexAttribL2d = mwrap_glad_capture::value_glVertexAttribL2d;
inline auto& glVertexAttribL2dv = mwrap_glad_capture::value_glVertexAttribL2dv;
inline auto& glVertexAttribL3d = mwrap_glad_capture::value_glVertexAttribL3d;
inline auto& glVertexAttribL3dv = mwrap_glad_capture::value_glVertexAttribL3dv;
inline auto& glVertexAttribL4d = mwrap_glad_capture::value_glVertexAttribL4d;
inline auto& glVertexAttribL4dv = mwrap_glad_capture::value_glVertexAttribL4dv;
inline auto& glVertexAttribLPointer = mwrap_glad_capture::value_glVertexAttribLPointer;
inline auto& glVertexAttribP1ui = mwrap_glad_capture::value_glVertexAttribP1ui;
inline auto& glVertexAttribP1uiv = mwrap_glad_capture::value_glVertexAttribP1uiv;
inline auto& glVertexAttribP2ui = mwrap_glad_capture::value_glVertexAttribP2ui;
inline auto& glVertexAttribP2uiv = mwrap_glad_capture::value_glVertexAttribP2uiv;
inline auto& glVertexAttribP3ui = mwrap_glad_capture::value_glVertexAttribP3ui;
inline auto& glVertexAttribP3uiv = mwrap_glad_capture::value_glVertexAttribP3uiv;
inline auto& glVertexAttribP4ui = mwrap_glad_capture::value_glVertexAttribP4ui;
inline auto& glVertexAttribP4uiv = mwrap_glad_capture::value_glVertexAttribP4uiv;
inline auto& glVertexAttribPointer = mwrap_glad_capture::value_glVertexAttribPointer;
inline auto& glVertexP2ui = mwrap_glad_capture::value_glVertexP2ui;
inline auto& glVertexP2uiv = mwrap_glad_capture::value_glVertexP2uiv;
inline auto& glVertexP3ui = mwrap_glad_capture::value_glVertexP3ui;
inline auto& glVertexP3uiv = mwrap_glad_capture::value_glVertexP3uiv;
inline auto& glVertexP4ui = mwrap_glad_capture::value_glVertexP4ui;
inline auto& glVertexP4uiv = mwrap_glad_capture::value_glVertexP4uiv;
inline auto& glViewport = mwrap_glad_capture::value_glViewport;
inline auto& glViewportArrayv = mwrap_glad_capture::value_glViewportArrayv;
inline auto& glViewportIndexedf = mwrap_glad_capture::value_glViewportIndexedf;
inline auto& glViewportIndexedfv = mwrap_glad_capture::value_glViewportIndexedfv;
inline auto& glWaitSync = mwrap_glad_capture::value_glWaitSync;
}  // namespace mcpplibs::mwrap::glad::macros
