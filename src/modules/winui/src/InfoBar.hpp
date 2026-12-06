#pragma once

#include "Widget.hpp"

extern luart_type TInfoBar;
LUA_CONSTRUCTOR(InfoBar);
LUA_PROPERTY_GET(InfoBar, Title);
LUA_PROPERTY_SET(InfoBar, Title);
LUA_PROPERTY_GET(InfoBar, Message);
LUA_PROPERTY_SET(InfoBar, Message);
LUA_PROPERTY_GET(InfoBar, IsOpen);
LUA_PROPERTY_SET(InfoBar, IsOpen);
LUA_PROPERTY_GET(InfoBar, IsClosable);
LUA_PROPERTY_SET(InfoBar, IsClosable);
LUA_PROPERTY_GET(InfoBar, IsIconVisible);
LUA_PROPERTY_SET(InfoBar, IsIconVisible);
LUA_PROPERTY_GET(InfoBar, Severity);
LUA_PROPERTY_SET(InfoBar, Severity);
extern const luaL_Reg InfoBar_methods[];
extern const luaL_Reg InfoBar_metafields[];
