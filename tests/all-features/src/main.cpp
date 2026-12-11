// Every built-in library on at once, through the umbrella module: nothing here imports a library's own module.
import std;
import mcpplibs.mwrap;

int main() {
    cJSON* doc = cJSON_Parse(R"({"a": 1})");
    const bool ok = doc != nullptr && std::strlen(zlibVersion()) > 0 && LZ4_versionNumber() > 0;
    cJSON_Delete(doc);
    std::println("{}", ok ? "ok" : "failed");
    return ok ? 0 : 1;
}
