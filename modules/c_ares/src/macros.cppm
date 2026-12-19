// mcpplibs.mwrap.c_ares.macros — the macros of <ares.h>, <ares_dns_record.h> and <ares_version.h> that are
// values or computations, under their original names in mcpplibs::mwrap::c_ares::macros (a named module
// cannot export a macro). All of them are constants or constexpr functions: no macro of c-ares has to stay one,
// so there is no <mwrap/c_ares/macros.hpp>.
module;
#include <ares.h>
#include <ares_dns_record.h>
#include <ares_version.h>

namespace mwrap_c_ares_capture {
inline constexpr auto value_ARES_AI_ADDRCONFIG = (ARES_AI_ADDRCONFIG);
inline constexpr auto value_ARES_AI_ALL = (ARES_AI_ALL);
inline constexpr auto value_ARES_AI_CANONIDN = (ARES_AI_CANONIDN);
inline constexpr auto value_ARES_AI_CANONNAME = (ARES_AI_CANONNAME);
inline constexpr auto value_ARES_AI_ENVHOSTS = (ARES_AI_ENVHOSTS);
inline constexpr auto value_ARES_AI_IDN = (ARES_AI_IDN);
inline constexpr auto value_ARES_AI_IDN_ALLOW_UNASSIGNED = (ARES_AI_IDN_ALLOW_UNASSIGNED);
inline constexpr auto value_ARES_AI_IDN_USE_STD3_ASCII_RULES = (ARES_AI_IDN_USE_STD3_ASCII_RULES);
inline constexpr auto value_ARES_AI_MASK = (ARES_AI_MASK);
inline constexpr auto value_ARES_AI_NOSORT = (ARES_AI_NOSORT);
inline constexpr auto value_ARES_AI_NUMERICHOST = (ARES_AI_NUMERICHOST);
inline constexpr auto value_ARES_AI_NUMERICSERV = (ARES_AI_NUMERICSERV);
inline constexpr auto value_ARES_AI_PASSIVE = (ARES_AI_PASSIVE);
inline constexpr auto value_ARES_AI_V4MAPPED = (ARES_AI_V4MAPPED);
inline constexpr auto value_ARES_COPYRIGHT = (ARES_COPYRIGHT);
inline constexpr auto value_ARES_FLAG_DNS0x20 = (ARES_FLAG_DNS0x20);
inline constexpr auto value_ARES_FLAG_EDNS = (ARES_FLAG_EDNS);
inline constexpr auto value_ARES_FLAG_IGNTC = (ARES_FLAG_IGNTC);
inline constexpr auto value_ARES_FLAG_NOALIASES = (ARES_FLAG_NOALIASES);
inline constexpr auto value_ARES_FLAG_NOCHECKRESP = (ARES_FLAG_NOCHECKRESP);
inline constexpr auto value_ARES_FLAG_NORECURSE = (ARES_FLAG_NORECURSE);
inline constexpr auto value_ARES_FLAG_NOSEARCH = (ARES_FLAG_NOSEARCH);
inline constexpr auto value_ARES_FLAG_NO_DFLT_SVR = (ARES_FLAG_NO_DFLT_SVR);
inline constexpr auto value_ARES_FLAG_PRIMARY = (ARES_FLAG_PRIMARY);
inline constexpr auto value_ARES_FLAG_STAYOPEN = (ARES_FLAG_STAYOPEN);
inline constexpr auto value_ARES_FLAG_USEVC = (ARES_FLAG_USEVC);
inline constexpr auto value_ARES_GETSOCK_MAXNUM = (ARES_GETSOCK_MAXNUM);
inline constexpr auto value_ARES_LIB_INIT_ALL = (ARES_LIB_INIT_ALL);
inline constexpr auto value_ARES_LIB_INIT_NONE = (ARES_LIB_INIT_NONE);
inline constexpr auto value_ARES_LIB_INIT_WIN32 = (ARES_LIB_INIT_WIN32);
inline constexpr auto value_ARES_NI_DCCP = (ARES_NI_DCCP);
inline constexpr auto value_ARES_NI_DGRAM = (ARES_NI_DGRAM);
inline constexpr auto value_ARES_NI_IDN = (ARES_NI_IDN);
inline constexpr auto value_ARES_NI_IDN_ALLOW_UNASSIGNED = (ARES_NI_IDN_ALLOW_UNASSIGNED);
inline constexpr auto value_ARES_NI_IDN_USE_STD3_ASCII_RULES = (ARES_NI_IDN_USE_STD3_ASCII_RULES);
inline constexpr auto value_ARES_NI_LOOKUPHOST = (ARES_NI_LOOKUPHOST);
inline constexpr auto value_ARES_NI_LOOKUPSERVICE = (ARES_NI_LOOKUPSERVICE);
inline constexpr auto value_ARES_NI_NAMEREQD = (ARES_NI_NAMEREQD);
inline constexpr auto value_ARES_NI_NOFQDN = (ARES_NI_NOFQDN);
inline constexpr auto value_ARES_NI_NUMERICHOST = (ARES_NI_NUMERICHOST);
inline constexpr auto value_ARES_NI_NUMERICSCOPE = (ARES_NI_NUMERICSCOPE);
inline constexpr auto value_ARES_NI_NUMERICSERV = (ARES_NI_NUMERICSERV);
inline constexpr auto value_ARES_NI_SCTP = (ARES_NI_SCTP);
inline constexpr auto value_ARES_NI_TCP = (ARES_NI_TCP);
inline constexpr auto value_ARES_NI_UDP = (ARES_NI_UDP);
inline constexpr auto value_ARES_OPT_DOMAINS = (ARES_OPT_DOMAINS);
inline constexpr auto value_ARES_OPT_EDNSPSZ = (ARES_OPT_EDNSPSZ);
inline constexpr auto value_ARES_OPT_EVENT_THREAD = (ARES_OPT_EVENT_THREAD);
inline constexpr auto value_ARES_OPT_FLAGS = (ARES_OPT_FLAGS);
inline constexpr auto value_ARES_OPT_HOSTS_FILE = (ARES_OPT_HOSTS_FILE);
inline constexpr auto value_ARES_OPT_LOOKUPS = (ARES_OPT_LOOKUPS);
inline constexpr auto value_ARES_OPT_MAXTIMEOUTMS = (ARES_OPT_MAXTIMEOUTMS);
inline constexpr auto value_ARES_OPT_NDOTS = (ARES_OPT_NDOTS);
inline constexpr auto value_ARES_OPT_NOROTATE = (ARES_OPT_NOROTATE);
inline constexpr auto value_ARES_OPT_QUERY_CACHE = (ARES_OPT_QUERY_CACHE);
inline constexpr auto value_ARES_OPT_RESOLVCONF = (ARES_OPT_RESOLVCONF);
inline constexpr auto value_ARES_OPT_ROTATE = (ARES_OPT_ROTATE);
inline constexpr auto value_ARES_OPT_SERVERS = (ARES_OPT_SERVERS);
inline constexpr auto value_ARES_OPT_SERVER_FAILOVER = (ARES_OPT_SERVER_FAILOVER);
inline constexpr auto value_ARES_OPT_SOCK_RCVBUF = (ARES_OPT_SOCK_RCVBUF);
inline constexpr auto value_ARES_OPT_SOCK_SNDBUF = (ARES_OPT_SOCK_SNDBUF);
inline constexpr auto value_ARES_OPT_SOCK_STATE_CB = (ARES_OPT_SOCK_STATE_CB);
inline constexpr auto value_ARES_OPT_SORTLIST = (ARES_OPT_SORTLIST);
inline constexpr auto value_ARES_OPT_TCP_PORT = (ARES_OPT_TCP_PORT);
inline constexpr auto value_ARES_OPT_TIMEOUT = (ARES_OPT_TIMEOUT);
inline constexpr auto value_ARES_OPT_TIMEOUTMS = (ARES_OPT_TIMEOUTMS);
inline constexpr auto value_ARES_OPT_TRIES = (ARES_OPT_TRIES);
inline constexpr auto value_ARES_OPT_UDP_MAX_QUERIES = (ARES_OPT_UDP_MAX_QUERIES);
inline constexpr auto value_ARES_OPT_UDP_PORT = (ARES_OPT_UDP_PORT);
inline constexpr auto value_ARES_SERV_STATE_TCP = (ARES_SERV_STATE_TCP);
inline constexpr auto value_ARES_SERV_STATE_UDP = (ARES_SERV_STATE_UDP);
inline constexpr auto value_ARES_SOCKET_BAD = (ARES_SOCKET_BAD);
inline constexpr auto value_ARES_VERSION = (ARES_VERSION);
inline constexpr auto value_ARES_VERSION_MAJOR = (ARES_VERSION_MAJOR);
inline constexpr auto value_ARES_VERSION_MINOR = (ARES_VERSION_MINOR);
inline constexpr auto value_ARES_VERSION_PATCH = (ARES_VERSION_PATCH);
inline constexpr auto value_ARES_VERSION_STR = (ARES_VERSION_STR);
inline constexpr auto value_CARES_HAVE_ARES_LIBRARY_CLEANUP = (CARES_HAVE_ARES_LIBRARY_CLEANUP);
inline constexpr auto value_CARES_HAVE_ARES_LIBRARY_INIT = (CARES_HAVE_ARES_LIBRARY_INIT);
}  // namespace mwrap_c_ares_capture

