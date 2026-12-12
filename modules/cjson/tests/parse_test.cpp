// Parse, read, print and build documents through the module, upstream names unchanged.
#include <cstdio>
#include <cstring>

import mcpplibs.mwrap.cjson;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest cjson_parse_test{"the cjson parse", tag{"parse"}, [] {
    cJSON* root = cJSON_Parse(R"({"name": "mwrap", "count": 3, "list": [1, 2, 3], "ok": true})");
    expect(ne(root, nullptr)) << "cJSON_Parse";
    cJSON* name = cJSON_GetObjectItemCaseSensitive(root, "name");
    expect(cJSON_IsString(name) && std::strcmp(cJSON_GetStringValue(name), "mwrap") == 0) << "string member";
    expect(eq(cJSON_GetNumberValue(cJSON_GetObjectItem(root, "count")), 3.0)) << "number member";
    expect(eq(cJSON_GetArraySize(cJSON_GetObjectItem(root, "list")), 3)) << "array size";
    expect(cJSON_IsTrue(cJSON_GetObjectItem(root, "ok"))) << "bool member";

    char* printed = cJSON_PrintUnformatted(root);
    expect(eq(std::strcmp(printed, R"({"name":"mwrap","count":3,"list":[1,2,3],"ok":true})"), 0)) << "print";
    cJSON_free(printed);
    cJSON_Delete(root);

    cJSON* made = cJSON_CreateObject();
    cJSON_AddStringToObject(made, "k", "v");
    cJSON_AddItemToObject(made, "n", cJSON_CreateNumber(1.5));
    char* text = cJSON_PrintUnformatted(made);
    expect(eq(std::strcmp(text, R"({"k":"v","n":1.5})"), 0)) << "build";
    cJSON_free(text);
    cJSON_Delete(made);

    expect(cJSON_Parse("{") == nullptr && cJSON_GetErrorPtr() != nullptr) << "error pointer";
    expect(eq(std::strcmp(cJSON_Version(), "1.7.19"), 0)) << "cJSON_Version";
}};
