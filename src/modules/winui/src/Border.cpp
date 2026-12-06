#include "pch.h"
#include "Border.hpp"
#include <winrt/Microsoft.UI.Xaml.Media.h>
#include <cctype>

using namespace winrt;
using namespace Microsoft::UI::Xaml;
using namespace Microsoft::UI::Xaml::Controls;
using namespace Microsoft::UI::Xaml::Media;
using namespace Windows::UI;

luart_type TBorder;

static uint32_t ArgbFromLua(lua_State* L, int index) {
    if (lua_type(L, index) == LUA_TNUMBER) {
        auto value = static_cast<uint32_t>(luaL_checkinteger(L, index));
        return 0xFF000000u | (value & 0x00FFFFFFu);
    }

    const char* text = luaL_checkstring(L, index);
    if (*text == '#')
        ++text;
    auto length = strlen(text);
    for (size_t i = 0; i < length; ++i) {
        if (!isxdigit(static_cast<unsigned char>(text[i])))
            luaL_error(L, "Invalid color '%s' (use \"#RRGGBB\" or \"#AARRGGBB\")", text);
    }
    if (length == 6)
        return 0xFF000000u | static_cast<uint32_t>(strtoul(text, nullptr, 16));
    if (length == 8)
        return static_cast<uint32_t>(strtoul(text, nullptr, 16));
    luaL_error(L, "Invalid color '%s' (use \"#RRGGBB\" or \"#AARRGGBB\")", text);
    return 0xFF000000u;
}

static SolidColorBrush BrushFromArgb(uint32_t argb) {
    if (argb == 0)
        return nullptr;
    Color color{};
    color.A = static_cast<uint8_t>(argb >> 24);
    color.R = static_cast<uint8_t>(argb >> 16);
    color.G = static_cast<uint8_t>(argb >> 8);
    color.B = static_cast<uint8_t>(argb);
    SolidColorBrush brush;
    brush.Color(color);
    return brush;
}

static hstring BrushToHex(Brush const& brush) {
    auto solid = brush.try_as<SolidColorBrush>();
    if (!solid)
        return hstring();

    auto color = solid.Color();
    static const wchar_t digits[] = L"0123456789ABCDEF";
    uint32_t argb = (static_cast<uint32_t>(color.A) << 24)
        | (static_cast<uint32_t>(color.R) << 16)
        | (static_cast<uint32_t>(color.G) << 8)
        | static_cast<uint32_t>(color.B);
    wchar_t buffer[10] = L"#00000000";
    for (int i = 0; i < 8; ++i)
        buffer[1 + i] = digits[(argb >> ((7 - i) * 4)) & 0xF];
    return hstring(buffer);
}

static int PushBrush(lua_State* L, hstring const& value) {
    if (value.empty()) {
        lua_pushnil(L);
        return 1;
    }
    lua_pushwstring(L, value.c_str());
    return 1;
}

static double LuaTableField(lua_State* L, int index, const char* key, double fallback) {
    lua_getfield(L, index, key);
    double result = lua_isnumber(L, -1) ? lua_tonumber(L, -1) : fallback;
    lua_pop(L, 1);
    return result;
}

static Thickness ThicknessFromLua(lua_State* L, int index) {
    if (lua_type(L, index) == LUA_TNUMBER) {
        auto all = static_cast<double>(luaL_checknumber(L, index));
        return Thickness{ all, all, all, all };
    }
    luaL_checktype(L, index, LUA_TTABLE);
    return Thickness{
        LuaTableField(L, index, "left", 0),
        LuaTableField(L, index, "top", 0),
        LuaTableField(L, index, "right", 0),
        LuaTableField(L, index, "bottom", 0)
    };
}

static void PushThickness(lua_State* L, Thickness const& value) {
    lua_newtable(L);
    lua_pushnumber(L, value.Left);   lua_setfield(L, -2, "left");
    lua_pushnumber(L, value.Top);    lua_setfield(L, -2, "top");
    lua_pushnumber(L, value.Right);  lua_setfield(L, -2, "right");
    lua_pushnumber(L, value.Bottom); lua_setfield(L, -2, "bottom");
}

static CornerRadius CornerRadiusFromLua(lua_State* L, int index) {
    if (lua_type(L, index) == LUA_TNUMBER) {
        auto all = static_cast<double>(luaL_checknumber(L, index));
        return CornerRadius{ all, all, all, all };
    }
    luaL_checktype(L, index, LUA_TTABLE);
    return CornerRadius{
        LuaTableField(L, index, "topLeft", 0),
        LuaTableField(L, index, "topRight", 0),
        LuaTableField(L, index, "bottomRight", 0),
        LuaTableField(L, index, "bottomLeft", 0)
    };
}