#undef ARES_AI_ADDRCONFIG
#undef ARES_AI_ALL
#undef ARES_AI_CANONIDN
#undef ARES_AI_CANONNAME
#undef ARES_AI_ENVHOSTS
#undef ARES_AI_IDN
#undef ARES_AI_IDN_ALLOW_UNASSIGNED
#undef ARES_AI_IDN_USE_STD3_ASCII_RULES
#undef ARES_AI_MASK
#undef ARES_AI_NOSORT
#undef ARES_AI_NUMERICHOST
#undef ARES_AI_NUMERICSERV
#undef ARES_AI_PASSIVE
#undef ARES_AI_V4MAPPED
#undef ARES_COPYRIGHT
#undef ARES_FLAG_DNS0x20
#undef ARES_FLAG_EDNS
#undef ARES_FLAG_IGNTC
#undef ARES_FLAG_NOALIASES
#undef ARES_FLAG_NOCHECKRESP
#undef ARES_FLAG_NORECURSE
#undef ARES_FLAG_NOSEARCH
#undef ARES_FLAG_NO_DFLT_SVR
#undef ARES_FLAG_PRIMARY
#undef ARES_FLAG_STAYOPEN
#undef ARES_FLAG_USEVC
#undef ARES_GETSOCK_MAXNUM
#undef ARES_LIB_INIT_ALL
#undef ARES_LIB_INIT_NONE
#undef ARES_LIB_INIT_WIN32
#undef ARES_NI_DCCP
#undef ARES_NI_DGRAM
#undef ARES_NI_IDN
#undef ARES_NI_IDN_ALLOW_UNASSIGNED
#undef ARES_NI_IDN_USE_STD3_ASCII_RULES
#undef ARES_NI_LOOKUPHOST
#undef ARES_NI_LOOKUPSERVICE
#undef ARES_NI_NAMEREQD
#undef ARES_NI_NOFQDN
#undef ARES_NI_NUMERICHOST
#undef ARES_NI_NUMERICSCOPE
#undef ARES_NI_NUMERICSERV
#undef ARES_NI_SCTP
#undef ARES_NI_TCP
#undef ARES_NI_UDP
#undef ARES_OPT_DOMAINS
#undef ARES_OPT_EDNSPSZ
#undef ARES_OPT_EVENT_THREAD
#undef ARES_OPT_FLAGS
#undef ARES_OPT_HOSTS_FILE
#undef ARES_OPT_LOOKUPS
#undef ARES_OPT_MAXTIMEOUTMS
#undef ARES_OPT_NDOTS
#undef ARES_OPT_NOROTATE
#undef ARES_OPT_QUERY_CACHE
#undef ARES_OPT_RESOLVCONF
#undef ARES_OPT_ROTATE
#undef ARES_OPT_SERVERS
#undef ARES_OPT_SERVER_FAILOVER
#undef ARES_OPT_SOCK_RCVBUF
#undef ARES_OPT_SOCK_SNDBUF
#undef ARES_OPT_SOCK_STATE_CB
#undef ARES_OPT_SORTLIST
#undef ARES_OPT_TCP_PORT
#undef ARES_OPT_TIMEOUT
#undef ARES_OPT_TIMEOUTMS
#undef ARES_OPT_TRIES
#undef ARES_OPT_UDP_MAX_QUERIES
#undef ARES_OPT_UDP_PORT
#undef ARES_SERV_STATE_TCP
#undef ARES_SERV_STATE_UDP
#undef ARES_SOCKET_BAD
#undef ARES_VERSION
#undef ARES_VERSION_MAJOR
#undef ARES_VERSION_MINOR
#undef ARES_VERSION_PATCH
#undef ARES_VERSION_STR
#undef ARES_GETSOCK_READABLE
#undef ARES_GETSOCK_WRITABLE
#undef CARES_HAVE_ARES_LIBRARY_CLEANUP
#undef CARES_HAVE_ARES_LIBRARY_INIT

