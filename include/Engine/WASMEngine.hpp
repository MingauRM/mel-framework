#include <iostream>

#include "lua.h"
#include "lualib.h"
#include "luacode.h"

class WASMEngine
{
    public:
        WASMEngine(const WASMEngine&) = delete;
        WASMEngine& operator=(const WASMEngine&) = delete;
        WASMEngine(WASMEngine&&) = delete;
        WASMEngine& operator=(WASMEngine&&) = delete;

        static WASMEngine& GetInstance()
        {
            static WASMEngine instance;
            return instance;
        }

        void LoadScript(std::string moduleName)
        {
            
        }

    private:
        WASMEngine() = default;
        ~WASMEngine() = default;
};