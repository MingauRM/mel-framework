#include <filesystem>
#include <fstream>

#include <string>

#include <map>

#include "lua.h"
#include "lualib.h"
#include "luacode.h"

#include "Luau/Require.h"

#include "file.hpp"
#include "signal.hpp"
#include "render.hpp"
#include "audio.hpp"
#include "task.hpp"

struct RequireContext {
    std::map<std::string, lua_CFunction> InternalModules = {
        {"file", luaopen_file},
        {"signal", luaopen_signal},
        {"render", luaopen_render},
        {"audio", luaopen_audio},
        {"task", luaopen_task}
    };
};

bool is_require_allowed(lua_State* L, void* ctx, const char* requirer_chunkname)
{
    RequireContext* context = reinterpret_cast<RequireContext*>(ctx);

    return requirer_chunkname;
}

luarequire_NavigateResult reset(lua_State* L, void* ctx, const char* requirer_chunkname)
{

}



void configure_require(luarequire_Configuration* config)
{
    config->is_require_allowed = is_require_allowed;
    config->reset = reset;
    config->jump_to_alias = jump_to_alias;
    config->to_parent = to_parent;
    config->to_child = to_child;
    config->is_module_present = is_module_present;
    config->get_chunkname = get_chunkname;
    config->get_loadname = get_loadname;
    config->get_cache_key = get_cache_key;
    config->get_config = get_config;
    config->load = load;
}