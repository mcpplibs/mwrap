// mcpplibs.mwrap.cjson — cJSON, the ultralightweight JSON parser in ANSI C, as a C++
// module. Every exported name is the upstream global from <cJSON.h>, unchanged; the
// macros are in mcpplibs.mwrap.cjson.macros, re-exported here.
module;
#include <cJSON.h>

export module mcpplibs.mwrap.cjson;

export import mcpplibs.mwrap.cjson.macros;

// types
export using ::cJSON;
export using ::cJSON_Hooks;
export using ::cJSON_bool;

// functions
export using ::cJSON_AddArrayToObject;
export using ::cJSON_AddBoolToObject;
export using ::cJSON_AddFalseToObject;
export using ::cJSON_AddItemReferenceToArray;
export using ::cJSON_AddItemReferenceToObject;
export using ::cJSON_AddItemToArray;
export using ::cJSON_AddItemToObject;
export using ::cJSON_AddItemToObjectCS;
export using ::cJSON_AddNullToObject;
export using ::cJSON_AddNumberToObject;
export using ::cJSON_AddObjectToObject;
export using ::cJSON_AddRawToObject;
export using ::cJSON_AddStringToObject;
export using ::cJSON_AddTrueToObject;
export using ::cJSON_Compare;
export using ::cJSON_CreateArray;
export using ::cJSON_CreateArrayReference;
export using ::cJSON_CreateBool;
export using ::cJSON_CreateDoubleArray;
export using ::cJSON_CreateFalse;
export using ::cJSON_CreateFloatArray;
export using ::cJSON_CreateIntArray;
export using ::cJSON_CreateNull;
export using ::cJSON_CreateNumber;
export using ::cJSON_CreateObject;
export using ::cJSON_CreateObjectReference;
export using ::cJSON_CreateRaw;
export using ::cJSON_CreateString;
export using ::cJSON_CreateStringArray;
export using ::cJSON_CreateStringReference;
export using ::cJSON_CreateTrue;
export using ::cJSON_Delete;
export using ::cJSON_DeleteItemFromArray;
export using ::cJSON_DeleteItemFromObject;
export using ::cJSON_DeleteItemFromObjectCaseSensitive;
export using ::cJSON_DetachItemFromArray;
export using ::cJSON_DetachItemFromObject;
export using ::cJSON_DetachItemFromObjectCaseSensitive;
export using ::cJSON_DetachItemViaPointer;
export using ::cJSON_Duplicate;
export using ::cJSON_free;
export using ::cJSON_GetArrayItem;
export using ::cJSON_GetArraySize;
export using ::cJSON_GetErrorPtr;
export using ::cJSON_GetNumberValue;
export using ::cJSON_GetObjectItem;
export using ::cJSON_GetObjectItemCaseSensitive;
export using ::cJSON_GetStringValue;
export using ::cJSON_HasObjectItem;
export using ::cJSON_InitHooks;
export using ::cJSON_InsertItemInArray;
export using ::cJSON_IsArray;
export using ::cJSON_IsBool;
export using ::cJSON_IsFalse;
export using ::cJSON_IsInvalid;
export using ::cJSON_IsNull;
export using ::cJSON_IsNumber;
export using ::cJSON_IsObject;
export using ::cJSON_IsRaw;
export using ::cJSON_IsString;
export using ::cJSON_IsTrue;
export using ::cJSON_malloc;
export using ::cJSON_Minify;
export using ::cJSON_Parse;
export using ::cJSON_ParseWithLength;
export using ::cJSON_ParseWithLengthOpts;
export using ::cJSON_ParseWithOpts;
export using ::cJSON_Print;
export using ::cJSON_PrintBuffered;
export using ::cJSON_PrintPreallocated;
export using ::cJSON_PrintUnformatted;
export using ::cJSON_ReplaceItemInArray;
export using ::cJSON_ReplaceItemInObject;
export using ::cJSON_ReplaceItemInObjectCaseSensitive;
export using ::cJSON_ReplaceItemViaPointer;
export using ::cJSON_SetNumberHelper;
export using ::cJSON_SetValuestring;
export using ::cJSON_Version;
