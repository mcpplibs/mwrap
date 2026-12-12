// cjson-utils: JSON Pointer and JSON Merge Patch through mcpplibs.mwrap.cjson.utils.
#include <cstring>

import mcpplibs.mwrap.cjson.utils;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest cjson_utils_test{"the cjson utils", tag{"utils"}, [] {
    cJSON* doc = cJSON_Parse(R"({"a": {"b": [10, 20]}})");
    cJSON* item = cJSONUtils_GetPointer(doc, "/a/b/1");
    expect(cJSON_IsNumber(item) && item->valuedouble == 20);

    cJSON* patch = cJSON_Parse(R"({"a": {"c": "x"}})");
    doc = cJSONUtils_MergePatch(doc, patch);
    char* text = cJSON_PrintUnformatted(doc);
    expect(eq(std::strcmp(text, R"({"a":{"b":[10,20],"c":"x"}})"), 0));
    cJSON_free(text);
    cJSON_Delete(patch);
    cJSON_Delete(doc);
}};
