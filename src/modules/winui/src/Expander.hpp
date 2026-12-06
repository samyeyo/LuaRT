#pragma once

#include "Widget.hpp"

extern luart_type TExpander;
LUA_CONSTRUCTOR(Expander);
LUA_PROPERTY_GET(Expander, Header);
LUA_PROPERTY_SET(Expander, Header);
LUA_PROPERTY_GET(Expander, IsExpanded);
LUA_PROPERTY_SET(Expander, IsExpanded);
LUA_PROPERTY_GET(Expander, ExpandDirection);
LUA_PROPERTY_SET(Expander, ExpandDirection);
extern const luaL_Reg Expander_methods[];
extern const luaL_Reg Expander_metafields[];
