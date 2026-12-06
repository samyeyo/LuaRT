#pragma once

#include "Widget.hpp"

extern luart_type TToggleSwitch;
LUA_CONSTRUCTOR(ToggleSwitch);
LUA_PROPERTY_GET(ToggleSwitch, IsOn);
LUA_PROPERTY_SET(ToggleSwitch, IsOn);
LUA_PROPERTY_GET(ToggleSwitch, Header);
LUA_PROPERTY_SET(ToggleSwitch, Header);
extern const luaL_Reg ToggleSwitch_methods[];
extern const luaL_Reg ToggleSwitch_metafields[];
