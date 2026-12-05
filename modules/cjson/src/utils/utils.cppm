// mcpplibs.mwrap.cjson.utils — cJSON_Utils (JSON Pointer, JSON Patch, JSON Merge Patch):
// the upstream globals of <cJSON_Utils.h>, unchanged. Feature cjson-utils.
module;
#include <cJSON_Utils.h>

export module mcpplibs.mwrap.cjson.utils;

export import mcpplibs.mwrap.cjson;

export using ::cJSONUtils_AddPatchToArray;
export using ::cJSONUtils_ApplyPatches;
export using ::cJSONUtils_ApplyPatchesCaseSensitive;
export using ::cJSONUtils_FindPointerFromObjectTo;
export using ::cJSONUtils_GenerateMergePatch;
export using ::cJSONUtils_GenerateMergePatchCaseSensitive;
export using ::cJSONUtils_GeneratePatches;
export using ::cJSONUtils_GeneratePatchesCaseSensitive;
export using ::cJSONUtils_GetPointer;
export using ::cJSONUtils_GetPointerCaseSensitive;
export using ::cJSONUtils_MergePatch;
export using ::cJSONUtils_MergePatchCaseSensitive;
export using ::cJSONUtils_SortObject;
export using ::cJSONUtils_SortObjectCaseSensitive;
