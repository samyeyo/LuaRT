#pragma once

#include "Widget.hpp"

extern luart_type TMenuFlyoutItem;
LUA_CONSTRUCTOR(MenuFlyoutItem);
LUA_PROPERTY_GET(MenuFlyoutItem, Text);
LUA_PROPERTY_SET(MenuFlyoutItem, Text);
extern const luaL_Reg MenuFlyoutItem_methods[];
extern const luaL_Reg MenuFlyoutItem_metafields[];