export module mcpplibs.mwrap.c_ares.macros;

export namespace mcpplibs::mwrap::c_ares::macros {
inline constexpr auto ARES_AI_ADDRCONFIG = mwrap_c_ares_capture::value_ARES_AI_ADDRCONFIG;
inline constexpr auto ARES_AI_ALL = mwrap_c_ares_capture::value_ARES_AI_ALL;
inline constexpr auto ARES_AI_CANONIDN = mwrap_c_ares_capture::value_ARES_AI_CANONIDN;
inline constexpr auto ARES_AI_CANONNAME = mwrap_c_ares_capture::value_ARES_AI_CANONNAME;
inline constexpr auto ARES_AI_ENVHOSTS = mwrap_c_ares_capture::value_ARES_AI_ENVHOSTS;
inline constexpr auto ARES_AI_IDN = mwrap_c_ares_capture::value_ARES_AI_IDN;
inline constexpr auto ARES_AI_IDN_ALLOW_UNASSIGNED = mwrap_c_ares_capture::value_ARES_AI_IDN_ALLOW_UNASSIGNED;
inline constexpr auto ARES_AI_IDN_USE_STD3_ASCII_RULES = mwrap_c_ares_capture::value_ARES_AI_IDN_USE_STD3_ASCII_RULES;
inline constexpr auto ARES_AI_MASK = mwrap_c_ares_capture::value_ARES_AI_MASK;
inline constexpr auto ARES_AI_NOSORT = mwrap_c_ares_capture::value_ARES_AI_NOSORT;
inline constexpr auto ARES_AI_NUMERICHOST = mwrap_c_ares_capture::value_ARES_AI_NUMERICHOST;
inline constexpr auto ARES_AI_NUMERICSERV = mwrap_c_ares_capture::value_ARES_AI_NUMERICSERV;
inline constexpr auto ARES_AI_PASSIVE = mwrap_c_ares_capture::value_ARES_AI_PASSIVE;
inline constexpr auto ARES_AI_V4MAPPED = mwrap_c_ares_capture::value_ARES_AI_V4MAPPED;
inline constexpr auto ARES_COPYRIGHT = mwrap_c_ares_capture::value_ARES_COPYRIGHT;
inline constexpr auto ARES_FLAG_DNS0x20 = mwrap_c_ares_capture::value_ARES_FLAG_DNS0x20;
inline constexpr auto ARES_FLAG_EDNS = mwrap_c_ares_capture::value_ARES_FLAG_EDNS;
inline constexpr auto ARES_FLAG_IGNTC = mwrap_c_ares_capture::value_ARES_FLAG_IGNTC;
inline constexpr auto ARES_FLAG_NOALIASES = mwrap_c_ares_capture::value_ARES_FLAG_NOALIASES;
inline constexpr auto ARES_FLAG_NOCHECKRESP = mwrap_c_ares_capture::value_ARES_FLAG_NOCHECKRESP;
inline constexpr auto ARES_FLAG_NORECURSE = mwrap_c_ares_capture::value_ARES_FLAG_NORECURSE;
inline constexpr auto ARES_FLAG_NOSEARCH = mwrap_c_ares_capture::value_ARES_FLAG_NOSEARCH;
inline constexpr auto ARES_FLAG_NO_DFLT_SVR = mwrap_c_ares_capture::value_ARES_FLAG_NO_DFLT_SVR;
inline constexpr auto ARES_FLAG_PRIMARY = mwrap_c_ares_capture::value_ARES_FLAG_PRIMARY;
inline constexpr auto ARES_FLAG_STAYOPEN = mwrap_c_ares_capture::value_ARES_FLAG_STAYOPEN;
inline constexpr auto ARES_FLAG_USEVC = mwrap_c_ares_capture::value_ARES_FLAG_USEVC;
inline constexpr auto ARES_GETSOCK_MAXNUM = mwrap_c_ares_capture::value_ARES_GETSOCK_MAXNUM;
inline constexpr auto ARES_LIB_INIT_ALL = mwrap_c_ares_capture::value_ARES_LIB_INIT_ALL;
inline constexpr auto ARES_LIB_INIT_NONE = mwrap_c_ares_capture::value_ARES_LIB_INIT_NONE;
inline constexpr auto ARES_LIB_INIT_WIN32 = mwrap_c_ares_capture::value_ARES_LIB_INIT_WIN32;
inline constexpr auto ARES_NI_DCCP = mwrap_c_ares_capture::value_ARES_NI_DCCP;
inline constexpr auto ARES_NI_DGRAM = mwrap_c_ares_capture::value_ARES_NI_DGRAM;
inline constexpr auto ARES_NI_IDN = mwrap_c_ares_capture::value_ARES_NI_IDN;
inline constexpr auto ARES_NI_IDN_ALLOW_UNASSIGNED = mwrap_c_ares_capture::value_ARES_NI_IDN_ALLOW_UNASSIGNED;
inline constexpr auto ARES_NI_IDN_USE_STD3_ASCII_RULES = mwrap_c_ares_capture::value_ARES_NI_IDN_USE_STD3_ASCII_RULES;
inline constexpr auto ARES_NI_LOOKUPHOST = mwrap_c_ares_capture::value_ARES_NI_LOOKUPHOST;
inline constexpr auto ARES_NI_LOOKUPSERVICE = mwrap_c_ares_capture::value_ARES_NI_LOOKUPSERVICE;
inline constexpr auto ARES_NI_NAMEREQD = mwrap_c_ares_capture::value_ARES_NI_NAMEREQD;
inline constexpr auto ARES_NI_NOFQDN = mwrap_c_ares_capture::value_ARES_NI_NOFQDN;
inline constexpr auto ARES_NI_NUMERICHOST = mwrap_c_ares_capture::value_ARES_NI_NUMERICHOST;
inline constexpr auto ARES_NI_NUMERICSCOPE = mwrap_c_ares_capture::value_ARES_NI_NUMERICSCOPE;
inline constexpr auto ARES_NI_NUMERICSERV = mwrap_c_ares_capture::value_ARES_NI_NUMERICSERV;
inline constexpr auto ARES_NI_SCTP = mwrap_c_ares_capture::value_ARES_NI_SCTP;
inline constexpr auto ARES_NI_TCP = mwrap_c_ares_capture::value_ARES_NI_TCP;
inline constexpr auto ARES_NI_UDP = mwrap_c_ares_capture::value_ARES_NI_UDP;
inline constexpr auto ARES_OPT_DOMAINS = mwrap_c_ares_capture::value_ARES_OPT_DOMAINS;
inline constexpr auto ARES_OPT_EDNSPSZ = mwrap_c_ares_capture::value_ARES_OPT_EDNSPSZ;
inline constexpr auto ARES_OPT_EVENT_THREAD = mwrap_c_ares_capture::value_ARES_OPT_EVENT_THREAD;
inline constexpr auto ARES_OPT_FLAGS = mwrap_c_ares_capture::value_ARES_OPT_FLAGS;
inline constexpr auto ARES_OPT_HOSTS_FILE = mwrap_c_ares_capture::value_ARES_OPT_HOSTS_FILE;
inline constexpr auto ARES_OPT_LOOKUPS = mwrap_c_ares_capture::value_ARES_OPT_LOOKUPS;
inline constexpr auto ARES_OPT_MAXTIMEOUTMS = mwrap_c_ares_capture::value_ARES_OPT_MAXTIMEOUTMS;
inline constexpr auto ARES_OPT_NDOTS = mwrap_c_ares_capture::value_ARES_OPT_NDOTS;
inline constexpr auto ARES_OPT_NOROTATE = mwrap_c_ares_capture::value_ARES_OPT_NOROTATE;
inline constexpr auto ARES_OPT_QUERY_CACHE = mwrap_c_ares_capture::value_ARES_OPT_QUERY_CACHE;
inline constexpr auto ARES_OPT_RESOLVCONF = mwrap_c_ares_capture::value_ARES_OPT_RESOLVCONF;
inline constexpr auto ARES_OPT_ROTATE = mwrap_c_ares_capture::value_ARES_OPT_ROTATE;
inline constexpr auto ARES_OPT_SERVERS = mwrap_c_ares_capture::value_ARES_OPT_SERVERS;
inline constexpr auto ARES_OPT_SERVER_FAILOVER = mwrap_c_ares_capture::value_ARES_OPT_SERVER_FAILOVER;
inline constexpr auto ARES_OPT_SOCK_RCVBUF = mwrap_c_ares_capture::value_ARES_OPT_SOCK_RCVBUF;
inline constexpr auto ARES_OPT_SOCK_SNDBUF = mwrap_c_ares_capture::value_ARES_OPT_SOCK_SNDBUF;
inline constexpr auto ARES_OPT_SOCK_STATE_CB = mwrap_c_ares_capture::value_ARES_OPT_SOCK_STATE_CB;
inline constexpr auto ARES_OPT_SORTLIST = mwrap_c_ares_capture::value_ARES_OPT_SORTLIST;
inline constexpr auto ARES_OPT_TCP_PORT = mwrap_c_ares_capture::value_ARES_OPT_TCP_PORT;
inline constexpr auto ARES_OPT_TIMEOUT = mwrap_c_ares_capture::value_ARES_OPT_TIMEOUT;
inline constexpr auto ARES_OPT_TIMEOUTMS = mwrap_c_ares_capture::value_ARES_OPT_TIMEOUTMS;
inline constexpr auto ARES_OPT_TRIES = mwrap_c_ares_capture::value_ARES_OPT_TRIES;
inline constexpr auto ARES_OPT_UDP_MAX_QUERIES = mwrap_c_ares_capture::value_ARES_OPT_UDP_MAX_QUERIES;
inline constexpr auto ARES_OPT_UDP_PORT = mwrap_c_ares_capture::value_ARES_OPT_UDP_PORT;
inline constexpr auto ARES_SERV_STATE_TCP = mwrap_c_ares_capture::value_ARES_SERV_STATE_TCP;
inline constexpr auto ARES_SERV_STATE_UDP = mwrap_c_ares_capture::value_ARES_SERV_STATE_UDP;
inline constexpr auto ARES_SOCKET_BAD = mwrap_c_ares_capture::value_ARES_SOCKET_BAD;
inline constexpr auto ARES_VERSION = mwrap_c_ares_capture::value_ARES_VERSION;
inline constexpr auto ARES_VERSION_MAJOR = mwrap_c_ares_capture::value_ARES_VERSION_MAJOR;
inline constexpr auto ARES_VERSION_MINOR = mwrap_c_ares_capture::value_ARES_VERSION_MINOR;
inline constexpr auto ARES_VERSION_PATCH = mwrap_c_ares_capture::value_ARES_VERSION_PATCH;
inline constexpr auto ARES_VERSION_STR = mwrap_c_ares_capture::value_ARES_VERSION_STR;
inline constexpr auto CARES_HAVE_ARES_LIBRARY_CLEANUP = mwrap_c_ares_capture::value_CARES_HAVE_ARES_LIBRARY_CLEANUP;
inline constexpr auto CARES_HAVE_ARES_LIBRARY_INIT = mwrap_c_ares_capture::value_CARES_HAVE_ARES_LIBRARY_INIT;

// ares_getsock()'s bit set as constexpr functions, usable where the macros are. Upstream's
// expressions, each argument evaluated once. (The macro leaves `bits` unparenthesized.)
constexpr int ARES_GETSOCK_READABLE(int bits, int num) { return bits & (1 << num); }
constexpr int ARES_GETSOCK_WRITABLE(int bits, int num) { return bits & (1 << (num + ARES_GETSOCK_MAXNUM)); }
}  // namespace mcpplibs::mwrap::c_ares::macros
