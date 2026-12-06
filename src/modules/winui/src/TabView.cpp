#include "pch.h"
#include "TabView.hpp"
#include "ObjectFactory.hpp"

using namespace winrt;
using namespace Microsoft::UI::Xaml::Controls;

luart_type TTabView;

LUA_METHOD(TabView, AddTab) {
    luaL_checktype(L, 2, LUA_TSTRING);
    auto text = lua_towstring(L, 2);
    auto title = hstring(text);
    free(text);
    auto content = lua_isnoneornil(L, 3) ? IInspectable{ nullptr } : LuaToInspectable(L, 3);

    auto item = UIGetInspectable(L, 1, [title, content](auto object) -> IInspectable {
        auto control = object.try_as<TabView>();
        if (!control)
            throw std::runtime_error("Control has been destroyed");

        TabViewItem tab;
        tab.Header(box_value(title));
        if (content)
            tab.Content(content);
        control.TabItems().Append(tab);
        return tab;
    });
    PushUIObject(L, item);
    return 1;
}

LUA_METHOD(TabView, RemoveTab) {
    auto index = static_cast<int32_t>(luaL_checkinteger(L, 2)) - 1;
    if (index < 0)
        luaL_error(L, "TabView.RemoveTab index is 1-based");
    UISetControl<TabView>(L, 1, TTabView, [index](auto control) {
        auto items = control.TabItems();
        if (index >= static_cast<int32_t>(items.Size()))
            throw std::runtime_error("TabView.RemoveTab index is out of range");
        items.RemoveAt(index);
    });
    return 0;
}

LUA_METHOD(TabView, Clear) {
    UISetControl<TabView>(L, 1, TTabView, [](auto control) {
        control.TabItems().Clear();
    });
    return 0;
}

LUA_PROPERTY_GET(TabView, SelectedIndex) {
    auto value = UIGetControl<TabView>(L, 1, TTabView, [](auto control) {
        return control.SelectedIndex();
    });
    lua_pushinteger(L, value);
    return 1;
}

LUA_PROPERTY_SET(TabView, SelectedIndex) {
    auto value = static_cast<int32_t>(luaL_checkinteger(L, 2));
    UISetControl<TabView>(L, 1, TTabView, [value](auto control) {
        control.SelectedIndex(value);
    });
    return 0;
}

LUA_PROPERTY_GET(TabView, TabCount) {
    auto value = UIGetControl<TabView>(L, 1, TTabView, [](auto control) {
        return static_cast<int32_t>(control.TabItems().Size());
    });
    lua_pushinteger(L, value);
    return 1;
}

LUA_CONSTRUCTOR(TabView) {
    auto value = CreateWidgetControl<TabView>(L);
    auto* ctrl = InitializeWidget(L, value, TTabView);
    REGISTER_EVENT(SelectionChanged);
    REGISTER_EVENT(TabCloseRequested);
    REGISTER_EVENT(AddTabButtonClick);
    return 1;
}

OBJECT_MEMBERS(TabView)
    READWRITE_PROPERTY(TabView, SelectedIndex)
    READONLY_PROPERTY(TabView, TabCount)
    METHOD(TabView, AddTab)
    METHOD(TabView, RemoveTab)
    METHOD(TabView, Clear)
END

OBJECT_METAFIELDS(TabView)
    {"__metaindex", Widget___metaindex},
    {"__metanewindex", Widget___metanewindex},
    {"__gc", Widget___gc},
END
