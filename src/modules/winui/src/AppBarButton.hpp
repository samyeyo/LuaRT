#pragma once

#include "Widget.hpp"

extern luart_type TAppBarButton;
LUA_CONSTRUCTOR(AppBarButton);
LUA_PROPERTY_GET(AppBarButton, Label);
LUA_PROPERTY_SET(AppBarButton, Label);
LUA_PROPERTY_GET(AppBarButton, Icon);
LUA_PROPERTY_SET(AppBarButton, Icon);
extern const luaL_Reg AppBarButton_methods[];
extern const luaL_Reg AppBarButton_metafields[];
