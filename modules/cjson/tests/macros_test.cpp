// The mapped macros: constants under mcpplibs::mwrap::cjson::macros, the setters as
// functions, and the loop macro from <mwrap/cjson/macros.hpp> (included before the import).
#include <mwrap/cjson/macros.hpp>
import mcpplibs.mwrap.cjson;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

namespace macros = mcpplibs::mwrap::cjson::macros;

static_assert(macros::CJSON_VERSION_MAJOR == 1 && macros::CJSON_VERSION_MINOR == 7 &&
              macros::CJSON_VERSION_PATCH == 19);
static_assert(macros::cJSON_Invalid == 0 && macros::cJSON_False == 1 && macros::cJSON_True == 2);
static_assert(macros::cJSON_Raw == 128 && macros::cJSON_IsReference == 256 && macros::cJSON_StringIsConst == 512);
static_assert(macros::CJSON_NESTING_LIMIT == 1000);

UTest cjson_macros_test{"the cjson macros", tag{"macros"}, [] {
    cJSON* array = cJSON_Parse("[1, 2, 3, 4]");
    double sum = 0;
    cJSON* element = nullptr;
    cJSON_ArrayForEach(element, array) { sum += element->valuedouble; }
    expect(eq(sum, 10));

    cJSON* number = cJSON_GetArrayItem(array, 0);
    expect(!(macros::cJSON_SetIntValue(number, 7) != 7 || number->valueint != 7 || number->valuedouble != 7));
    expect(!(macros::cJSON_SetNumberValue(number, 2.5) != 2.5 || number->valuedouble != 2.5));
    expect(eq(macros::cJSON_SetIntValue(nullptr, 5), 5));

    cJSON* flag = cJSON_CreateFalse();
    expect(!(macros::cJSON_SetBoolValue(flag, true) != macros::cJSON_True || !cJSON_IsTrue(flag)));
    expect(eq(macros::cJSON_SetBoolValue(number, true), macros::cJSON_Invalid));  // not a bool: unchanged
    expect(eq((flag->type & 0xff), macros::cJSON_True));
    cJSON_Delete(flag);
    cJSON_Delete(array);
}};
