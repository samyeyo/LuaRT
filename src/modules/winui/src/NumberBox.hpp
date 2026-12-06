#pragma once

#include "Widget.hpp"

extern luart_type TNumberBox;
LUA_CONSTRUCTOR(NumberBox);
LUA_PROPERTY_GET(NumberBox, Value);
LUA_PROPERTY_SET(NumberBox, Value);
LUA_PROPERTY_GET(NumberBox, Minimum);
LUA_PROPERTY_SET(NumberBox, Minimum);
LUA_PROPERTY_GET(NumberBox, Maximum);
LUA_PROPERTY_SET(NumberBox, Maximum);
LUA_PROPERTY_GET(NumberBox, SmallChange);
LUA_PROPERTY_SET(NumberBox, SmallChange);
LUA_PROPERTY_GET(NumberBox, LargeChange);
LUA_PROPERTY_SET(NumberBox, LargeChange);
LUA_PROPERTY_GET(NumberBox, PlaceholderText);
LUA_PROPERTY_SET(NumberBox, PlaceholderText);
extern const luaL_Reg NumberBox_methods[];
extern const luaL_Reg NumberBox_metafields[];
