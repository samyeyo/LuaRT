#pragma once

#include "Widget.hpp"

extern luart_type TListView;
LUA_CONSTRUCTOR(ListView);
LUA_PROPERTY_GET(ListView, Items);
LUA_PROPERTY_SET(ListView, Items);
LUA_PROPERTY_GET(ListView, SelectedIndex);
LUA_PROPERTY_SET(ListView, SelectedIndex);
LUA_PROPERTY_GET(ListView, SelectedItem);
extern const luaL_Reg ListView_methods[];
extern const luaL_Reg ListView_metafields[];
