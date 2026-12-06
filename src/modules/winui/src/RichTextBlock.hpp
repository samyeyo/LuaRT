#pragma once

#include "Widget.hpp"

extern luart_type TRichTextBlock;
LUA_CONSTRUCTOR(RichTextBlock);
LUA_PROPERTY_GET(RichTextBlock, Text);
LUA_PROPERTY_SET(RichTextBlock, Text);
LUA_PROPERTY_GET(RichTextBlock, TextWrapping);
LUA_PROPERTY_SET(RichTextBlock, TextWrapping);
LUA_PROPERTY_GET(RichTextBlock, TextAlignment);
LUA_PROPERTY_SET(RichTextBlock, TextAlignment);
LUA_PROPERTY_GET(RichTextBlock, IsTextSelectionEnabled);
LUA_PROPERTY_SET(RichTextBlock, IsTextSelectionEnabled);
extern const luaL_Reg RichTextBlock_methods[];
extern const luaL_Reg RichTextBlock_metafields[];
