#pragma once

#include "Widget.hpp"

extern luart_type TScrollViewer;
LUA_CONSTRUCTOR(ScrollViewer);
LUA_PROPERTY_GET(ScrollViewer, HorizontalScrollBarVisibility);
LUA_PROPERTY_SET(ScrollViewer, HorizontalScrollBarVisibility);
LUA_PROPERTY_GET(ScrollViewer, VerticalScrollBarVisibility);
LUA_PROPERTY_SET(ScrollViewer, VerticalScrollBarVisibility);
LUA_PROPERTY_GET(ScrollViewer, HorizontalScrollMode);
LUA_PROPERTY_SET(ScrollViewer, HorizontalScrollMode);
LUA_PROPERTY_GET(ScrollViewer, VerticalScrollMode);
LUA_PROPERTY_SET(ScrollViewer, VerticalScrollMode);
LUA_PROPERTY_GET(ScrollViewer, HorizontalOffset);
LUA_PROPERTY_GET(ScrollViewer, VerticalOffset);
LUA_PROPERTY_GET(ScrollViewer, ScrollableWidth);
LUA_PROPERTY_GET(ScrollViewer, ScrollableHeight);
extern const luaL_Reg ScrollViewer_methods[];
extern const luaL_Reg ScrollViewer_metafields[];
