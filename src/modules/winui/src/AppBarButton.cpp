#include "pch.h"
#include "AppBarButton.hpp"

using namespace winrt;
using namespace Microsoft::UI::Xaml::Controls;

luart_type TAppBarButton;

LUAWINRT_STRING_GET(AppBarButton, Label, AppBarButton, Label)
LUAWINRT_STRING_SET(AppBarButton, Label, AppBarButton, Label)

LUA_PROPERTY_GET(AppBarButton, Icon) {
    auto value = UIGetControl<AppBarButton>(L, 1, TAppBarButton, [](auto control) -> hstring {
        return control.Icon().try_as<FontIcon>() ? control.Icon().as<FontIcon>().Glyph() : hstring();
    });
    if (value.empty())
        lua_pushnil(L);
    else
        lua_pushwstring(L, value.c_str());
    return 1;
}

LUA_PROPERTY_SET(AppBarButton, Icon) {
    hstring glyph;
    if (!lua_isnil(L, 2)) {
        auto text = lua_towstring(L, 2);
        glyph = hstring(text);
        free(text);
    }
    UISetControl<AppBarButton>(L, 1, TAppBarButton, [glyph](auto control) {
        if (glyph.empty()) {
            control.Icon(nullptr);
            return;
        }
        FontIcon icon;
        icon.Glyph(glyph);
        control.Icon(icon);
    });
    return 0;
}

LUA_CONSTRUCTOR(AppBarButton) {
    auto value = CreateWidgetControl<AppBarButton>(L);
    auto* ctrl = InitializeWidget(L, value, TAppBarButton);
    REGISTER_EVENT(Click);
    return 1;
}

OBJECT_MEMBERS(AppBarButton)
    READWRITE_PROPERTY(AppBarButton, Label)
    READWRITE_PROPERTY(AppBarButton, Icon)
END

OBJECT_METAFIELDS(AppBarButton)
    {"__metaindex", Widget___metaindex},
    {"__metanewindex", Widget___metanewindex},
    {"__gc", Widget___gc},
END
