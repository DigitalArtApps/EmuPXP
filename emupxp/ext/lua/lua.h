#ifndef LUA_H
#define LUA_H

#include <stddef.h>
#include <stdarg.h>

#define LUA_VERSION "Lua 5.3"
#define LUA_VERSION_NUM 503
#define LUA_OK 0
#define LUA_YIELD 1
#define LUA_ERRRUN 2
#define LUA_ERRSYNTAX 3
#define LUA_ERRMEM 4
#define LUA_ERRGCMM 5
#define LUA_ERRERR 6

#define LUA_TNONE (-1)
#define LUA_TNIL 0
#define LUA_TBOOLEAN 1
#define LUA_TLIGHTUSERDATA 2
#define LUA_TNUMBER 3
#define LUA_TSTRING 4
#define LUA_TTABLE 5
#define LUA_TFUNCTION 6
#define LUA_TUSERDATA 7
#define LUA_TTHREAD 8

#define LUA_NOREF (-2)
#define LUA_REFNIL (-1)
#define LUA_OPEQ 0
#define LUA_OPLT 1
#define LUA_OPLE 2

#define LUA_MULTRET (-1)
#define LUA_REGISTRYINDEX (-1001000)

typedef struct lua_State lua_State;
typedef double lua_Number;
typedef long long lua_Integer;
typedef int (*lua_CFunction)(lua_State *L);
typedef const char * (*lua_Reader)(lua_State *L, void *ud, size_t *sz);
typedef int (*lua_Writer)(lua_State *L, const void *p, size_t sz, void *ud);
typedef void * (*lua_Alloc)(void *ud, void *ptr, size_t osize, size_t nsize);

#ifdef __cplusplus
extern "C" {
#endif

inline lua_State *luaL_newstate(void) { return nullptr; }
inline void lua_close(lua_State *L) { (void)L; }
inline int lua_type(lua_State *L, int idx) { (void)L; (void)idx; return LUA_TNIL; }
inline const char *lua_typename(lua_State *L, int tp) { (void)L; (void)tp; return "nil"; }
inline lua_CFunction lua_atpanic(lua_State *L, lua_CFunction panicf) { (void)L; (void)panicf; return nullptr; }

inline void lua_pushlightuserdata(lua_State *L, void *p) { (void)L; (void)p; }
inline void lua_setglobal(lua_State *L, const char *name) { (void)L; (void)name; }
inline void luaL_checkstack(lua_State *L, int sz, const char *msg) { (void)L; (void)sz; (void)msg; }
inline int lua_getmetatable(lua_State *L, int objindex) { (void)L; (void)objindex; return 0; }
inline const char *lua_pushlstring(lua_State *L, const char *s, size_t len) { (void)L; (void)s; (void)len; return ""; }
inline const char *lua_tolstring(lua_State *L, int idx, size_t *len) { (void)L; (void)idx; if (len) *len = 0; return ""; }
inline const char *lua_pushfstring(lua_State *L, const char *fmt, ...) { (void)L; (void)fmt; return ""; }
inline int luaL_error(lua_State *L, const char *fmt, ...) { (void)L; (void)fmt; return 0; }
inline void lua_pushcclosure(lua_State *L, lua_CFunction fn, int n) { (void)L; (void)fn; (void)n; }
inline void lua_pushboolean(lua_State *L, int b) { (void)L; (void)b; }
inline void lua_pushinteger(lua_State *L, lua_Integer n) { (void)L; (void)n; }
inline void lua_pushnumber(lua_State *L, lua_Number n) { (void)L; (void)n; }
inline void lua_pushnil(lua_State *L) { (void)L; }
inline void lua_pop(lua_State *L, int n) { (void)L; (void)n; }
inline int lua_gettop(lua_State *L) { (void)L; return 0; }
inline void lua_settop(lua_State *L, int idx) { (void)L; (void)idx; }
inline int lua_pcall(lua_State *L, int nargs, int nresults, int errfunc) { (void)L; (void)nargs; (void)nresults; (void)errfunc; return 0; }
inline const void *lua_topointer(lua_State *L, int idx) { (void)L; (void)idx; return nullptr; }
inline void lua_pushvalue(lua_State *L, int idx) { (void)L; (void)idx; }
inline int lua_compare(lua_State *L, int idx1, int idx2, int op) { (void)L; (void)idx1; (void)idx2; (void)op; return 0; }
inline void lua_xmove(lua_State *from, lua_State *to, int n) { (void)from; (void)to; (void)n; }

#ifdef __cplusplus
}
#endif

#endif
