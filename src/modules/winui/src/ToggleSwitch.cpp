#include "pch.h"
#include "ToggleSwitch.hpp"

using namespace winrt;
using namespace Microsoft::UI::Xaml::Controls;

luart_type TToggleSwitch;

LUA_PROPERTY_GET(ToggleSwitch, Header) {
    auto value = UIGetControl<ToggleSwitch>(L, 1, TToggleSwitch, [](auto control) {
        return control.Header();
    });
    return InspectableToLua(L, value);
}

LUA_PROPERTY_SET(ToggleSwitch, Header) {
    auto value = LuaToInspectable(L, 2);
    UISetControl<ToggleSwitch>(L, 1, TToggleSwitch, [value](auto control) {
        control.Header(value);
    });
    return 0;
}

LUA_CONSTRUCTOR(ToggleSwitch) {
    auto value = CreateWidgetControl<ToggleSwitch>(L);
    auto* ctrl = InitializeWidget(L, value, TToggleSwitch);
    REGISTER_EVENT(Toggled);
    return 1;
}

OBJECT_MEMBERS(ToggleSwitch)
    READWRITE_PROPERTY(ToggleSwitch, Header)
END

OBJECT_METAFIELDS(ToggleSwitch)
    {"__metaindex", Widget___metaindex},
    {"__metanewindex", Widget___metanewindex},
    {"__gc", Widget___gc},
END
