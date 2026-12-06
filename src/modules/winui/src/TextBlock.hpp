#pragma once

#include "Widget.hpp"

extern luart_type TTextBlock;
LUA_CONSTRUCTOR(TextBlock);
LUA_PROPERTY_GET(TextBlock, Text);
LUA_PROPERTY_SET(TextBlock, Text);
LUA_PROPERTY_GET(TextBlock, FontSize);
LUA_PROPERTY_SET(TextBlock, FontSize);
LUA_PROPERTY_GET(TextBlock, TextWrapping);
LUA_PROPERTY_SET(TextBlock, TextWrapping);
LUA_PROPERTY_GET(TextBlock, TextAlignment);
LUA_PROPERTY_SET(TextBlock, TextAlignment);
extern const luaL_Reg TextBlock_methods[];
extern const luaL_Reg TextBlock_metafields[];
