#include "pch.h"
#include "ScrollViewer.hpp"

using namespace winrt;
using namespace Microsoft::UI::Xaml::Controls;

luart_type TScrollViewer;

static ScrollBarVisibility ScrollBarVisibilityFromLua(lua_State* L, int index) {
    const char* value = luaL_checkstring(L, index);
    if (strcmp(value, "Disabled") == 0) return ScrollBarVisibility::Disabled;
    if (strcmp(value, "Auto") == 0) return ScrollBarVisibility::Auto;
    if (strcmp(value, "Hidden") == 0) return ScrollBarVisibility::Hidden;
    if (strcmp(value, "Visible") == 0) return ScrollBarVisibility::Visible;
    luaL_error(L, "Invalid ScrollViewer scroll bar visibility '%s'", value);
    return ScrollBarVisibility::Auto;
}

static const char* ScrollBarVisibilityToLua(ScrollBarVisibility value) {
    switch (value) {
    case ScrollBarVisibility::Auto: return "Auto";
    case ScrollBarVisibility::Hidden: return "Hidden";
    case ScrollBarVisibility::Visible: return "Visible";
    case ScrollBarVisibility::Disabled:
    default: return "Disabled";
    }
}

static ScrollMode ScrollModeFromLua(lua_State* L, int index) {
    const char* value = luaL_checkstring(L, index);
    if (strcmp(value, "Disabled") == 0) return ScrollMode::Disabled;
    if (strcmp(value, "Enabled") == 0) return ScrollMode::Enabled;
    if (strcmp(value, "Auto") == 0) return ScrollMode::Auto;
    luaL_error(L, "Invalid ScrollViewer scroll mode '%s'", value);
    return ScrollMode::Auto;
}

static const char* ScrollModeToLua(ScrollMode value) {
    switch (value) {
    case ScrollMode::Enabled: return "Enabled";
    case ScrollMode::Auto: return "Auto";
    case ScrollMode::Disabled:
    default: return "Disabled";
    }
}

LUA_PROPERTY_GET(ScrollViewer, HorizontalScrollBarVisibility) {
    auto value = UIGetControl<ScrollViewer>(L, 1, TScrollViewer, [](auto control) {
        return control.HorizontalScrollBarVisibility();
    });
    lua_pushstring(L, ScrollBarVisibilityToLua(value));
    return 1;
}

LUA_PROPERTY_SET(ScrollViewer, HorizontalScrollBarVisibility) {
    auto value = ScrollBarVisibilityFromLua(L, 2);
    UISetControl<ScrollViewer>(L, 1, TScrollViewer, [value](auto control) {
        control.HorizontalScrollBarVisibility(value);
    });
    return 0;
}

LUA_PROPERTY_GET(ScrollViewer, VerticalScrollBarVisibility) {
    auto value = UIGetControl<ScrollViewer>(L, 1, TScrollViewer, [](auto control) {
        return control.VerticalScrollBarVisibility();
    });
    lua_pushstring(L, ScrollBarVisibilityToLua(value));
    return 1;
}

LUA_PROPERTY_SET(ScrollViewer, VerticalScrollBarVisibility) {
    auto value = ScrollBarVisibilityFromLua(L, 2);
    UISetControl<ScrollViewer>(L, 1, TScrollViewer, [value](auto control) {
        control.VerticalScrollBarVisibility(value);
    });
    return 0;
}

LUA_PROPERTY_GET(ScrollViewer, HorizontalScrollMode) {
    auto value = UIGetControl<ScrollViewer>(L, 1, TScrollViewer, [](auto control) {
        return control.HorizontalScrollMode();
    });
    lua_pushstring(L, ScrollModeToLua(value));
    return 1;
}

LUA_PROPERTY_SET(ScrollViewer, HorizontalScrollMode) {
    auto value = ScrollModeFromLua(L, 2);
    UISetControl<ScrollViewer>(L, 1, TScrollViewer, [value](auto control) {
        control.HorizontalScrollMode(value);
    });
    return 0;
}

LUA_PROPERTY_GET(ScrollViewer, VerticalScrollMode) {
    auto value = UIGetControl<ScrollViewer>(L, 1, TScrollViewer, [](auto control) {
        return control.VerticalScrollMode();
    });
    lua_pushstring(L, ScrollModeToLua(value));
    return 1;
}

LUA_PROPERTY_SET(ScrollViewer, VerticalScrollMode) {
    auto value = ScrollModeFromLua(L, 2);
    UISetControl<ScrollViewer>(L, 1, TScrollViewer, [value](auto control) {
        control.VerticalScrollMode(value);
    });
    return 0;
}

LUAWINRT_DOUBLE_GET(ScrollViewer, HorizontalOffset, ScrollViewer, HorizontalOffset)
LUAWINRT_DOUBLE_GET(ScrollViewer, VerticalOffset, ScrollViewer, VerticalOffset)
LUAWINRT_DOUBLE_GET(ScrollViewer, ScrollableWidth, ScrollViewer, ScrollableWidth)
LUAWINRT_DOUBLE_GET(ScrollViewer, ScrollableHeight, ScrollViewer, ScrollableHeight)

LUA_CONSTRUCTOR(ScrollViewer) {
    auto value = CreateWidgetControl<ScrollViewer>(L);
    InitializeWidget(L, value, TScrollViewer);
    return 1;
}

OBJECT_MEMBERS(ScrollViewer)
    READWRITE_PROPERTY(ScrollViewer, HorizontalScrollBarVisibility)
    READWRITE_PROPERTY(ScrollViewer, VerticalScrollBarVisibility)
    READWRITE_PROPERTY(ScrollViewer, HorizontalScrollMode)
    READWRITE_PROPERTY(ScrollViewer, VerticalScrollMode)
    READONLY_PROPERTY(ScrollViewer, HorizontalOffset)
    READONLY_PROPERTY(ScrollViewer, VerticalOffset)
    READONLY_PROPERTY(ScrollViewer, ScrollableWidth)
    READONLY_PROPERTY(ScrollViewer, ScrollableHeight)
    {"get_Content", Widget_getContent},
    {"set_Content", Widget_setContent},
END

OBJECT_METAFIELDS(ScrollViewer)
    {"__metaindex", Widget___metaindex},
    {"__metanewindex", Widget___metanewindex},
    {"__gc", Widget___gc},
END
