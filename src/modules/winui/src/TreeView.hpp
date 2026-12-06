#pragma once

#include "Widget.hpp"

extern luart_type TTreeView;
LUA_CONSTRUCTOR(TreeView);
LUA_PROPERTY_GET(TreeView, SelectionMode);
LUA_PROPERTY_SET(TreeView, SelectionMode);
extern const luaL_Reg TreeView_methods[];
extern const luaL_Reg TreeView_metafields[];
