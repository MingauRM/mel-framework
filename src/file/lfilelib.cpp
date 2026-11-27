#include <cstring>
#include <iostream>

#include "file.hpp"
#include "engine.hpp"

static int file_exists(lua_State* L)
{
    std::filesystem::path path = luaL_checkstring(L, 1);
    if (!checkPathSafety(L, path)) return 0;

    lua_pushboolean(L, std::filesystem::exists(path));
    return 1;
}

static int file_isfile(lua_State* L)
{
    std::filesystem::path path = luaL_checkstring(L, 1);
    if (!checkPathSafety(L, path)) return 0;

    if (!std::filesystem::exists(path))
    {
        luaL_error(L, ("Expected file/directory to exist. Path '" + path.generic_string() + "'.\n").c_str());
        lua_pop(L, 1);
        return 0;
    }

    lua_pushboolean(L, std::filesystem::is_regular_file(path));
    return 1;
}

static int file_isdir(lua_State* L)
{
    std::filesystem::path path = luaL_checkstring(L, 1);
    if (!checkPathSafety(L, path)) return 0;

    if (!std::filesystem::exists(path))
    {
        luaL_error(L, ("Expected file/directory to exist. Path '" + path.generic_string() + "'.\n").c_str());
        lua_pop(L, 1);
        return 0;
    }

    lua_pushboolean(L, std::filesystem::is_directory(path));
    return 1;
}

static int file_parentof(lua_State* L)
{
    std::filesystem::path path = luaL_checkstring(L, 1);
    if (!checkPathSafety(L, path)) return 0;
    
    if (!std::filesystem::exists(path))
    {
        luaL_error(L, ("Expected file/directory to exist. Path '" + path.generic_string() + "'.\n").c_str());
        lua_pop(L, 1);
        return 0;
    }

    std::string str = path.generic_string();

    lua_pushlstring(L, str.c_str(), str.length());
    return 1;
}

static int file_childrenof(lua_State* L)
{
    std::filesystem::path path = luaL_checkstring(L, 1);
    if (!checkPathSafety(L, path)) return 0;

    if (!std::filesystem::exists(path))
    {
        luaL_error(L, ("Expected directory to exist. Path '" + path.generic_string() + "'.\n").c_str());
        lua_pop(L, 1);
        return 0;
    }

    if (!std::filesystem::is_directory(path))
    {
        luaL_error(L, "Expected path to point to a directory.\n");
        lua_pop(L, 1);
        return 0;
    }

    lua_newtable(L);
    int tbl = lua_gettop(L);

    size_t i = 1;
    for (const auto &entry : std::filesystem::directory_iterator(path))
    {
        lua_pushlstring(L, entry.path().generic_string().c_str(), entry.path().generic_string().length());
        lua_rawseti(L, tbl, i);
        i++;
    }

    return 1;
}

static int file_descendantsof(lua_State* L)
{
    std::filesystem::path path = luaL_checkstring(L, 1);
    if (!checkPathSafety(L, path)) return 0;

    if (!std::filesystem::exists(path))
    {
        luaL_error(L, ("Expected directory to exist. Path '" + path.generic_string() + "'.\n").c_str());
        lua_pop(L, 1);
        return 0;
    }

    if (!std::filesystem::is_directory(path))
    {
        luaL_error(L, "Expected path to point to a directory.\n");
        lua_pop(L, 1);
        return 0;
    }

    lua_newtable(L);
    int tbl = lua_gettop(L);

    size_t i = 1;
    for (const auto &entry : std::filesystem::recursive_directory_iterator(path))
    {
        lua_pushlstring(L, entry.path().generic_string().c_str(), entry.path().generic_string().length());
        lua_rawseti(L, tbl, i);
        i++;
    }

    return 1;
}

static int file_read(lua_State* L)
{
    std::filesystem::path path = luaL_checkstring(L, 1);
    if (!checkPathSafety(L, path)) return 0;

    if (!std::filesystem::exists(path))
    {
        luaL_error(L, ("Expected file to exist. Path '" + path.generic_string() + "'.\n").c_str());
        lua_pop(L, 1);
        return 0;
    }

    if (!std::filesystem::is_regular_file(path))
    {
        luaL_error(L, "Expected path to point to a file.\n");
        lua_pop(L, 1);
        return 0;
    }

    std::ifstream file(path, std::ios::binary | std::ios::in);
    if (!file.is_open())
    {
        std::cerr << "Failed to open file at '" << path.generic_string() << "'." << std::endl;
        lua_pushnil(L);
        return 1;
    }

    std::stringstream fileBuffer;
    fileBuffer << file.rdbuf();

    std::string contents = fileBuffer.str().c_str();

    void* luauBuffer = lua_newbuffer(L, contents.length());
    memcpy(luauBuffer, contents.c_str(), contents.length());

    file.close();
    return 1;
}

