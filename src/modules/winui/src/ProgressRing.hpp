#pragma once

#include "Widget.hpp"

extern luart_type TProgressRing;
LUA_CONSTRUCTOR(ProgressRing);
LUA_PROPERTY_GET(ProgressRing, IsActive);
LUA_PROPERTY_SET(ProgressRing, IsActive);
LUA_PROPERTY_GET(ProgressRing, Minimum);
LUA_PROPERTY_SET(ProgressRing, Minimum);
LUA_PROPERTY_GET(ProgressRing, Maximum);
LUA_PROPERTY_SET(ProgressRing, Maximum);
LUA_PROPERTY_GET(ProgressRing, Value);
LUA_PROPERTY_SET(ProgressRing, Value);
extern const luaL_Reg ProgressRing_methods[];
extern const luaL_Reg ProgressRing_metafields[];
