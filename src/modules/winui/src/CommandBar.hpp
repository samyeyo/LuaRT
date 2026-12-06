#pragma once

#include "Widget.hpp"

extern luart_type TCommandBar;
LUA_CONSTRUCTOR(CommandBar);
LUA_METHOD(CommandBar, AddButton);
LUA_METHOD(CommandBar, AddSeparator);
LUA_PROPERTY_GET(CommandBar, IsOpen);
LUA_PROPERTY_SET(CommandBar, IsOpen);
extern const luaL_Reg CommandBar_methods[];
extern const luaL_Reg CommandBar_metafields[];
