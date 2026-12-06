#pragma once

#include "Widget.hpp"

extern luart_type TTextBox;
LUA_CONSTRUCTOR(TextBox);
LUA_PROPERTY_GET(TextBox, Text);
LUA_PROPERTY_SET(TextBox, Text);
LUA_PROPERTY_GET(TextBox, PlaceholderText);
LUA_PROPERTY_SET(TextBox, PlaceholderText);
LUA_PROPERTY_GET(TextBox, IsReadOnly);
LUA_PROPERTY_SET(TextBox, IsReadOnly);
LUA_PROPERTY_GET(TextBox, AcceptsReturn);
LUA_PROPERTY_SET(TextBox, AcceptsReturn);
extern const luaL_Reg TextBox_methods[];
extern const luaL_Reg TextBox_metafields[];
