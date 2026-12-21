// mcpplibs.mwrap.clipper2.usingz — what Clipper2Z adds (feature clipper2-usingz, upstream's USINGZ): the z coordinate's
// type, the callbacks that give an intersection's z, and paths made with z. compat.clipper2/usingz defines USINGZ for
// every unit that sees the headers, so Point64 and PointD carry z in the whole program.
module;
#include <clipper2/clipper.h>

export module mcpplibs.mwrap.clipper2.usingz;

export import mcpplibs.mwrap.clipper2;

export namespace Clipper2Lib {
// types
using ::Clipper2Lib::ZCallback64;
using ::Clipper2Lib::ZCallbackD;
using ::Clipper2Lib::z_type;
// functions
using ::Clipper2Lib::MakePathZ;
using ::Clipper2Lib::MakePathZD;
}
