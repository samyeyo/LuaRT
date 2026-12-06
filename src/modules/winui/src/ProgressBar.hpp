#pragma once

#include "Widget.hpp"

extern luart_type TProgressBar;
LUA_CONSTRUCTOR(ProgressBar);
LUA_PROPERTY_GET(ProgressBar, Minimum);
LUA_PROPERTY_SET(ProgressBar, Minimum);
LUA_PROPERTY_GET(ProgressBar, Maximum);
LUA_PROPERTY_SET(ProgressBar, Maximum);
LUA_PROPERTY_GET(ProgressBar, Value);
LUA_PROPERTY_SET(ProgressBar, Value);
LUA_PROPERTY_GET(ProgressBar, IsIndeterminate);
LUA_PROPERTY_SET(ProgressBar, IsIndeterminate);
LUA_PROPERTY_GET(ProgressBar, ShowError);
LUA_PROPERTY_SET(ProgressBar, ShowError);
LUA_PROPERTY_GET(ProgressBar, ShowPaused);
LUA_PROPERTY_SET(ProgressBar, ShowPaused);
extern const luaL_Reg ProgressBar_methods[];
extern const luaL_Reg ProgressBar_metafields[];
