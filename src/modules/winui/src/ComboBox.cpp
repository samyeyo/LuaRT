#include "pch.h"
#include "ComboBox.hpp"

using namespace winrt;
using namespace Microsoft::UI::Xaml::Controls;
using namespace Windows::Foundation;

luart_type TComboBox;

LUAWINRT_INTEGER_GET(ComboBox, SelectedIndex, ComboBox, SelectedIndex)
LUAWINRT_INTEGER_SET(ComboBox, SelectedIndex, ComboBox, SelectedIndex)

LUA_PROPERTY_GET(ComboBox, SelectedItem) {
    auto value = UIGetControl<ComboBox>(L, 1, TComboBox, [](auto control) {
        return control.SelectedItem();
    });
    return InspectableToLua(L, value);
}

LUA_PROPERTY_SET(ComboBox, SelectedItem) {
    auto value = LuaToInspectable(L, 2);
    UISetControl<ComboBox>(L, 1, TComboBox, [value](auto control) {
        control.SelectedItem(value);
    });
    return 0;
}

LUAWINRT_STRING_GET(ComboBox, PlaceholderText, ComboBox, PlaceholderText)
LUAWINRT_STRING_SET(ComboBox, PlaceholderText, ComboBox, PlaceholderText)

LUA_CONSTRUCTOR(ComboBox) {
    auto value = CreateWidgetControl<ComboBox>(L);
    auto* ctrl = InitializeWidget(L, value, TComboBox);
    REGISTER_EVENT(SelectionChanged);
    return 1;
}

OBJECT_MEMBERS(ComboBox)
    READWRITE_PROPERTY(ComboBox, SelectedIndex)
    READWRITE_PROPERTY(ComboBox, SelectedItem)
    READWRITE_PROPERTY(ComboBox, PlaceholderText)
END

OBJECT_METAFIELDS(ComboBox)
    {"__metaindex", Widget___metaindex},
    {"__metanewindex", Widget___metanewindex},
    {"__gc", Widget___gc},
END
