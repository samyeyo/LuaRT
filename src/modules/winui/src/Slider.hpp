#pragma once

#include "Widget.hpp"

extern luart_type TSlider;
LUA_CONSTRUCTOR(Slider);
LUA_PROPERTY_GET(Slider, Value);
LUA_PROPERTY_SET(Slider, Value);
LUA_PROPERTY_GET(Slider, Minimum);
LUA_PROPERTY_SET(Slider, Minimum);
LUA_PROPERTY_GET(Slider, Maximum);
LUA_PROPERTY_SET(Slider, Maximum);
LUA_PROPERTY_GET(Slider, StepFrequency);
LUA_PROPERTY_SET(Slider, StepFrequency);
LUA_PROPERTY_GET(Slider, TickFrequency);
LUA_PROPERTY_SET(Slider, TickFrequency);
LUA_PROPERTY_GET(Slider, Orientation);
LUA_PROPERTY_SET(Slider, Orientation);
extern const luaL_Reg Slider_methods[];
extern const luaL_Reg Slider_metafields[];
