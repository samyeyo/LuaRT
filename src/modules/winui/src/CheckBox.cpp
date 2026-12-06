#include "pch.h"
#include "CheckBox.hpp"

using namespace winrt;
using namespace Microsoft::UI::Xaml::Controls;
using namespace Windows::Foundation;

luart_type TCheckBox;

LUA_CONSTRUCTOR(CheckBox) {
    auto value = CreateWidgetControl<CheckBox>(L);
    auto* ctrl = InitializeWidget(L, value, TCheckBox);
    REGISTER_THREESTATE_EVENTS_AS(CheckBox);
    return 1;
}

OBJECT_MEMBERS(CheckBox)
    {"get_IsChecked", Widget_getIsChecked},
    {"set_IsChecked", Widget_setIsChecked},
    {"get_Content", Widget_getContent},
    {"set_Content", Widget_setContent},
END

OBJECT_METAFIELDS(CheckBox)
    {"__metaindex", Widget___metaindex},
    {"__metanewindex", Widget___metanewindex},
    {"__gc", Widget___gc},
END
