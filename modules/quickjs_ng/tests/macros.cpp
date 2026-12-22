import std;
import mcpplibs.mwrap.quickjs_ng;
import mcpplibs.mwrap.quickjs_ng.macros;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;
namespace macros = mcpplibs::mwrap::quickjs_ng::macros;
static_assert(macros::JS_NAN_BOXING == (sizeof(void*) == 4));  // quickjs.h boxes a value where a pointer is 32 bits
static_assert(macros::JS_VALUE_GET_TAG(macros::JS_UNDEFINED) == macros::JS_TAG_UNDEFINED);
static_assert(macros::JS_VALUE_GET_TAG(macros::JS_EXCEPTION) == macros::JS_TAG_EXCEPTION);
static_assert(macros::JS_VALUE_GET_BOOL(macros::JS_TRUE) == 1 && macros::JS_VALUE_GET_BOOL(macros::JS_FALSE) == 0);
static_assert(macros::JS_VALUE_GET_INT(macros::JS_MKVAL(macros::JS_TAG_INT, -7)) == -7);
static_assert(macros::JS_VALUE_IS_BOTH_INT(macros::JS_MKVAL(macros::JS_TAG_INT, 1), macros::JS_MKVAL(macros::JS_TAG_INT, 2)));
static_assert(macros::JS_VALUE_IS_NAN(macros::JS_NAN) && !macros::JS_VALUE_IS_NAN(macros::JS_NULL));
static_assert(!macros::JS_VALUE_HAS_REF_COUNT(macros::JS_NULL));
static_assert(macros::JS_TAG_IS_FLOAT64(macros::JS_VALUE_GET_TAG(macros::JS_NAN)) && macros::JS_VALUE_GET_NORM_TAG(macros::JS_NAN) == macros::JS_TAG_FLOAT64);
static_assert(macros::JS_VALUE_GET_NORM_TAG(macros::JS_MKVAL(macros::JS_TAG_INT, 1)) == macros::JS_TAG_INT && !macros::JS_TAG_IS_FLOAT64(macros::JS_TAG_INT));
static_assert(macros::JS_PROP_C_W_E == (macros::JS_PROP_CONFIGURABLE | macros::JS_PROP_WRITABLE | macros::JS_PROP_ENUMERABLE));
static_assert(macros::JS_EVAL_TYPE_MODULE == (1 << 0) && macros::JS_EVAL_FLAG_COMPILE_ONLY == (1 << 5));
static_assert(macros::JS_ATOM_NULL == 0 && macros::JS_INVALID_CLASS_ID == 0);
constexpr auto entry = macros::JS_PROP_INT32_DEF("answer", 42, macros::JS_PROP_C_W_E);
static_assert(entry.def_type == macros::JS_DEF_PROP_INT32 && entry.u.i32 == 42 && entry.prop_flags == macros::JS_PROP_C_W_E);

UTest quickjs_ng_macros{"the quickjs_ng macros", tag{"macros"}, [] { expect(macros::QJS_VERSION_SUFFIX[0] == '\0' && macros::JS_DEFAULT_STACK_SIZE == 1024 * 1024); 
}};

UTest quickjs_ng_values{"a value's parts are read back as the engine made them, whichever way it holds them", tag{"macros"}, [] {
    using namespace mcpplibs::mwrap::quickjs_ng;
    JSRuntime* runtime = JS_NewRuntime();
    JSContext* context = JS_NewContext(runtime);
    for (const double number : {0.5, -0.0, -1.25e300, 5e-324, std::numeric_limits<double>::infinity()}) {
        const JSValue value = JS_NewFloat64(context, number);
        expect(macros::JS_VALUE_GET_NORM_TAG(value) == macros::JS_TAG_FLOAT64 && !macros::JS_VALUE_IS_NAN(value));
        expect(std::bit_cast<std::uint64_t>(macros::JS_VALUE_GET_FLOAT64(value)) == std::bit_cast<std::uint64_t>(number)) << number;
    }
    expect(macros::JS_VALUE_IS_NAN(JS_NewFloat64(context, std::numeric_limits<double>::quiet_NaN())));
    const JSValue object = JS_NewObject(context);
    expect(macros::JS_VALUE_GET_TAG(object) == macros::JS_TAG_OBJECT && macros::JS_VALUE_HAS_REF_COUNT(object));
    const JSValue again = macros::JS_MKPTR(macros::JS_TAG_OBJECT, macros::JS_VALUE_GET_PTR(object));
    expect(JS_SetPropertyStr(context, again, "answer", macros::JS_MKVAL(macros::JS_TAG_INT, 42)) == 1);
    const JSValue answer = JS_GetPropertyStr(context, object, "answer");
    expect(macros::JS_VALUE_GET_INT(answer) == 42) << "the same object by its pointer";
    JS_FreeValue(context, object);
    JS_FreeContext(context);
    JS_FreeRuntime(runtime);
}};
