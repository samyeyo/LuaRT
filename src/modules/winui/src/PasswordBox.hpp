#pragma once

#include "Widget.hpp"

extern luart_type TPasswordBox;
LUA_CONSTRUCTOR(PasswordBox);
LUA_PROPERTY_GET(PasswordBox, Password);
LUA_PROPERTY_SET(PasswordBox, Password);
LUA_PROPERTY_GET(PasswordBox, PlaceholderText);
LUA_PROPERTY_SET(PasswordBox, PlaceholderText);
extern const luaL_Reg PasswordBox_methods[];
extern const luaL_Reg PasswordBox_metafields[];
