#include "pch.h"
#include "SplitView.hpp"

using namespace winrt;
using namespace Microsoft::UI::Xaml::Controls;

luart_type TSplitView;

LUAWINRT_BOOL_GET(SplitView, IsPaneOpen, SplitView, IsPaneOpen)
LUAWINRT_BOOL_SET(SplitView, IsPaneOpen, SplitView, IsPaneOpen)

static SplitViewPanePlacement PanePlacementFromLua(lua_State* L, int index) {
    const char* value = luaL_checkstring(L, index);
    if (strcmp(value, "Left") == 0) return SplitViewPanePlacement::Left;
    if (strcmp(value, "Right") == 0) return SplitViewPanePlacement::Right;
    luaL_error(L, "Invalid SplitView.PanePlacement '%s'", value);
    return SplitViewPanePlacement::Left;
}

static const char* PanePlacementToLua(SplitViewPanePlacement value) {
    switch (value) {
    case SplitViewPanePlacement::Right: return "Right";
    case SplitViewPanePlacement::Left:
    default: return "Left";
    }
}

static SplitViewDisplayMode DisplayModeFromLua(lua_State* L, int index) {
    const char* value = luaL_checkstring(L, index);
    if (strcmp(value, "Overlay") == 0) return SplitViewDisplayMode::Overlay;
    if (strcmp(value, "Inline") == 0) return SplitViewDisplayMode::Inline;
    if (strcmp(value, "CompactOverlay") == 0) return SplitViewDisplayMode::CompactOverlay;
    if (strcmp(value, "CompactInline") == 0) return SplitViewDisplayMode::CompactInline;
    luaL_error(L, "Invalid SplitView.DisplayMode '%s'", value);
    return SplitViewDisplayMode::Overlay;
}

static const char* DisplayModeToLua(SplitViewDisplayMode value) {
    switch (value) {
    case SplitViewDisplayMode::Inline: return "Inline";
    case SplitViewDisplayMode::CompactOverlay: return "CompactOverlay";
    case SplitViewDisplayMode::CompactInline: return "CompactInline";
    case SplitViewDisplayMode::Overlay:
    default: return "Overlay";
    }
}

LUA_PROPERTY_GET(SplitView, PanePlacement) {
    auto value = UIGetControl<SplitView>(L, 1, TSplitView, [](auto control) {
        return control.PanePlacement();
    });
    lua_pushstring(L, PanePlacementToLua(value));
    return 1;
}

LUA_PROPERTY_SET(SplitView, PanePlacement) {
    auto value = PanePlacementFromLua(L, 2);
    UISetControl<SplitView>(L, 1, TSplitView, [value](auto control) {
        control.PanePlacement(value);
    });
    return 0;
}

LUA_PROPERTY_GET(SplitView, DisplayMode) {
    auto value = UIGetControl<SplitView>(L, 1, TSplitView, [](auto control) {
        return control.DisplayMode();
    });
    lua_pushstring(L, DisplayModeToLua(value));
    return 1;
}

LUA_PROPERTY_SET(SplitView, DisplayMode) {
    auto value = DisplayModeFromLua(L, 2);
    UISetControl<SplitView>(L, 1, TSplitView, [value](auto control) {
        control.DisplayMode(value);
    });
    return 0;
}

LUAWINRT_DOUBLE_GET(SplitView, OpenPaneLength, SplitView, OpenPaneLength)
LUAWINRT_DOUBLE_SET(SplitView, OpenPaneLength, SplitView, OpenPaneLength)

LUA_CONSTRUCTOR(SplitView) {
    auto value = CreateWidgetControl<SplitView>(L);
    auto* ctrl = InitializeWidget(L, value, TSplitView);
    REGISTER_EVENT(PaneOpened);
    REGISTER_EVENT(PaneClosed);
    return 1;
}

OBJECT_MEMBERS(SplitView)
    READWRITE_PROPERTY(SplitView, IsPaneOpen)
    READWRITE_PROPERTY(SplitView, PanePlacement)
    READWRITE_PROPERTY(SplitView, DisplayMode)
    READWRITE_PROPERTY(SplitView, OpenPaneLength)
END

OBJECT_METAFIELDS(SplitView)
    {"__metaindex", Widget___metaindex},
    {"__metanewindex", Widget___metanewindex},
    {"__gc", Widget___gc},
END
