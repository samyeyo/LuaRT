#include "pch.h"
#include "TextBlock.hpp"
#include "TextProperties.hpp"

using namespace winrt;
using namespace Microsoft::UI::Xaml;
using namespace Microsoft::UI::Xaml::Controls;

luart_type TTextBlock;

LUAWINRT_STRING_GET(TextBlock, Text, TextBlock, Text)
LUAWINRT_STRING_SET(TextBlock, Text, TextBlock, Text)

LUA_PROPERTY_GET(TextBlock, FontSize) {
    auto value = UIGetControl<TextBlock>(L, 1, TTextBlock, [](auto control) {
        return control.FontSize();
    });
    lua_pushnumber(L, value);
    return 1;
}

LUA_PROPERTY_SET(TextBlock, FontSize) {
    auto value = luaL_checknumber(L, 2);
    UISetControl<TextBlock>(L, 1, TTextBlock, [value](auto control) {
        control.FontSize(value);
    });
    return 0;
}

LUA_PROPERTY_GET(TextBlock, TextWrapping) {
    auto value = UIGetControl<TextBlock>(L, 1, TTextBlock, [](auto control) {
        return control.TextWrapping();
    });
    lua_pushstring(L, winui_text::ToWrapping(value));
    return 1;
}

LUA_PROPERTY_SET(TextBlock, TextWrapping) {
    auto value = winui_text::FromWrapping(L, 2);
    UISetControl<TextBlock>(L, 1, TTextBlock, [value](auto control) {
        control.TextWrapping(value);
    });
    return 0;
}

LUA_PROPERTY_GET(TextBlock, TextAlignment) {
    auto value = UIGetControl<TextBlock>(L, 1, TTextBlock, [](auto control) {
        return control.TextAlignment();
    });
    lua_pushstring(L, winui_text::ToAlignment(value));
    return 1;
}

LUA_PROPERTY_SET(TextBlock, TextAlignment) {
    auto value = winui_text::FromAlignment(L, 2);
    UISetControl<TextBlock>(L, 1, TTextBlock, [value](auto control) {
        control.TextAlignment(value);
    });
    return 0;
}

LUA_CONSTRUCTOR(TextBlock) {
    auto value = CreateWidgetControl<TextBlock>(L);
    InitializeWidget(L, value, TTextBlock);
    return 1;
}

OBJECT_MEMBERS(TextBlock)
    READWRITE_PROPERTY(TextBlock, Text)
    READWRITE_PROPERTY(TextBlock, FontSize)
    READWRITE_PROPERTY(TextBlock, TextWrapping)
    READWRITE_PROPERTY(TextBlock, TextAlignment)
END

OBJECT_METAFIELDS(TextBlock)
    {"__metaindex", Widget___metaindex},
    {"__metanewindex", Widget___metanewindex},
    {"__gc", Widget___gc},
END
