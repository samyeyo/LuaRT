#pragma once

#include "Widget.hpp"

extern luart_type TContentDialog;
LUA_CONSTRUCTOR(ContentDialog);
LUA_METHOD(ContentDialog, ShowAsync);
LUA_PROPERTY_GET(ContentDialog, Title);
LUA_PROPERTY_SET(ContentDialog, Title);
LUA_PROPERTY_GET(ContentDialog, Content);
LUA_PROPERTY_SET(ContentDialog, Content);
LUA_PROPERTY_GET(ContentDialog, PrimaryButtonText);
LUA_PROPERTY_SET(ContentDialog, PrimaryButtonText);
LUA_PROPERTY_GET(ContentDialog, SecondaryButtonText);
LUA_PROPERTY_SET(ContentDialog, SecondaryButtonText);
LUA_PROPERTY_GET(ContentDialog, CloseButtonText);
LUA_PROPERTY_SET(ContentDialog, CloseButtonText);
LUA_PROPERTY_GET(ContentDialog, DefaultButton);
LUA_PROPERTY_SET(ContentDialog, DefaultButton);
extern const luaL_Reg ContentDialog_methods[];
extern const luaL_Reg ContentDialog_metafields[];
