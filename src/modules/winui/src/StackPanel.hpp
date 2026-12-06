#pragma once

#include "Widget.hpp"

extern luart_type TStackPanel;
LUA_CONSTRUCTOR(StackPanel);
LUA_METHOD(StackPanel, Add);
LUA_PROPERTY_GET(StackPanel, Spacing);
LUA_PROPERTY_SET(StackPanel, Spacing);
LUA_PROPERTY_GET(StackPanel, Orientation);
LUA_PROPERTY_SET(StackPanel, Orientation);
extern const luaL_Reg StackPanel_methods[];
extern const luaL_Reg StackPanel_metafields[];
