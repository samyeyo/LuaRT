#pragma once

#include "Widget.hpp"

extern luart_type TCalendarDatePicker;
LUA_CONSTRUCTOR(CalendarDatePicker);
LUA_PROPERTY_GET(CalendarDatePicker, Date);
LUA_PROPERTY_SET(CalendarDatePicker, Date);
extern const luaL_Reg CalendarDatePicker_methods[];
extern const luaL_Reg CalendarDatePicker_metafields[];
