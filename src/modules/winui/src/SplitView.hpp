#pragma once

#include "Widget.hpp"

extern luart_type TSplitView;
LUA_CONSTRUCTOR(SplitView);
LUA_PROPERTY_GET(SplitView, IsPaneOpen);
LUA_PROPERTY_SET(SplitView, IsPaneOpen);
LUA_PROPERTY_GET(SplitView, PanePlacement);
LUA_PROPERTY_SET(SplitView, PanePlacement);
LUA_PROPERTY_GET(SplitView, DisplayMode);
LUA_PROPERTY_SET(SplitView, DisplayMode);
LUA_PROPERTY_GET(SplitView, OpenPaneLength);
LUA_PROPERTY_SET(SplitView, OpenPaneLength);
extern const luaL_Reg SplitView_methods[];
extern const luaL_Reg SplitView_metafields[];
