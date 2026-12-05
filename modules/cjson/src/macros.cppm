// mcpplibs.mwrap.cjson.macros — the macros of <cJSON.h> that are values or computations,
// under their original names in mcpplibs::mwrap::cjson::macros (a named module cannot export
// a macro). The loop cJSON_ArrayForEach stays a macro: <mwrap/cjson/macros.hpp>.
module;
#include <cJSON.h>

namespace mwrap_cjson_capture {
inline constexpr int value_CJSON_VERSION_MAJOR = CJSON_VERSION_MAJOR;
inline constexpr int value_CJSON_VERSION_MINOR = CJSON_VERSION_MINOR;
inline constexpr int value_CJSON_VERSION_PATCH = CJSON_VERSION_PATCH;
inline constexpr int value_cJSON_Invalid = cJSON_Invalid;
inline constexpr int value_cJSON_False = cJSON_False;
inline constexpr int value_cJSON_True = cJSON_True;
inline constexpr int value_cJSON_NULL = cJSON_NULL;
inline constexpr int value_cJSON_Number = cJSON_Number;
inline constexpr int value_cJSON_String = cJSON_String;
inline constexpr int value_cJSON_Array = cJSON_Array;
inline constexpr int value_cJSON_Object = cJSON_Object;
inline constexpr int value_cJSON_Raw = cJSON_Raw;
inline constexpr int value_cJSON_IsReference = cJSON_IsReference;
inline constexpr int value_cJSON_StringIsConst = cJSON_StringIsConst;
inline constexpr int value_CJSON_NESTING_LIMIT = CJSON_NESTING_LIMIT;
inline constexpr int value_CJSON_CIRCULAR_LIMIT = CJSON_CIRCULAR_LIMIT;
}  // namespace mwrap_cjson_capture

#undef CJSON_VERSION_MAJOR
#undef CJSON_VERSION_MINOR
#undef CJSON_VERSION_PATCH
#undef cJSON_Invalid
#undef cJSON_False
#undef cJSON_True
#undef cJSON_NULL
#undef cJSON_Number
#undef cJSON_String
#undef cJSON_Array
#undef cJSON_Object
#undef cJSON_Raw
#undef cJSON_IsReference
#undef cJSON_StringIsConst
#undef CJSON_NESTING_LIMIT
#undef CJSON_CIRCULAR_LIMIT
#undef cJSON_SetIntValue
#undef cJSON_SetNumberValue
#undef cJSON_SetBoolValue

export module mcpplibs.mwrap.cjson.macros;

export namespace mcpplibs::mwrap::cjson::macros {
// Version of the cJSON these declarations are from.
inline constexpr int CJSON_VERSION_MAJOR = mwrap_cjson_capture::value_CJSON_VERSION_MAJOR;
inline constexpr int CJSON_VERSION_MINOR = mwrap_cjson_capture::value_CJSON_VERSION_MINOR;
inline constexpr int CJSON_VERSION_PATCH = mwrap_cjson_capture::value_CJSON_VERSION_PATCH;

// Item types (cJSON::type).
inline constexpr int cJSON_Invalid = mwrap_cjson_capture::value_cJSON_Invalid;
inline constexpr int cJSON_False = mwrap_cjson_capture::value_cJSON_False;
inline constexpr int cJSON_True = mwrap_cjson_capture::value_cJSON_True;
inline constexpr int cJSON_NULL = mwrap_cjson_capture::value_cJSON_NULL;
inline constexpr int cJSON_Number = mwrap_cjson_capture::value_cJSON_Number;
inline constexpr int cJSON_String = mwrap_cjson_capture::value_cJSON_String;
inline constexpr int cJSON_Array = mwrap_cjson_capture::value_cJSON_Array;
inline constexpr int cJSON_Object = mwrap_cjson_capture::value_cJSON_Object;
inline constexpr int cJSON_Raw = mwrap_cjson_capture::value_cJSON_Raw;
inline constexpr int cJSON_IsReference = mwrap_cjson_capture::value_cJSON_IsReference;
inline constexpr int cJSON_StringIsConst = mwrap_cjson_capture::value_cJSON_StringIsConst;

// The limits cJSON.c was built with (their defaults; the build does not change them).
inline constexpr int CJSON_NESTING_LIMIT = mwrap_cjson_capture::value_CJSON_NESTING_LIMIT;
inline constexpr int CJSON_CIRCULAR_LIMIT = mwrap_cjson_capture::value_CJSON_CIRCULAR_LIMIT;

// The setter macros as functions. Each argument is evaluated once (the macros evaluate
// `object` up to three times); the results are the macros' results.
inline double cJSON_SetIntValue(cJSON* object, double number) {
    return object ? (object->valueint = static_cast<int>(object->valuedouble = number)) : number;
}
inline double cJSON_SetNumberValue(cJSON* object, double number) {
    return object != nullptr ? cJSON_SetNumberHelper(object, number) : number;
}
inline int cJSON_SetBoolValue(cJSON* object, bool boolValue) {
    constexpr int both = mwrap_cjson_capture::value_cJSON_False | mwrap_cjson_capture::value_cJSON_True;
    if (object == nullptr || (object->type & both) == 0) return mwrap_cjson_capture::value_cJSON_Invalid;
    return object->type = (object->type & ~both) |
                          (boolValue ? mwrap_cjson_capture::value_cJSON_True : mwrap_cjson_capture::value_cJSON_False);
}
}  // namespace mcpplibs::mwrap::cjson::macros
