// Parse, read, print and build documents through the module, upstream names unchanged.
#include <cstdio>
#include <cstring>

import mcpplibs.mwrap.cjson;

static int failures = 0;
static void expect(bool ok, const char* what) {
    if (!ok) { ++failures; std::fprintf(stderr, "FAIL: %s\n", what); }
}

int main() {
    cJSON* root = cJSON_Parse(R"({"name": "mwrap", "count": 3, "list": [1, 2, 3], "ok": true})");
    expect(root != nullptr, "cJSON_Parse");
    cJSON* name = cJSON_GetObjectItemCaseSensitive(root, "name");
    expect(cJSON_IsString(name) && std::strcmp(cJSON_GetStringValue(name), "mwrap") == 0, "string member");
    expect(cJSON_GetNumberValue(cJSON_GetObjectItem(root, "count")) == 3.0, "number member");
    expect(cJSON_GetArraySize(cJSON_GetObjectItem(root, "list")) == 3, "array size");
    expect(cJSON_IsTrue(cJSON_GetObjectItem(root, "ok")), "bool member");

    char* printed = cJSON_PrintUnformatted(root);
    expect(std::strcmp(printed, R"({"name":"mwrap","count":3,"list":[1,2,3],"ok":true})") == 0, "print");
    cJSON_free(printed);
    cJSON_Delete(root);

    cJSON* made = cJSON_CreateObject();
    cJSON_AddStringToObject(made, "k", "v");
    cJSON_AddItemToObject(made, "n", cJSON_CreateNumber(1.5));
    char* text = cJSON_PrintUnformatted(made);
    expect(std::strcmp(text, R"({"k":"v","n":1.5})") == 0, "build");
    cJSON_free(text);
    cJSON_Delete(made);

    expect(cJSON_Parse("{") == nullptr && cJSON_GetErrorPtr() != nullptr, "error pointer");
    expect(std::strcmp(cJSON_Version(), "1.7.19") == 0, "cJSON_Version");
    return failures;
}
