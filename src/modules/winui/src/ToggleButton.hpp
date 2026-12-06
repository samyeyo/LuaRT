#pragma once

#include "Widget.hpp"

extern luart_type TToggleButton;
LUA_CONSTRUCTOR(ToggleButton);
LUA_PROPERTY_GET(ToggleButton, IsThreeState);
LUA_PROPERTY_SET(ToggleButton, IsThreeState);
extern const luaL_Reg ToggleButton_methods[];
extern const luaL_Reg ToggleButton_metafields[];
