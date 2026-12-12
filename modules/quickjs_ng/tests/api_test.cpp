// The QuickJS-ng embedding API through the module: runtimes and contexts,
// evaluation, C functions (the adapted JS_NewCFunction), exceptions, JSON,
// promises and the job queue, ES modules through a loader, classes with
// opaque data and a finalizer, property tables built with JS_CFUNC_DEF in a
// constant-initialised array — spelled as quickjs.h documents them.

#include <cstdint>  // int32_t, int64_t, the C library's

import std;
import mcpplibs.mwrap.quickjs_ng;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

using namespace mcpplibs::mwrap::quickjs_ng;          // the static inline API, adapted
using namespace mcpplibs::mwrap::quickjs_ng::macros;  // JS_UNDEFINED, JS_EVAL_TYPE_GLOBAL …

namespace {

struct Engine {
    JSRuntime* rt = JS_NewRuntime();
    JSContext* ctx = JS_NewContext(rt);
    ~Engine() {
        JS_FreeContext(ctx);
        JS_FreeRuntime(rt);
    }
    Engine() = default;
    Engine(const Engine&) = delete;
    Engine& operator=(const Engine&) = delete;

    JSValue eval(std::string_view code, int flags = JS_EVAL_TYPE_GLOBAL, const char* file = "<test>") {
        const std::string text(code);
        return JS_Eval(ctx, text.c_str(), text.size(), file, flags);
    }
    std::string string(JSValue v) {
        const char* s = JS_ToCString(ctx, v);
        std::string out = s ? s : "<null>";
        JS_FreeCString(ctx, s);
        return out;
    }
    std::string exception() {
        JSValue e = JS_GetException(ctx);
        std::string out = string(e);
        JS_FreeValue(ctx, e);
        return out;
    }
};

JSValue add(JSContext* ctx, JSValueConst, int argc, JSValueConst* argv) {
    int64_t a = 0, b = 0;
    if (argc < 2 || JS_ToInt64(ctx, &a, argv[0]) || JS_ToInt64(ctx, &b, argv[1])) return JS_ThrowTypeError(ctx, "add(a, b) takes two numbers");
    return JS_NewInt64(ctx, a + b);
}

JSValue twice(JSContext* ctx, JSValueConst, int, JSValueConst* argv) {
    int32_t n = 0;
    JS_ToInt32(ctx, &n, argv[0]);
    return JS_NewInt32(ctx, n * 2);
}

constexpr JSCFunctionListEntry math_table[] = {
    JS_CFUNC_DEF("twice", 1, twice),
    JS_PROP_INT32_DEF("answer", 42, JS_PROP_CONFIGURABLE),
    JS_PROP_STRING_DEF("name", "maths", JS_PROP_CONFIGURABLE),
};

JSClassID point_class = 0;
int finalized = 0;
struct Point {
    double x, y;
};
void point_finalizer(JSRuntime*, JSValueConst v) {
    delete static_cast<Point*>(JS_GetOpaque(v, point_class));
    ++finalized;
}

}  // namespace

UTest api_evaluate_and_convert{"evaluate and convert", tag{"api"}, [] {
    Engine e;
    JSValue v = e.eval("[1, 2, 3].map(x => x * 2).join('-')");
    expect(fatal(JS_IsString(v)));
    expect(eq(e.string(v), "2-4-6"));
    JS_FreeValue(e.ctx, v);
    v = e.eval("6 * 7");
    int32_t n = 0;
    expect(eq(JS_ToInt32(e.ctx, &n, v), 0));
    expect(eq(n, 42));
    expect(JS_IsNumber(v));
    expect(eq(JS_VALUE_GET_TAG(v), JS_TAG_INT));
    expect(JS_IsUndefined(JS_UNDEFINED) && JS_IsNull(JS_NULL) && JS_IsBool(JS_TRUE));
}};

UTest api_c_functions_and_exceptions{"c functions and exceptions", tag{"api"}, [] {
    Engine e;
    JSValue global = JS_GetGlobalObject(e.ctx);
    JS_SetPropertyStr(e.ctx, global, "add", JS_NewCFunction(e.ctx, add, "add", 2));
    JSValue v = e.eval("add(40, 2)");
    expect(eq(e.string(v), "42"));
    JS_FreeValue(e.ctx, v);
    v = e.eval("add('x')");
    expect(fatal(JS_IsException(v)));
    expect(eq(e.exception(), "TypeError: add(a, b) takes two numbers"));
    v = e.eval("throw new RangeError('out of range')");
    expect(fatal(JS_IsException(v)));
    expect(eq(e.exception(), "RangeError: out of range"));
    v = e.eval("let = ;");
    expect(fatal(JS_IsException(v)));
    expect(ne(e.exception().find("SyntaxError"), std::string::npos));
    JS_FreeValue(e.ctx, global);
}};

