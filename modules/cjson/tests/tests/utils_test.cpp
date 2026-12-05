// cjson-utils: JSON Pointer and JSON Merge Patch through mcpplibs.mwrap.cjson.utils.
import mcpplibs.mwrap.cjson.utils;

#include <cstring>

int main() {
    int failures = 0;
    cJSON* doc = cJSON_Parse(R"({"a": {"b": [10, 20]}})");
    cJSON* item = cJSONUtils_GetPointer(doc, "/a/b/1");
    failures += !(cJSON_IsNumber(item) && item->valuedouble == 20);

    cJSON* patch = cJSON_Parse(R"({"a": {"c": "x"}})");
    doc = cJSONUtils_MergePatch(doc, patch);
    char* text = cJSON_PrintUnformatted(doc);
    failures += std::strcmp(text, R"({"a":{"b":[10,20],"c":"x"}})") != 0;
    cJSON_free(text);
    cJSON_Delete(patch);
    cJSON_Delete(doc);
    return failures;
}
