#pragma once

#include "Widget.hpp"

extern luart_type TFlyout;
LUA_CONSTRUCTOR(Flyout);
LUA_METHOD(Flyout, ShowAt);
LUA_PROPERTY_GET(Flyout, Content);
LUA_PROPERTY_SET(Flyout, Content);
extern const luaL_Reg Flyout_methods[];
extern const luaL_Reg Flyout_metafields[];
