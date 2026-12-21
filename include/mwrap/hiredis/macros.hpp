// <mwrap/hiredis/macros.hpp> — the macros of <hiredis.h> and <sds.h> that have to stay macros,
// for a unit that imports mcpplibs.mwrap.hiredis. Include it before the first import.
//
// REDIS_OPTIONS_SET_TCP, REDIS_OPTIONS_SET_UNIX and REDIS_OPTIONS_SET_PRIVDATA use do { ... } while(0),
// and SDS_HDR / SDS_HDR_VAR paste tokens (sdshdr##T). They are upstream's definitions, unchanged.
#ifndef MWRAP_HIREDIS_MACROS_HPP
#define MWRAP_HIREDIS_MACROS_HPP

#ifndef REDIS_OPTIONS_SET_TCP
#define REDIS_OPTIONS_SET_TCP(opts, ip_, port_) do { \
        (opts)->type = REDIS_CONN_TCP;               \
        (opts)->endpoint.tcp.ip = ip_;               \
        (opts)->endpoint.tcp.port = port_;           \
    } while(0)
#endif

#ifndef REDIS_OPTIONS_SET_UNIX
#define REDIS_OPTIONS_SET_UNIX(opts, path) do { \
        (opts)->type = REDIS_CONN_UNIX;         \
        (opts)->endpoint.unix_socket = path;    \
    } while(0)
#endif

#ifndef REDIS_OPTIONS_SET_PRIVDATA
#define REDIS_OPTIONS_SET_PRIVDATA(opts, data, dtor) do {  \
        (opts)->privdata = data;                           \
        (opts)->free_privdata = dtor;                      \
    } while(0)
#endif

#ifndef SDS_HDR_VAR
#define SDS_HDR_VAR(T,s) struct sdshdr##T *sh = (struct sdshdr##T *)((s)-(sizeof(struct sdshdr##T)));
#endif

#ifndef SDS_HDR
#define SDS_HDR(T,s) ((struct sdshdr##T *)((s)-(sizeof(struct sdshdr##T))))
#endif

#endif
