#pragma once

#include "Widget.hpp"

extern luart_type TInfoBadge;
LUA_CONSTRUCTOR(InfoBadge);
LUA_PROPERTY_GET(InfoBadge, Value);
LUA_PROPERTY_SET(InfoBadge, Value);
extern const luaL_Reg InfoBadge_methods[];
extern const luaL_Reg InfoBadge_metafields[];
