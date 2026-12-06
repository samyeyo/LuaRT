#pragma once

#include "Widget.hpp"

extern luart_type TRadioButton;
LUA_CONSTRUCTOR(RadioButton);
LUA_PROPERTY_GET(RadioButton, GroupName);
LUA_PROPERTY_SET(RadioButton, GroupName);
extern const luaL_Reg RadioButton_methods[];
extern const luaL_Reg RadioButton_metafields[];
