// <mwrap/hiredis/macros.hpp> — the macros of <sds.h> that cannot be C++23 functions, for a unit
// that imports mcpplibs.mwrap.hiredis. Include it before the first import.
//
// SDS_HDR pastes tokens (sdshdr##T) and SDS_HDR_VAR declares a local variable `sh` in the caller's
// scope. They are upstream's definitions, unchanged, with no upstream header included.
#ifndef MWRAP_HIREDIS_MACROS_HPP
#define MWRAP_HIREDIS_MACROS_HPP

#ifndef SDS_HDR_VAR
#define SDS_HDR_VAR(T,s) struct sdshdr##T *sh = (struct sdshdr##T *)((s)-(sizeof(struct sdshdr##T)));
#endif

#ifndef SDS_HDR
#define SDS_HDR(T,s) ((struct sdshdr##T *)((s)-(sizeof(struct sdshdr##T))))
#endif

#endif
