#pragma once

#include "Widget.hpp"

extern luart_type TComboBox;
LUA_CONSTRUCTOR(ComboBox);
LUA_PROPERTY_GET(ComboBox, SelectedIndex);
LUA_PROPERTY_SET(ComboBox, SelectedIndex);
LUA_PROPERTY_GET(ComboBox, SelectedItem);
LUA_PROPERTY_SET(ComboBox, SelectedItem);
LUA_PROPERTY_GET(ComboBox, PlaceholderText);
LUA_PROPERTY_SET(ComboBox, PlaceholderText);
extern const luaL_Reg ComboBox_methods[];
extern const luaL_Reg ComboBox_metafields[];