static void PushCornerRadius(lua_State* L, CornerRadius const& value) {
    lua_newtable(L);
    lua_pushnumber(L, value.TopLeft);     lua_setfield(L, -2, "topLeft");
    lua_pushnumber(L, value.TopRight);    lua_setfield(L, -2, "topRight");
    lua_pushnumber(L, value.BottomRight); lua_setfield(L, -2, "bottomRight");
    lua_pushnumber(L, value.BottomLeft);  lua_setfield(L, -2, "bottomLeft");
}

LUA_PROPERTY_GET(Border, Content) {
    auto value = UIGetControl<Border>(L, 1, TBorder, [](auto control) -> IInspectable {
        return control.Child();
    });
    return InspectableToLua(L, value);
}

LUA_PROPERTY_SET(Border, Content) {
    auto value = LuaToInspectable(L, 2);
    UISetControl<Border>(L, 1, TBorder, [value](auto control) {
        if (value && !value.try_as<UIElement>())
            throw std::runtime_error("Border.Content requires a widget");
        control.Child(value.try_as<UIElement>());
    });
    return 0;
}

LUA_PROPERTY_GET(Border, Padding) {
    auto value = UIGetControl<Border>(L, 1, TBorder, [](auto control) {
        return control.Padding();
    });
    PushThickness(L, value);
    return 1;
}

LUA_PROPERTY_SET(Border, Padding) {
    auto value = ThicknessFromLua(L, 2);
    UISetControl<Border>(L, 1, TBorder, [value](auto control) {
        control.Padding(value);
    });
    return 0;
}

LUA_PROPERTY_GET(Border, BorderThickness) {
    auto value = UIGetControl<Border>(L, 1, TBorder, [](auto control) {
        return control.BorderThickness();
    });
    PushThickness(L, value);
    return 1;
}

LUA_PROPERTY_SET(Border, BorderThickness) {
    auto value = ThicknessFromLua(L, 2);
    UISetControl<Border>(L, 1, TBorder, [value](auto control) {
        control.BorderThickness(value);
    });
    return 0;
}

LUA_PROPERTY_GET(Border, CornerRadius) {
    auto value = UIGetControl<Border>(L, 1, TBorder, [](auto control) {
        return control.CornerRadius();
    });
    PushCornerRadius(L, value);
    return 1;
}

LUA_PROPERTY_SET(Border, CornerRadius) {
    auto value = CornerRadiusFromLua(L, 2);
    UISetControl<Border>(L, 1, TBorder, [value](auto control) {
        control.CornerRadius(value);
    });
    return 0;
}

LUA_PROPERTY_GET(Border, Background) {
    auto value = UIGetControl<Border>(L, 1, TBorder, [](auto control) {
        return BrushToHex(control.Background());
    });
    return PushBrush(L, value);
}

LUA_PROPERTY_SET(Border, Background) {
    auto argb = lua_isnil(L, 2) ? 0u : ArgbFromLua(L, 2);
    UISetControl<Border>(L, 1, TBorder, [argb](auto control) {
        control.Background(BrushFromArgb(argb));
    });
    return 0;
}

LUA_PROPERTY_GET(Border, BorderBrush) {
    auto value = UIGetControl<Border>(L, 1, TBorder, [](auto control) {
        return BrushToHex(control.BorderBrush());
    });
    return PushBrush(L, value);
}

LUA_PROPERTY_SET(Border, BorderBrush) {
    auto argb = lua_isnil(L, 2) ? 0u : ArgbFromLua(L, 2);
    UISetControl<Border>(L, 1, TBorder, [argb](auto control) {
        control.BorderBrush(BrushFromArgb(argb));
    });
    return 0;
}

LUA_CONSTRUCTOR(Border) {
    auto value = CreateWidgetControl<Border>(L);
    InitializeWidget(L, value, TBorder);
    return 1;
}

OBJECT_MEMBERS(Border)
    READWRITE_PROPERTY(Border, Content)
    READWRITE_PROPERTY(Border, Padding)
    READWRITE_PROPERTY(Border, BorderThickness)
    READWRITE_PROPERTY(Border, CornerRadius)
    READWRITE_PROPERTY(Border, Background)
    READWRITE_PROPERTY(Border, BorderBrush)
END

OBJECT_METAFIELDS(Border)
    {"__metaindex", Widget___metaindex},
    {"__metanewindex", Widget___metanewindex},
    {"__gc", Widget___gc},
END
