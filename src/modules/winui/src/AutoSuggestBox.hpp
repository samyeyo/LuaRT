#pragma once

#include "Widget.hpp"

extern luart_type TAutoSuggestBox;
LUA_CONSTRUCTOR(AutoSuggestBox);
LUA_PROPERTY_GET(AutoSuggestBox, IsSuggestionListOpen);
LUA_PROPERTY_SET(AutoSuggestBox, IsSuggestionListOpen);
LUA_PROPERTY_GET(AutoSuggestBox, Text);
LUA_PROPERTY_SET(AutoSuggestBox, Text);
LUA_PROPERTY_GET(AutoSuggestBox, PlaceholderText);
LUA_PROPERTY_SET(AutoSuggestBox, PlaceholderText);
LUA_PROPERTY_SET(AutoSuggestBox, Suggestions);
extern const luaL_Reg AutoSuggestBox_methods[];
extern const luaL_Reg AutoSuggestBox_metafields[];
