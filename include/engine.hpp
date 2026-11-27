#pragma once

#include <filesystem>

#include "lua.h"
#include "lualib.h"
#include "luacode.h"
#include "luaconf.h"

#include "Luau/Compiler.h"

#include "custom_types.hpp"
#include "task_scheduler.hpp"

#define MINIAUDIO_IMPLEMENTATION
#include "miniaudio.h"

// #include "require_host.hpp"

class Engine
{
    private:
        ~Engine() = default;
        Engine()
        {
            L = luaL_newstate();
            if (!L)
            {
                std::cerr << "Failed to create Lua state." << "\n";
            }

            ma_result result;
            ma_engine engine;

            result = ma_engine_init(NULL, &engine);
            if (result != MA_SUCCESS)
            {
                std::cerr << "Failed to initialize miniaudio." << std::endl;
            }

            miniaudioEngine = engine;

            luaL_openlibs(L);
            luaopen_file(L);
            // luaopen_audio(L);

            // luaopen_require(L, configure_require, user_context);
            luaL_sandbox(L);
        }

        TaskScheduler& task_scheduler = TaskScheduler::GetInstance();
        std::filesystem::path GAME_ROOT;

        lua_State* L;
        ma_engine miniaudioEngine;
        // void* user_context;

    public:
        Engine(const Engine&) = delete;
        Engine& operator=(const Engine&) = delete;

        static Engine& GetInstance()
        {
            static Engine instance;
            return instance;
        }

        std::filesystem::path GetGameRootFolder() const
        {
            return GAME_ROOT;
        }

        void SetGameRoot(std::filesystem::path root)
        {
            GAME_ROOT = root;
        }

        // void SetUserContext(void* ctx)
        // {
        //     user_context = ctx;
        // }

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

            int topres = lua_gettop(T);
            int result = luau_load(T, chunkName.c_str(), bytecode.data(), bytecode.size(), 0);
            if (result != 0) {
                luaL_error(L, "Failed to load bytecode for module: %s", lua_tostring(L, -1));
                lua_pop(L, 1);
                return 0;
            }  

            int status = lua_resume(T, nullptr, 0);
            if (status != LUA_OK) {
                std::cout << (status == LUA_YIELD ? "Encountered an unexpected yield during Luau execution." : "Could not execute module: " + std::string(lua_tostring(T, -1)));
                lua_pop(L, -1);
                
                return 0;
            }

            lua_pop(L, 1);

            return 1;
        }

        ma_engine GetMiniaudioEngine()
        {
            return miniaudioEngine;
        }
};