static int file_write(lua_State* L)
{
    std::filesystem::path path = luaL_checkstring(L, 1);
    if (!checkPathSafety(L, path)) return 0;

    if (!std::filesystem::exists(path))
    {
        luaL_error(L, ("Expected file to exist. Path '" + path.generic_string() + "'.\n").c_str());
        lua_pop(L, 1);
        return 0;
    }

    bool isBuffer = lua_isbuffer(L, 2);
    std::ios::openmode openMode;
    if (isBuffer)
    {
        openMode = std::ios::binary;
    }
    else
    {
        openMode = std::ios::out;
    }

    std::ofstream file(path, openMode);
    if (!file.is_open())
    {
        std::cerr << "Failed to open file at '" << path.generic_string() << "'." << std::endl;
        lua_pushboolean(L, false);
        return 1;
    }

    void* content;

    if (isBuffer)
    {
        size_t len = 0;
        void* buff = luaL_checkbuffer(L, 2, &len);
        memcpy(content, (char*)buff, len);
    }
    else
    {
        content = (void*)luaL_checkstring(L, 2);
    }
    
    file << (char*)content;
    file.close();

    return 0;
}

static int file_newdir(lua_State* L)
{
    std::filesystem::path path = luaL_checkstring(L, 1);
    if (!checkPathSafety(L, path)) return 0;

    std::error_code ec;
    std::filesystem::create_directory(path, ec);

    if (ec)
    {
        std::cerr << "Failed to create directory at '" << path << "' with error: '" << ec.message() << std::endl;
        return 0;
    }

    return 0;
}

static int file_newfile(lua_State* L)
{
    std::filesystem::path path = luaL_checkstring(L, 1);
    if (!checkPathSafety(L, path)) return 0;

    std::ofstream file(path);
    if (!file.is_open())
    {
        std::cerr << "Failed to open file '" << path << "'." << std::endl;
        return 0;
    }

    file.close();

    return 0;
}

static int file_remove(lua_State* L)
{
    std::filesystem::path path = luaL_checkstring(L, 1);
    if (!checkPathSafety(L, path)) return 0;

    if (!std::filesystem::exists(path))
    {
        luaL_error(L, ("Expected file/directory to exist. Path '" + path.generic_string() + "'.\n").c_str());
        lua_pop(L, 1);
        return 0;
    }

    std::error_code ec;
    std::filesystem::remove_all(path, ec);

    if (ec)
    {
        std::cerr << "Failed to remove file '" << path << "' with error: '" << ec.message() << std::endl;
    }

    return 0;
}

static int file_copy(lua_State* L)
{
    std::filesystem::path path = luaL_checkstring(L, 1);
    std::filesystem::path destination = luaL_checkstring(L, 2);
    if (!checkPathSafety(L, path)) return 0;
    if (!checkPathSafety(L, destination)) return 0;

    if (!std::filesystem::exists(path))
    {
        luaL_error(L, ("Expected file/directory to exist. Path '" + path.generic_string() + "'.\n").c_str());
        lua_pop(L, 1);
        return 0;
    }

    std::error_code ec;
    std::filesystem::copy(path, destination, ec);

    if (ec)
    {
        std::cerr << "Failed to copy file from '" << path << "' to '" << destination << "' with error: '" << ec.message() << std::endl;
    }

    return 0;
}

static int file_move(lua_State* L)
{
    std::filesystem::path path = luaL_checkstring(L, 1);
    std::filesystem::path destination = luaL_checkstring(L, 2);
    if (!checkPathSafety(L, path)) return 0;
    if (!checkPathSafety(L, destination)) return 0;

    if (!std::filesystem::exists(path))
    {
        luaL_error(L, ("Expected file/directory to exist. Path '" + path.generic_string() + "'.\n").c_str());
        lua_pop(L, 1);
        return 0;
    }

    std::error_code ec;
    std::filesystem::rename(path, destination);

    if (ec)
    {
        std::cerr << "Failed to move file from '" << path << "' to '" << destination << "' with error: '" << ec.message() << std::endl;
    }

    return 0;
}

static int file_root(lua_State* L)
{
    lua_pushstring(L, Engine::GetInstance().GetGameRootFolder().generic_string().c_str());
    return 1;
}

static int file_appdata(lua_State* L)
{
    lua_pushstring(L, "NOT IMPLEMENTED!");
    return 0;
}

// Library registry

static const luaL_Reg filelib[] = {
    {"exists", file_exists},
    {"isfile", file_isfile},
    {"isdir", file_isdir},
    {"parentof", file_parentof},
    {"childrenof", file_childrenof},
    {"read", file_read},
    {"write", file_write},
    {"newdir", file_newdir},
    {"newfile", file_newfile},
    {"remove", file_remove},
    {"copy", file_copy},
    {"move", file_move},
    {"root", file_root},
    {"appdata", file_appdata},
    {NULL, NULL}
};

int luaopen_file(lua_State* L)
{
    luaL_register(L, LUA_FILELIBNAME, filelib);
    return 1;
}