#pragma once

#include "Widget.hpp"

extern luart_type TTabView;
LUA_CONSTRUCTOR(TabView);
LUA_METHOD(TabView, AddTab);
LUA_METHOD(TabView, RemoveTab);
LUA_METHOD(TabView, Clear);
LUA_PROPERTY_GET(TabView, SelectedIndex);
LUA_PROPERTY_SET(TabView, SelectedIndex);
LUA_PROPERTY_GET(TabView, TabCount);
extern const luaL_Reg TabView_methods[];
extern const luaL_Reg TabView_metafields[];
