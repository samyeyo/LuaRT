#include "pch.h"
#include "StackPanel.hpp"

using namespace winrt;
using namespace Microsoft::UI::Xaml;
using namespace Microsoft::UI::Xaml::Controls;

luart_type TStackPanel;

LUA_METHOD(StackPanel, Add) {
    auto child = GetInspectableControl(L, 2);
    UISetControl<StackPanel>(L, 1, TStackPanel, [child](auto control) {
        auto element = child.try_as<UIElement>();
        if (!element)
            throw std::runtime_error("StackPanel.Add requires a UIElement");
        control.Children().Append(element);
    });
    return 0;
}

LUA_PROPERTY_GET(StackPanel, Spacing) {
    auto value = UIGetControl<StackPanel>(L, 1, TStackPanel, [](auto control) {
        return control.Spacing();
    });
    lua_pushnumber(L, value);
    return 1;
}

LUA_PROPERTY_SET(StackPanel, Spacing) {
    auto value = luaL_checknumber(L, 2);
    UISetControl<StackPanel>(L, 1, TStackPanel, [value](auto control) {
        control.Spacing(value);
    });
    return 0;
}

static Orientation OrientationFromLua(lua_State* L, int index) {
    const char* value = luaL_checkstring(L, index);
    if (strcmp(value, "Horizontal") == 0)
        return Orientation::Horizontal;
    if (strcmp(value, "Vertical") == 0)
        return Orientation::Vertical;
    luaL_error(L, "Invalid StackPanel.Orientation '%s'", value);
    return Orientation::Vertical;
}

static const char* OrientationToLua(Orientation value) {
    return value == Orientation::Horizontal ? "Horizontal" : "Vertical";
}

LUA_PROPERTY_GET(StackPanel, Orientation) {
    auto value = UIGetControl<StackPanel>(L, 1, TStackPanel, [](auto control) {
        return control.Orientation();
    });
    lua_pushstring(L, OrientationToLua(value));
    return 1;
}

LUA_PROPERTY_SET(StackPanel, Orientation) {
    auto value = OrientationFromLua(L, 2);
    UISetControl<StackPanel>(L, 1, TStackPanel, [value](auto control) {
        control.Orientation(value);
    });
    return 0;
}

LUA_CONSTRUCTOR(StackPanel) {
    auto value = CreateWidgetControl<StackPanel>(L);
    InitializeWidget(L, value, TStackPanel);
    return 1;
}

OBJECT_MEMBERS(StackPanel)
    READWRITE_PROPERTY(StackPanel, Spacing)
    READWRITE_PROPERTY(StackPanel, Orientation)
    METHOD(StackPanel, Add)
END

OBJECT_METAFIELDS(StackPanel)
    {"__metaindex", Widget___metaindex},
    {"__metanewindex", Widget___metanewindex},
    {"__gc", Widget___gc},
END