UTest api_property_tables_from_constant_initialisers{"property tables from constant initialisers", tag{"api"}, [] {
    Engine e;
    JSValue global = JS_GetGlobalObject(e.ctx);
    JSValue maths = JS_NewObject(e.ctx);
    expect(fatal(eq(JS_SetPropertyFunctionList(e.ctx, maths, math_table, 3), 0)));
    JS_SetPropertyStr(e.ctx, global, "maths", maths);
    JSValue v = e.eval("`${maths.name}: ${maths.twice(maths.answer)}`");
    expect(eq(e.string(v), "maths: 84"));
    JS_FreeValue(e.ctx, v);
    JS_FreeValue(e.ctx, global);
}};

UTest api_json_promises_and_jobs{"json promises and jobs", tag{"api"}, [] {
    Engine e;
    const std::string_view json = R"({"a": [1, 2], "b": "c"})";
    JSValue parsed = JS_ParseJSON(e.ctx, json.data(), json.size(), "<json>");
    expect(fatal(!(JS_IsException(parsed))));
    JSValue text = JS_JSONStringify(e.ctx, parsed, JS_UNDEFINED, JS_UNDEFINED);
    expect(eq(e.string(text), R"({"a":[1,2],"b":"c"})"));
    JS_FreeValue(e.ctx, text);
    JS_FreeValue(e.ctx, parsed);

    JSValue p = e.eval("Promise.resolve(20).then(x => x + 1).then(x => x * 2)");
    expect(fatal(JS_IsPromise(p)));
    expect(eq(JS_PromiseState(e.ctx, p), JS_PROMISE_PENDING));
    JSContext* job_ctx = nullptr;
    while (JS_IsJobPending(e.rt)) expect(fatal(ge(JS_ExecutePendingJob(e.rt, &job_ctx), 0)));
    expect(eq(JS_PromiseState(e.ctx, p), JS_PROMISE_FULFILLED));
    JSValue r = JS_PromiseResult(e.ctx, p);
    expect(eq(e.string(r), "42"));
    JS_FreeValue(e.ctx, r);
    JS_FreeValue(e.ctx, p);
}};

UTest api_modules_through_a_loader{"modules through a loader", tag{"api"}, [] {
    Engine e;
    JS_SetModuleLoaderFunc(
        e.rt, nullptr,
        [](JSContext* ctx, const char* name, void*) -> JSModuleDef* {
            if (std::string_view(name) != "maths") return nullptr;
            constexpr std::string_view source = "export const square = x => x * x;";
            JSValue m = JS_Eval(ctx, source.data(), source.size(), name, JS_EVAL_TYPE_MODULE | JS_EVAL_FLAG_COMPILE_ONLY);
            if (JS_IsException(m)) return nullptr;
            auto* def = static_cast<JSModuleDef*>(JS_VALUE_GET_PTR(m));
            JS_FreeValue(ctx, m);
            return def;
        },
        nullptr);
    JSValue result = e.eval("import { square } from 'maths'; globalThis.out = square(12);", JS_EVAL_TYPE_MODULE, "<main>");
    expect(fatal(!(JS_IsException(result)))) << e.exception();
    JSContext* job_ctx = nullptr;
    while (JS_IsJobPending(e.rt)) JS_ExecutePendingJob(e.rt, &job_ctx);
    JS_FreeValue(e.ctx, result);
    JSValue out = e.eval("out");
    expect(eq(e.string(out), "144"));
    JS_FreeValue(e.ctx, out);
}};

UTest api_classes_with_opaque_data_and_finalizers{"classes with opaque data and finalizers", tag{"api"}, [] {
    finalized = 0;
    {
        Engine e;
        JS_NewClassID(e.rt, &point_class);
        JSClassDef def{};
        def.class_name = "Point";
        def.finalizer = point_finalizer;
        expect(fatal(eq(JS_NewClass(e.rt, point_class, &def), 0)));
        JSValue obj = JS_NewObjectClass(e.ctx, static_cast<int>(point_class));
        JS_SetOpaque(obj, new Point{3, 4});
        auto* p = static_cast<Point*>(JS_GetOpaque2(e.ctx, obj, point_class));
        expect(fatal(ne(p, nullptr)));
        expect(near(std::hypot(p->x, p->y), 5.0, 1e-9));
        JS_FreeValue(e.ctx, obj);
    }
    expect(eq(finalized, 1));
}};

UTest api_version{"version", tag{"api"}, [] {
    expect(eq(std::string_view(JS_GetVersion()), "0.17.0"));
    expect(eq(QJS_VERSION_MAJOR, 0));
    expect(eq(QJS_VERSION_MINOR, 17));
}};
