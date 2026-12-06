#pragma once

#include "Widget.hpp"

extern luart_type TTimePicker;
LUA_CONSTRUCTOR(TimePicker);
LUA_PROPERTY_GET(TimePicker, Time);
LUA_PROPERTY_SET(TimePicker, Time);
extern const luaL_Reg TimePicker_methods[];
extern const luaL_Reg TimePicker_metafields[];
