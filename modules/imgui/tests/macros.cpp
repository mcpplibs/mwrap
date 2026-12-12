import mcpplibs.mwrap.imgui;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;
namespace macros = mcpplibs::mwrap::imgui::macros;

UTest imgui_macros{"the imgui macros", tag{"macros"}, [] { static_assert(macros::IMGUI_VERSION_NUM == 19280); expect(eq(macros::IMGUI_VERSION[0], '1')); 
}};
