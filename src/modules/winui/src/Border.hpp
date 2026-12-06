#pragma once

#include "Widget.hpp"

extern luart_type TBorder;
LUA_CONSTRUCTOR(Border);
LUA_PROPERTY_GET(Border, Content);
LUA_PROPERTY_SET(Border, Content);
LUA_PROPERTY_GET(Border, Padding);
LUA_PROPERTY_SET(Border, Padding);
LUA_PROPERTY_GET(Border, BorderThickness);
LUA_PROPERTY_SET(Border, BorderThickness);
LUA_PROPERTY_GET(Border, CornerRadius);
LUA_PROPERTY_SET(Border, CornerRadius);
LUA_PROPERTY_GET(Border, Background);
LUA_PROPERTY_SET(Border, Background);
LUA_PROPERTY_GET(Border, BorderBrush);
LUA_PROPERTY_SET(Border, BorderBrush);
extern const luaL_Reg Border_methods[];
extern const luaL_Reg Border_metafields[];
