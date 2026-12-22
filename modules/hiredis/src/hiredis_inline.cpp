// The static inline functions of hiredis's headers, each calling upstream's body.
module;
#include <alloc.h>
#include <sds.h>

module mcpplibs.mwrap.hiredis;

namespace mcpplibs::mwrap::hiredis {

void *hi_malloc(size_t size) {
    return ::hi_malloc(size);
}

void *hi_calloc(size_t nmemb, size_t size) {
    return ::hi_calloc(nmemb, size);
}

void *hi_realloc(void *ptr, size_t size) {
    return ::hi_realloc(ptr, size);
}

char *hi_strdup(const char *str) {
    return ::hi_strdup(str);
}

void hi_free(void *ptr) {
    ::hi_free(ptr);
}

size_t sdslen(const sds s) {
    return ::sdslen(s);
}

size_t sdsavail(const sds s) {
    return ::sdsavail(s);
}

void sdssetlen(sds s, size_t newlen) {
    ::sdssetlen(s, newlen);
}

void sdsinclen(sds s, size_t inc) {
    ::sdsinclen(s, inc);
}

size_t sdsalloc(const sds s) {
    return ::sdsalloc(s);
}

void sdssetalloc(sds s, size_t newlen) {
    ::sdssetalloc(s, newlen);
}

}  // namespace mcpplibs::mwrap::hiredis
