#include "pch.h"
#include "PasswordBox.hpp"

using namespace winrt;
using namespace Microsoft::UI::Xaml::Controls;

luart_type TPasswordBox;

LUA_CONSTRUCTOR(PasswordBox) {
    auto value = CreateWidgetControl<PasswordBox>(L);
    auto* ctrl = InitializeWidget(L, value, TPasswordBox);
    REGISTER_EVENT(PasswordChanged);
    return 1;
}

OBJECT_MEMBERS(PasswordBox)
END

OBJECT_METAFIELDS(PasswordBox)
    {"__metaindex", Widget___metaindex},
    {"__metanewindex", Widget___metanewindex},
    {"__gc", Widget___gc},
END
