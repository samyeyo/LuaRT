#include "pch.h"
#include "Expander.hpp"

using namespace winrt;
using namespace Microsoft::UI::Xaml::Controls;

luart_type TExpander;

LUA_PROPERTY_GET(Expander, Header) {
    auto value = UIGetControl<Expander>(L, 1, TExpander, [](auto control) -> IInspectable {
        return control.Header();
    });
    return InspectableToLua(L, value);
}

LUA_PROPERTY_SET(Expander, Header) {
    auto value = LuaToInspectable(L, 2);
    UISetControl<Expander>(L, 1, TExpander, [value](auto control) {
        control.Header(value);
    });
    return 0;
}

LUAWINRT_BOOL_GET(Expander, IsExpanded, Expander, IsExpanded)
LUAWINRT_BOOL_SET(Expander, IsExpanded, Expander, IsExpanded)

static ExpandDirection ExpandDirectionFromLua(lua_State* L, int index) {
    const char* value = luaL_checkstring(L, index);
    if (strcmp(value, "Down") == 0) return ExpandDirection::Down;
    if (strcmp(value, "Up") == 0) return ExpandDirection::Up;
    luaL_error(L, "Invalid Expander.ExpandDirection '%s'", value);
    return ExpandDirection::Down;
}

static const char* ExpandDirectionToLua(ExpandDirection value) {
    switch (value) {
    case ExpandDirection::Up: return "Up";
    case ExpandDirection::Down:
    default: return "Down";
    }
}

LUA_PROPERTY_GET(Expander, ExpandDirection) {
    auto value = UIGetControl<Expander>(L, 1, TExpander, [](auto control) {
        return control.ExpandDirection();
    });
    lua_pushstring(L, ExpandDirectionToLua(value));
    return 1;
}

LUA_PROPERTY_SET(Expander, ExpandDirection) {
    auto value = ExpandDirectionFromLua(L, 2);
    UISetControl<Expander>(L, 1, TExpander, [value](auto control) {
        control.ExpandDirection(value);
    });
    return 0;
}

LUA_CONSTRUCTOR(Expander) {
    auto value = CreateWidgetControl<Expander>(L);
    auto* ctrl = InitializeWidget(L, value, TExpander);
    REGISTER_EVENT(Expanding);
    REGISTER_EVENT(Collapsed);
    return 1;
}

OBJECT_MEMBERS(Expander)
    READWRITE_PROPERTY(Expander, Header)
    READWRITE_PROPERTY(Expander, IsExpanded)
    READWRITE_PROPERTY(Expander, ExpandDirection)
    {"get_Content", Widget_getContent},
    {"set_Content", Widget_setContent},
END

OBJECT_METAFIELDS(Expander)
    {"__metaindex", Widget___metaindex},
    {"__metanewindex", Widget___metanewindex},
    {"__gc", Widget___gc},
END
