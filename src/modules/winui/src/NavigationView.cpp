#include "pch.h"
#include "NavigationView.hpp"

using namespace winrt;
using namespace Microsoft::UI::Xaml::Controls;

luart_type TNavigationView;

LUA_PROPERTY_GET(NavigationView, SelectedItem) {
    auto value = UIGetControl<NavigationView>(L, 1, TNavigationView, [](auto control) {
        return control.SelectedItem();
    });
    return InspectableToLua(L, value);
}

LUA_PROPERTY_SET(NavigationView, SelectedItem) {
    auto value = LuaToInspectable(L, 2);
    UISetControl<NavigationView>(L, 1, TNavigationView, [value](auto control) {
        control.SelectedItem(value);
    });
    return 0;
}

LUA_PROPERTY_GET(NavigationView, IsPaneOpen) {
    auto value = UIGetControl<NavigationView>(L, 1, TNavigationView, [](auto control) {
        return control.IsPaneOpen();
    });
    lua_pushboolean(L, value);
    return 1;
}

LUA_PROPERTY_SET(NavigationView, IsPaneOpen) {
    auto value = lua_toboolean(L, 2) != 0;
    UISetControl<NavigationView>(L, 1, TNavigationView, [value](auto control) {
        control.IsPaneOpen(value);
    });
    return 0;
}

LUA_PROPERTY_GET(NavigationView, IsSettingsVisible) {
    auto value = UIGetControl<NavigationView>(L, 1, TNavigationView, [](auto control) {
        return control.IsSettingsVisible();
    });
    lua_pushboolean(L, value);
    return 1;
}

LUA_PROPERTY_SET(NavigationView, IsSettingsVisible) {
    auto value = lua_toboolean(L, 2) != 0;
    UISetControl<NavigationView>(L, 1, TNavigationView, [value](auto control) {
        control.IsSettingsVisible(value);
    });
    return 0;
}

static NavigationViewBackButtonVisible BackButtonVisibleFromLua(lua_State* L, int index) {
    const char* value = luaL_checkstring(L, index);
    if (strcmp(value, "Auto") == 0)
        return NavigationViewBackButtonVisible::Auto;
    if (strcmp(value, "Visible") == 0)
        return NavigationViewBackButtonVisible::Visible;
    if (strcmp(value, "Collapsed") == 0)
        return NavigationViewBackButtonVisible::Collapsed;
    luaL_error(L, "Invalid NavigationView.IsBackButtonVisible '%s'", value);
    return NavigationViewBackButtonVisible::Auto;
}

static const char* BackButtonVisibleToLua(NavigationViewBackButtonVisible value) {
    switch (value) {
    case NavigationViewBackButtonVisible::Visible:
        return "Visible";
    case NavigationViewBackButtonVisible::Collapsed:
        return "Collapsed";
    case NavigationViewBackButtonVisible::Auto:
    default:
        return "Auto";
    }
}

LUA_PROPERTY_GET(NavigationView, IsBackButtonVisible) {
    auto value = UIGetControl<NavigationView>(L, 1, TNavigationView, [](auto control) {
        return control.IsBackButtonVisible();
    });
    lua_pushstring(L, BackButtonVisibleToLua(value));
    return 1;
}

LUA_PROPERTY_SET(NavigationView, IsBackButtonVisible) {
    auto value = BackButtonVisibleFromLua(L, 2);
    UISetControl<NavigationView>(L, 1, TNavigationView, [value](auto control) {
        control.IsBackButtonVisible(value);
    });
    return 0;
}

static NavigationViewPaneDisplayMode PaneDisplayModeFromLua(lua_State* L, int index) {
    const char* value = luaL_checkstring(L, index);
    if (strcmp(value, "Auto") == 0)
        return NavigationViewPaneDisplayMode::Auto;
    if (strcmp(value, "Left") == 0)
        return NavigationViewPaneDisplayMode::Left;
    if (strcmp(value, "Top") == 0)
        return NavigationViewPaneDisplayMode::Top;
    if (strcmp(value, "LeftMinimal") == 0)
        return NavigationViewPaneDisplayMode::LeftMinimal;
    if (strcmp(value, "LeftCompact") == 0)
        return NavigationViewPaneDisplayMode::LeftCompact;
    luaL_error(L, "Invalid NavigationView.PaneDisplayMode '%s'", value);
    return NavigationViewPaneDisplayMode::Auto;
}

static const char* PaneDisplayModeToLua(NavigationViewPaneDisplayMode value) {
    switch (value) {
    case NavigationViewPaneDisplayMode::Left:
        return "Left";
    case NavigationViewPaneDisplayMode::Top:
        return "Top";
    case NavigationViewPaneDisplayMode::LeftMinimal:
        return "LeftMinimal";
    case NavigationViewPaneDisplayMode::LeftCompact:
        return "LeftCompact";
    case NavigationViewPaneDisplayMode::Auto:
    default:
        return "Auto";
    }
}

LUA_PROPERTY_GET(NavigationView, PaneDisplayMode) {
    auto value = UIGetControl<NavigationView>(L, 1, TNavigationView, [](auto control) {
        return control.PaneDisplayMode();
    });
    lua_pushstring(L, PaneDisplayModeToLua(value));
    return 1;
}

LUA_PROPERTY_SET(NavigationView, PaneDisplayMode) {
    auto value = PaneDisplayModeFromLua(L, 2);
    UISetControl<NavigationView>(L, 1, TNavigationView, [value](auto control) {
        control.PaneDisplayMode(value);
    });
    return 0;
}

LUA_CONSTRUCTOR(NavigationView) {
    auto value = CreateWidgetControl<NavigationView>(L);
    auto* ctrl = InitializeWidget(L, value, TNavigationView);
    REGISTER_EVENT(SelectionChanged);
    REGISTER_EVENT(ItemInvoked);
    return 1;
}

OBJECT_MEMBERS(NavigationView)
    READWRITE_PROPERTY(NavigationView, SelectedItem)
    READWRITE_PROPERTY(NavigationView, IsPaneOpen)
    READWRITE_PROPERTY(NavigationView, IsSettingsVisible)
    READWRITE_PROPERTY(NavigationView, IsBackButtonVisible)
    READWRITE_PROPERTY(NavigationView, PaneDisplayMode)
END

OBJECT_METAFIELDS(NavigationView)
    {"__metaindex", Widget___metaindex},
    {"__metanewindex", Widget___metanewindex},
    {"__gc", Widget___gc},
END
