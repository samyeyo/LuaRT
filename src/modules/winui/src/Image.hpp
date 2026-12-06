#pragma once

#include "Widget.hpp"

extern luart_type TImage;
LUA_CONSTRUCTOR(Image);
LUA_PROPERTY_GET(Image, Source);
LUA_PROPERTY_SET(Image, Source);
LUA_PROPERTY_GET(Image, Stretch);
LUA_PROPERTY_SET(Image, Stretch);
extern const luaL_Reg Image_methods[];
extern const luaL_Reg Image_metafields[];
