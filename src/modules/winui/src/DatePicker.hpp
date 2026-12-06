#pragma once

#include "Widget.hpp"

extern luart_type TDatePicker;
LUA_CONSTRUCTOR(DatePicker);
LUA_PROPERTY_GET(DatePicker, Date);
LUA_PROPERTY_SET(DatePicker, Date);
extern const luaL_Reg DatePicker_methods[];
extern const luaL_Reg DatePicker_metafields[];
