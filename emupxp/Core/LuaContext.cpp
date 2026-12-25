#include <climits>
#include <string>

#include "Common/Log.h"
#include "Common/StringUtils.h"
#include "Core/LuaContext.h"
#include "Core/MemMap.h"

namespace sol {
    class state {};
}

LuaContext g_lua;

void LuaContext::Init() {
}

void LuaContext::Shutdown() {
}

void LuaContext::Print(LogLineType type, std::string_view text) {
	lines_.push_back(LuaLogLine{ type, std::string(text)});
}

void LuaContext::ExecuteConsoleCommand(std::string_view cmd) {
	Print(LogLineType::Error, "Lua console disabled.");
}
