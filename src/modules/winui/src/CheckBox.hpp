#pragma once

#include "Widget.hpp"

extern luart_type TCheckBox;
LUA_CONSTRUCTOR(CheckBox);
LUA_PROPERTY_GET(CheckBox, IsThreeState);
LUA_PROPERTY_SET(CheckBox, IsThreeState);
extern const luaL_Reg CheckBox_methods[];
extern const luaL_Reg CheckBox_metafields[];
