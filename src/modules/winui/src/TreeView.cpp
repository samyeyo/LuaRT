#include "pch.h"
#include "TreeView.hpp"

using namespace winrt;
using namespace Microsoft::UI::Xaml::Controls;

luart_type TTreeView;

static TreeViewSelectionMode SelectionModeFromLua(lua_State* L, int index) {
    const char* value = luaL_checkstring(L, index);
    if (strcmp(value, "None") == 0) return TreeViewSelectionMode::None;
    if (strcmp(value, "Single") == 0) return TreeViewSelectionMode::Single;
    if (strcmp(value, "Multiple") == 0) return TreeViewSelectionMode::Multiple;
    luaL_error(L, "Invalid TreeView.SelectionMode '%s'", value);
    return TreeViewSelectionMode::Single;
}

static const char* SelectionModeToLua(TreeViewSelectionMode value) {
    switch (value) {
    case TreeViewSelectionMode::None: return "None";
    case TreeViewSelectionMode::Multiple: return "Multiple";
    case TreeViewSelectionMode::Single:
    default: return "Single";
    }
}

LUA_PROPERTY_GET(TreeView, SelectionMode) {
    auto value = UIGetControl<TreeView>(L, 1, TTreeView, [](auto control) {
        return control.SelectionMode();
    });
    lua_pushstring(L, SelectionModeToLua(value));
    return 1;
}

LUA_PROPERTY_SET(TreeView, SelectionMode) {
    auto value = SelectionModeFromLua(L, 2);
    UISetControl<TreeView>(L, 1, TTreeView, [value](auto control) {
        control.SelectionMode(value);
    });
    return 0;
}

LUA_CONSTRUCTOR(TreeView) {
    auto value = CreateWidgetControl<TreeView>(L);
    auto* ctrl = InitializeWidget(L, value, TTreeView);
    REGISTER_EVENT(SelectionChanged);
    REGISTER_EVENT(ItemInvoked);
    REGISTER_EVENT(Expanding);
    REGISTER_EVENT(Collapsed);
    return 1;
}

OBJECT_MEMBERS(TreeView)
    READWRITE_PROPERTY(TreeView, SelectionMode)
END

OBJECT_METAFIELDS(TreeView)
    {"__metaindex", Widget___metaindex},
    {"__metanewindex", Widget___metanewindex},
    {"__gc", Widget___gc},
END
