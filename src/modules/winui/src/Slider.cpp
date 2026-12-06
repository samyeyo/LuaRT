#include "pch.h"
#include "Slider.hpp"

using namespace winrt;
using namespace Microsoft::UI::Xaml::Controls;

luart_type TSlider;

LUA_PROPERTY_GET(Slider, Value) {
    auto value = UIGetControl<Slider>(L, 1, TSlider, [](auto control) {
        return control.Value();
    });
    lua_pushnumber(L, value);
    return 1;
}

LUA_PROPERTY_SET(Slider, Value) {
    auto value = luaL_checknumber(L, 2);
    UISetControl<Slider>(L, 1, TSlider, [value](auto control) {
        control.Value(value);
    });
    return 0;
}

LUA_PROPERTY_GET(Slider, Minimum) {
    auto value = UIGetControl<Slider>(L, 1, TSlider, [](auto control) {
        return control.Minimum();
    });
    lua_pushnumber(L, value);
    return 1;
}

LUA_PROPERTY_SET(Slider, Minimum) {
    auto value = luaL_checknumber(L, 2);
    UISetControl<Slider>(L, 1, TSlider, [value](auto control) {
        control.Minimum(value);
    });
    return 0;
}

LUA_PROPERTY_GET(Slider, Maximum) {
    auto value = UIGetControl<Slider>(L, 1, TSlider, [](auto control) {
        return control.Maximum();
    });
    lua_pushnumber(L, value);
    return 1;
}

LUA_PROPERTY_SET(Slider, Maximum) {
    auto value = luaL_checknumber(L, 2);
    UISetControl<Slider>(L, 1, TSlider, [value](auto control) {
        control.Maximum(value);
    });
    return 0;
}

LUA_PROPERTY_GET(Slider, StepFrequency) {
    auto value = UIGetControl<Slider>(L, 1, TSlider, [](auto control) {
        return control.StepFrequency();
    });
    lua_pushnumber(L, value);
    return 1;
}

LUA_PROPERTY_SET(Slider, StepFrequency) {
    auto value = luaL_checknumber(L, 2);
    UISetControl<Slider>(L, 1, TSlider, [value](auto control) {
        control.StepFrequency(value);
    });
    return 0;
}

LUA_PROPERTY_GET(Slider, TickFrequency) {
    auto value = UIGetControl<Slider>(L, 1, TSlider, [](auto control) {
        return control.TickFrequency();
    });
    lua_pushnumber(L, value);
    return 1;
}

LUA_PROPERTY_SET(Slider, TickFrequency) {
    auto value = luaL_checknumber(L, 2);
    UISetControl<Slider>(L, 1, TSlider, [value](auto control) {
        control.TickFrequency(value);
    });
    return 0;
}

static Orientation OrientationFromLua(lua_State* L, int index) {
    const char* value = luaL_checkstring(L, index);
    if (strcmp(value, "Horizontal") == 0)
        return Orientation::Horizontal;
    if (strcmp(value, "Vertical") == 0)
        return Orientation::Vertical;
    luaL_error(L, "Invalid Slider.Orientation '%s'", value);
    return Orientation::Horizontal;
}

static const char* OrientationToLua(Orientation value) {
    return value == Orientation::Vertical ? "Vertical" : "Horizontal";
}

LUA_PROPERTY_GET(Slider, Orientation) {
    auto value = UIGetControl<Slider>(L, 1, TSlider, [](auto control) {
        return control.Orientation();
    });
    lua_pushstring(L, OrientationToLua(value));
    return 1;
}

LUA_PROPERTY_SET(Slider, Orientation) {
    auto value = OrientationFromLua(L, 2);
    UISetControl<Slider>(L, 1, TSlider, [value](auto control) {
        control.Orientation(value);
    });
    return 0;
}

LUA_CONSTRUCTOR(Slider) {
    auto value = CreateWidgetControl<Slider>(L);
    auto* ctrl = InitializeWidget(L, value, TSlider);
    REGISTER_EVENT(ValueChanged);
    return 1;
}

OBJECT_MEMBERS(Slider)
    READWRITE_PROPERTY(Slider, Value)
    READWRITE_PROPERTY(Slider, Minimum)
    READWRITE_PROPERTY(Slider, Maximum)
    READWRITE_PROPERTY(Slider, StepFrequency)
    READWRITE_PROPERTY(Slider, TickFrequency)
    READWRITE_PROPERTY(Slider, Orientation)
END

OBJECT_METAFIELDS(Slider)
    {"__metaindex", Widget___metaindex},
    {"__metanewindex", Widget___metanewindex},
    {"__gc", Widget___gc},
END
