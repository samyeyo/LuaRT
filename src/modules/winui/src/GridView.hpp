#pragma once

#include "Widget.hpp"

extern luart_type TGridView;
LUA_CONSTRUCTOR(GridView);
LUA_PROPERTY_GET(GridView, Items);
LUA_PROPERTY_SET(GridView, Items);
LUA_PROPERTY_GET(GridView, SelectedIndex);
LUA_PROPERTY_SET(GridView, SelectedIndex);
LUA_PROPERTY_GET(GridView, SelectedItem);
extern const luaL_Reg GridView_methods[];
extern const luaL_Reg GridView_metafields[];
