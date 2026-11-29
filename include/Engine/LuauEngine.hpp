#pragma once

#include <filesystem>
#include <fstream>

#include <iostream>

#include "lua.h"
#include "lualib.h"
#include "luacode.h"

#include "Luau/Compiler.h"
#include "RequireImplementation.hpp"

class LuauEngine
{
    private:
        ~LuauEngine()
        {
            lua_close(L);
        }

        LuauEngine()
        {
            L = luaL_newstate();
            if (!L)
            {
                std::cerr << "Failed to create Lua state." << std::endl;
            }

            luaL_openlibs(L);

            // Require implementation here

            luaL_sandbox(L);
        }

        lua_State* L;

    public:
        LuauEngine(const LuauEngine&) = delete;
        LuauEngine& operator=(const LuauEngine&) = delete;
        LuauEngine(LuauEngine&&) = delete;
        LuauEngine& operator=(LuauEngine&&) = delete;

        static LuauEngine& GetInstance()
        {
            static LuauEngine instance;
            return instance;
        }

        std::string CompileScript(const std::string& scriptPath, Luau::CompileOptions options) const
        {
            std::ifstream file(scriptPath, std::ios::in | std::ios::binary);
            if (!file)
            {
                std::cerr << "Could not open script file: '" << scriptPath << "'." << std::endl;
                return "";
            }

            std::string script(
                (std::istreambuf_iterator<char>(file)),
                std::istreambuf_iterator<char>()
            );
            file.close();

            std::string bytecode = Luau::compile(script, options);

            if (bytecode.empty()) {
                std::cerr << "Failed to compile script '" << scriptPath << "'." << std::endl;
                std::cerr << "Error: " << bytecode << std::endl;
                return "";
            }

            return bytecode;
        }

        int ExecuteBytecode(const std::string& chunkName, const std::string& bytecode) const
        {
            lua_State* T = lua_newthread(L);
            luaL_sandboxthread(T);

            int result = luau_load(T, chunkName.c_str(), bytecode.data(), bytecode.size(), 0);
            if (result != 0) {
                luaL_error(L, "Failed to load bytecode for module: %s", lua_tostring(L, -1));
                lua_pop(L, 1);
                return 0;
            }  

            int status = lua_resume(T, nullptr, 0);
            if (status != LUA_OK) {
                std::cout << (status == LUA_YIELD ? "Encountered an unexpected yield during Luau execution." : "Could not execute module: " + std::string(lua_tostring(T, -1)));
                lua_pop(L, 1);
                
                return 0;
            }

            lua_pop(L, 1);

            return 1;
        }
};