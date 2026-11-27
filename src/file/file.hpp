#pragma once

#include <filesystem>
#include <fstream>

#include "lua.h"
#include "lualib.h"

#include "engine.hpp"

bool is_path_safe(std::filesystem::path path)
{
    std::error_code ec;

    std::filesystem::path canonicalRoot = std::filesystem::weakly_canonical(Engine::GetInstance().GetGameRootFolder(), ec);
    if (ec) return false;

    std::filesystem::path sanitizedPath = std::filesystem::weakly_canonical(path, ec);
    if (ec) return false;

    std::filesystem::path relativePath = std::filesystem::relative(sanitizedPath, canonicalRoot, ec);
    if (ec || relativePath.empty())
    {
        return false;
    }
    
    auto firstComponent = relativePath.begin();
    if (firstComponent != relativePath.end() && *firstComponent == "..")
    {
        return false;
    }

    return true;
}
bool checkPathSafety(lua_State* L, std::filesystem::path path)
{
    if (!is_path_safe(path))
    {
        luaL_error(L, ("Attempt to access file/directory without permission. (Must be descendant of " + Engine::GetInstance().GetGameRootFolder().generic_string() + ").\n").c_str());
        lua_pop(L, 1);
        return false;
    }

    return true;
}

int luaopen_file(lua_State* L);