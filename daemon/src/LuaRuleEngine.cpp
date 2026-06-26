#include "embedded_monitor/LuaRuleEngine.h"

#include <stdexcept>
#include <string>

extern "C" {
#include <lua5.4/lauxlib.h>
#include <lua5.4/lua.h>
#include <lua5.4/lualib.h>
}

namespace embedded_monitor {

namespace {

double readNumberField(lua_State* lua_state,
                       const char* table_name,
                       const char* field_name)
{
    lua_getglobal(lua_state, table_name);

    if (!lua_istable(lua_state, -1)) {
        lua_pop(lua_state, 1);
        throw std::runtime_error("Lua global table not found");
    }

    lua_getfield(lua_state, -1, field_name);

    if (!lua_isnumber(lua_state, -1)) {
        lua_pop(lua_state, 2);
        throw std::runtime_error(std::string("Lua field is not a number: ") +
                                 field_name);
    }

    const double value = lua_tonumber(lua_state, -1);

    lua_pop(lua_state, 2);

    return value;
}

}  // namespace

RuleThresholds loadRuleThresholds(const std::string& rules_file_path)
{
    lua_State* lua_state = luaL_newstate();
    if (lua_state == nullptr) {
        throw std::runtime_error("failed to create Lua state");
    }

    luaL_openlibs(lua_state);

    if (luaL_dofile(lua_state, rules_file_path.c_str()) != LUA_OK) {
        const std::string error_message = lua_tostring(lua_state, -1);
        lua_close(lua_state);
        throw std::runtime_error("failed to load Lua rules file: " +
                                 error_message);
    }

    RuleThresholds thresholds;
    thresholds.temperature_max =
        readNumberField(lua_state, "rules", "temperature_max");
    thresholds.voltage_min =
        readNumberField(lua_state, "rules", "voltage_min");
    thresholds.voltage_max =
        readNumberField(lua_state, "rules", "voltage_max");
    thresholds.current_max =
        readNumberField(lua_state, "rules", "current_max");

    lua_close(lua_state);

    return thresholds;
}

}  // namespace embedded_monitor
