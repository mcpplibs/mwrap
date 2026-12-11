// <mwrap/cjson/macros.hpp> — the macros of <cJSON.h> that have to stay macros, for a unit
// that imports mcpplibs.mwrap.cjson. Include it before the first import.
//
// cJSON_ArrayForEach is a loop header; it is upstream's definition, unchanged (an identical
// redefinition, so a unit may include <cJSON.h> as well).
#ifndef MWRAP_CJSON_MACROS_HPP
#define MWRAP_CJSON_MACROS_HPP

#include <stddef.h>  // NULL, which the loop names (<cJSON.h> includes it too)

#define cJSON_ArrayForEach(element, array) for(element = (array != NULL) ? (array)->child : NULL; element != NULL; element = element->next)

#endif
