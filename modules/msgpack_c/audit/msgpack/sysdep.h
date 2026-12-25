/* The generated header of compat.msgpack-c, for the export audit (the build takes the descriptor's). */
#ifndef MSGPACK_ENDIAN_BIG_BYTE
#  if defined(__BYTE_ORDER__) && __BYTE_ORDER__ == __ORDER_BIG_ENDIAN__
#    define MSGPACK_ENDIAN_BIG_BYTE 1
#    define MSGPACK_ENDIAN_LITTLE_BYTE 0
#  else
#    define MSGPACK_ENDIAN_BIG_BYTE 0
#    define MSGPACK_ENDIAN_LITTLE_BYTE 1
#  endif
#endif
#ifndef MSGPACK_DLLEXPORT
#  define MSGPACK_DLLEXPORT
#endif
#include "cmake/sysdep.h.in"
