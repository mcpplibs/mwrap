// compat.cjson through <cJSON.h>: a document is built, printed and parsed again.
#include <cJSON.h>

#include <string_view>

import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest cjson_round_trip{"a document is printed and parsed again", tag{"compat"}, [] {
    cJSON* root = cJSON_CreateObject();
    cJSON_AddNumberToObject(root, "answer", 42);
    cJSON_AddStringToObject(root, "library", "cJSON");
    char* text = cJSON_PrintUnformatted(root);
    expect(eq(std::string_view{text}, R"({"answer":42,"library":"cJSON"})"));
    cJSON* parsed = cJSON_Parse(text);
    expect(fatal(parsed != nullptr));
    expect(eq(cJSON_GetObjectItem(parsed, "answer")->valueint, 42));
    expect(eq(std::string_view{cJSON_GetObjectItem(parsed, "library")->valuestring}, "cJSON"));
    cJSON_free(text);
    cJSON_Delete(parsed);
    cJSON_Delete(root);
}};
