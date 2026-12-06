#pragma once

#include "Widget.hpp"

extern luart_type TItemsRepeater;
LUA_CONSTRUCTOR(ItemsRepeater);
LUA_PROPERTY_SET(ItemsRepeater, ItemsSource);
LUA_PROPERTY_SET(ItemsRepeater, ItemTemplate);
extern const luaL_Reg ItemsRepeater_methods[];
extern const luaL_Reg ItemsRepeater_metafields[];
