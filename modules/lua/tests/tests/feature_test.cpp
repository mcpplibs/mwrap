// The lua feature brings mcpplibs.mwrap.lua, version 5.4.7: run a chunk and read its result.
import mcpplibs.mwrap.lua;

namespace macros = mcpplibs::mwrap::lua::macros;

int main() {
    lua_State* L = luaL_newstate();
    luaL_openlibs(L);
    int failures = macros::luaL_dostring(L, "return string.rep('ab', 3), 6 * 7");
    failures += lua_gettop(L) != 2;
    failures += macros::lua_tointeger(L, -1) != 42;
    failures += lua_rawlen(L, -2) != 6;
    failures += macros::LUA_VERSION_NUM != 504;
    lua_close(L);
    return failures;
}
