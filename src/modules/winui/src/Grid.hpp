#pragma once

#include "Widget.hpp"

extern luart_type TGrid;
LUA_CONSTRUCTOR(Grid);
LUA_METHOD(Grid, Add);
LUA_METHOD(Grid, AddRow);
LUA_METHOD(Grid, AddColumn);
LUA_PROPERTY_GET(Grid, RowSpacing);
LUA_PROPERTY_SET(Grid, RowSpacing);
LUA_PROPERTY_GET(Grid, ColumnSpacing);
LUA_PROPERTY_SET(Grid, ColumnSpacing);
extern const luaL_Reg Grid_methods[];
extern const luaL_Reg Grid_metafields[];
