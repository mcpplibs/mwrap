#include <spirv_reflect.h>

import std;
import mcpplibs.mwrap.spirv_reflect;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest header_mix{"raw <spirv_reflect.h> and module name the same entities", tag{"header mix"}, [] {
    SpvReflectShaderModule mod{};
    expect(eq(::spvReflectCreateShaderModule(0, nullptr, &mod), SPV_REFLECT_RESULT_ERROR_SPIRV_INVALID_CODE_SIZE));
}};
