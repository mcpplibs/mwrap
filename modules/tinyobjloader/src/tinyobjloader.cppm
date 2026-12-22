// mcpplibs.mwrap.tinyobjloader — Wavefront .obj/.mtl loader as a C++ module. Every exported name is
// the upstream global, unchanged.
module;
#include <tiny_obj_loader.h>

export module mcpplibs.mwrap.tinyobjloader;

export namespace tinyobj {
// types
using ::tinyobj::ArenaAllocator;
using ::tinyobj::MaterialFileReader;
using ::tinyobj::MaterialReader;
using ::tinyobj::MaterialStreamReader;
using ::tinyobj::ObjReader;
using ::tinyobj::ObjReaderConfig;
using ::tinyobj::OptAttrib;
using ::tinyobj::OptLoadConfig;
using ::tinyobj::OptResult;
using ::tinyobj::OptShapeRange;
using ::tinyobj::TypedArray;
using ::tinyobj::arena_adapter;
using ::tinyobj::attrib_t;
using ::tinyobj::basic_attrib_t;
using ::tinyobj::basic_lines_t;
using ::tinyobj::basic_mesh_t;
using ::tinyobj::basic_points_t;
using ::tinyobj::basic_shape_t;
using ::tinyobj::basic_skin_weight_t;
using ::tinyobj::basic_tag_t;
using ::tinyobj::callback_t;
using ::tinyobj::index_t;
using ::tinyobj::joint_and_weight_t;
using ::tinyobj::lines_t;
using ::tinyobj::material_t;
using ::tinyobj::mesh_t;
using ::tinyobj::points_t;
using ::tinyobj::real_t;
using ::tinyobj::shape_t;
using ::tinyobj::skin_weight_t;
using ::tinyobj::tag_t;
using ::tinyobj::texture_option_t;
using ::tinyobj::texture_type_t;
// enumerators
using ::tinyobj::TEXTURE_TYPE_CUBE_BACK;
using ::tinyobj::TEXTURE_TYPE_CUBE_BOTTOM;
using ::tinyobj::TEXTURE_TYPE_CUBE_FRONT;
using ::tinyobj::TEXTURE_TYPE_CUBE_LEFT;
using ::tinyobj::TEXTURE_TYPE_CUBE_RIGHT;
using ::tinyobj::TEXTURE_TYPE_CUBE_TOP;
using ::tinyobj::TEXTURE_TYPE_NONE;
using ::tinyobj::TEXTURE_TYPE_SPHERE;
// functions
using ::tinyobj::LoadMtl;
using ::tinyobj::LoadObj;
using ::tinyobj::LoadObjOpt;
using ::tinyobj::LoadObjOptTyped;
using ::tinyobj::LoadObjWithCallback;
using ::tinyobj::ParseTextureNameAndOption;
}
