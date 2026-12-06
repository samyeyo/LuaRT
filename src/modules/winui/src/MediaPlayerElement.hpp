#pragma once

#include "Widget.hpp"

extern luart_type TMediaPlayerElement;
LUA_CONSTRUCTOR(MediaPlayerElement);
LUA_PROPERTY_GET(MediaPlayerElement, Source);
LUA_PROPERTY_SET(MediaPlayerElement, Source);
LUA_PROPERTY_GET(MediaPlayerElement, AutoPlay);
LUA_PROPERTY_SET(MediaPlayerElement, AutoPlay);
LUA_PROPERTY_GET(MediaPlayerElement, AreTransportControlsEnabled);
LUA_PROPERTY_SET(MediaPlayerElement, AreTransportControlsEnabled);
LUA_PROPERTY_GET(MediaPlayerElement, AutoHide);
LUA_PROPERTY_SET(MediaPlayerElement, AutoHide);
LUA_METHOD(MediaPlayerElement, Play);
LUA_METHOD(MediaPlayerElement, Pause);
LUA_METHOD(MediaPlayerElement, Stop);
extern const luaL_Reg MediaPlayerElement_methods[];
extern const luaL_Reg MediaPlayerElement_metafields[];

void ShutdownMediaPlayers();
