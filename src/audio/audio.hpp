#include "lua.h"
#include "lualib.h"
#include "luaconf.h"

#include "engine.hpp"

typedef struct
{
    ma_sound sound;
    float volume = 1.0f;
    float pitch = 1.0f;
    float pan = 0.0f;

} mel_audiotrack;

int mel_pushaudiotrack(lua_State* L, mel_audiotrack track)
{

}

int mel_checkaudiotrack(lua_State* L, int nArg)
{

}

int audio_load(lua_State* L);

int audio_play(lua_State* L);
int audio_stop(lua_State* L);

int audio_pause(lua_State* L);
int audio_resume(lua_State* L);

int audio_setvolume(lua_State* L);
int audio_setpitch(lua_State* L);
// int audio_setspeed(lua_State* L);
int audio_setpan(lua_State* L);
int audio_setlooping(lua_State* L);

int audio_isplaying(lua_State* L);

int luaopen_audio(lua_State* L);