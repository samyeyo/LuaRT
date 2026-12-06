#include "pch.h"
#include "TextBox.hpp"

using namespace winrt;
using namespace Microsoft::UI::Xaml::Controls;

luart_type TTextBox;

LUA_CONSTRUCTOR(TextBox) {
    auto value = CreateWidgetControl<TextBox>(L);
    auto* ctrl = InitializeWidget(L, value, TTextBox);
    REGISTER_EVENT(TextChanged);
    REGISTER_KEY_DOWN_EVENT();
    return 1;
}

OBJECT_MEMBERS(TextBox)
END

OBJECT_METAFIELDS(TextBox)
    {"__metaindex", Widget___metaindex},
    {"__metanewindex", Widget___metanewindex},
    {"__gc", Widget___gc},
END
