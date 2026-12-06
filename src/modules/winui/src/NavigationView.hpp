#pragma once

#include "Widget.hpp"

extern luart_type TNavigationView;
LUA_CONSTRUCTOR(NavigationView);
LUA_PROPERTY_GET(NavigationView, SelectedItem);
LUA_PROPERTY_SET(NavigationView, SelectedItem);
LUA_PROPERTY_GET(NavigationView, IsPaneOpen);
LUA_PROPERTY_SET(NavigationView, IsPaneOpen);
LUA_PROPERTY_GET(NavigationView, IsSettingsVisible);
LUA_PROPERTY_SET(NavigationView, IsSettingsVisible);
LUA_PROPERTY_GET(NavigationView, IsBackButtonVisible);
LUA_PROPERTY_SET(NavigationView, IsBackButtonVisible);
LUA_PROPERTY_GET(NavigationView, PaneDisplayMode);
LUA_PROPERTY_SET(NavigationView, PaneDisplayMode);
extern const luaL_Reg NavigationView_methods[];
extern const luaL_Reg NavigationView_metafields[];
