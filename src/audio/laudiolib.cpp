#include "lua.h"
#include "lualib.h"
#include "luaconf.h"

#include "audio.hpp"
ma_engine miniaudioEngine = Engine::GetMiniaudioEngine();

int audio_load(lua_State* L)
{
    size_t len;
    void* trackData = luaL_checkbuffer(L, 1, &len);

    ma_decoder decoder;

    ma_result decoderResult = ma_decoder_init_memory(trackData, len, NULL, &decoder);
    if (decoderResult != MA_SUCCESS)
    {
        return 0;
    }

    ma_sound sound;    
    ma_result soundResult = ma_sound_init_from_data_source(&miniaudioEngine, &decoder, NULL, NULL, &sound);
    if (soundResult != MA_SUCCESS)
    {
        return 0;
    }
    
    mel_audiotrack track;
    track.sound = sound;

    ma_decoder_uninit(&decoder);

    mel_pushaudiotrack(L, track);
    return 1;
}

int audio_play(lua_State* L)
{
    mel_audiotrack track = mel_checkaudiotrack(L, 1);
    ma_sound_start(&sound);

    return 0;
}

int audio_stop(lua_State* L)
{
    mel_audiotrack track = mel_checkaudiotrack(L, 1);
    ma_sound_stop(&sound);

    return 0;
}

int audio_pause(lua_State* L)
{
    mel_audiotrack track = mel_checkaudiotrack(L, 1);
    
}

int audio_resume(lua_State* L)
{}

int audio_setvolume(lua_State* L)
{}

int audio_setpitch(lua_State* L)
{}

int audio_setpan(lua_State* L)
{}

// int audio_setspeed(lua_State* L)
// {}

int audio_isplaying(lua_State* L)
{}

int luaopen_audio(lua_State* L)
{

}