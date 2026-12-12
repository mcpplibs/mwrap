import mcpplibs.mwrap.godot_cpp.macros;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;
namespace macros = mcpplibs::mwrap::godot_cpp::macros;

UTest godot_cpp_macros{"the godot_cpp macros", tag{"macros"}, [] { static_assert(macros::GODOT_VERSION_MAJOR == 4); static_assert(macros::GODOT_VERSION_MINOR == 7);  
}};
