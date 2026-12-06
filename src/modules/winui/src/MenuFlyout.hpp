#pragma once

#include "Widget.hpp"

extern luart_type TMenuFlyout;
LUA_CONSTRUCTOR(MenuFlyout);
LUA_METHOD(MenuFlyout, ShowAt);
extern const luaL_Reg MenuFlyout_methods[];
extern const luaL_Reg MenuFlyout_metafields[];
