#include <filesystem>
#include <fstream>

#include <string>

#include "lua.h"
#include "lualib.h"
#include "luacode.h"

enum class ModuleType
{
    Luau,
    Wasm
};

struct MelModule
{
    ModuleType ModuleType;
    std::filesystem::path Path;
};

std::filesystem::path resolvePath(std::filesystem::path path)
{
    return std::filesystem::canonical(path);
}

int lua_require(lua_State* L)
{
    std::filesystem::path modulePath = luaL_checkstring(L, 1);
    MelModule Module;

    if (modulePath.extension() == ".luau" || modulePath.extension() == ".lua")
    {
        Module.ModuleType = ModuleType::Luau;
    }
    else if (modulePath.extension() == ".wasm" || modulePath.extension() == ".wat")
    {
        Module.ModuleType = ModuleType::Wasm;
    }
    else
    {
        luaL_error(L, "Failed to load module '%c' (Ambiguous file extension).", modulePath);
        lua_pop(L, 1);
        return 0;
    }

    Module.Path = resolvePath(modulePath);
    Luau::CompileOptions options;
    options.optimizationLevel = 2;
    options.typeInfoLevel = 1;

    std::string bytecode = LuauEngine::GetInstance().CompileScript(Module.Path.generic_string(), options);
    LuauEngine::GetInstance().ExecuteBytecode(modulePath.filename().generic_string(), bytecode);

    
    
    return 1;
}

int luaopen_require(lua_State* L)
{
    return 1;
}