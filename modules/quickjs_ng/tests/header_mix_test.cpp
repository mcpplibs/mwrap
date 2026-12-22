// The raw header and the import in one translation unit (the side header
// first, the canonical order): the module's names are the very same
// entities; the macros a function cannot be work beside them; the header's
// own values equal the mapped constants. While a header's macro is defined
// it expands even inside a qualified name, so `macros::JS_PROP_C_W_E` is only
// reachable with the macro set aside.
#include <mwrap/quickjs_ng/macros.hpp>

import std;
import mcpplibs.mwrap.quickjs_ng;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

namespace {
constexpr int raw_cwe = JS_PROP_C_W_E, raw_module = JS_EVAL_TYPE_MODULE;
JSValue header_undefined() { return JS_UNDEFINED; }  // the header's, a call in C++
JSValue header_exception() { return JS_EXCEPTION; }
}  // namespace

#pragma push_macro("JS_PROP_C_W_E")
#pragma push_macro("JS_EVAL_TYPE_MODULE")
#pragma push_macro("JS_UNDEFINED")
#pragma push_macro("JS_EXCEPTION")
#undef JS_PROP_C_W_E
#undef JS_EVAL_TYPE_MODULE
#undef JS_UNDEFINED
#undef JS_EXCEPTION
static_assert(mcpplibs::mwrap::quickjs_ng::macros::JS_PROP_C_W_E == raw_cwe);
static_assert(mcpplibs::mwrap::quickjs_ng::macros::JS_EVAL_TYPE_MODULE == raw_module);
constexpr JSValue mapped_undefined = mcpplibs::mwrap::quickjs_ng::macros::JS_UNDEFINED, mapped_exception = mcpplibs::mwrap::quickjs_ng::macros::JS_EXCEPTION;
#pragma pop_macro("JS_EXCEPTION")
#pragma pop_macro("JS_UNDEFINED")
#pragma pop_macro("JS_EVAL_TYPE_MODULE")
#pragma pop_macro("JS_PROP_C_W_E")

// Two values of no object, by the header's own accessors: the same tag and number, whichever way a value holds them.
bool same(JSValue one, JSValue other) { return JS_VALUE_GET_TAG(one) == JS_VALUE_GET_TAG(other) && JS_VALUE_GET_INT(one) == JS_VALUE_GET_INT(other); }

UTest header_mix_same_entities_and_values{"same entities and values", tag{"header mix"}, [] {
    static_assert(std::is_same_v<decltype(&::JS_NewRuntime), JSRuntime* (*)()>);
    static_assert(std::is_same_v<JSCFunctionListEntry, ::JSCFunctionListEntry>);
    expect(same(header_undefined(), mapped_undefined));
    expect(same(header_exception(), mapped_exception));
    // The adapted static inline functions agree with the header's own.
    JSRuntime* rt = JS_NewRuntime();
    JSContext* ctx = JS_NewContext(rt);
    JSValue a = mcpplibs::mwrap::quickjs_ng::JS_NewInt32(ctx, 7), b = ::JS_NewInt32(ctx, 7);
    expect(same(a, b));
    JSValue s = ::JS_NewString(ctx, "x"), t = ::JS_NewString(ctx, "y");
    JS_FreeValues(ctx, s, t);  // the variadic macro
    JS_FreeContext(ctx);
    JS_FreeRuntime(rt);
}};
