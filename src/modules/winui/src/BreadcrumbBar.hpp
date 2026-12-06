#pragma once

#include "Widget.hpp"

extern luart_type TBreadcrumbBar;
LUA_CONSTRUCTOR(BreadcrumbBar);
LUA_PROPERTY_SET(BreadcrumbBar, ItemsSource);
extern const luaL_Reg BreadcrumbBar_methods[];
extern const luaL_Reg BreadcrumbBar_metafields[];
