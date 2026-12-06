#include "pch.h"
#include "RadioButton.hpp"

using namespace winrt;
using namespace Microsoft::UI::Xaml::Controls;
using namespace Windows::Foundation;

luart_type TRadioButton;

LUA_CONSTRUCTOR(RadioButton) {
    auto value = CreateWidgetControl<RadioButton>(L);
    auto* ctrl = InitializeWidget(L, value, TRadioButton);
    REGISTER_CHECKED_EVENTS_AS(RadioButton);
    REGISTER_EVENT_AS(Click, RadioButton);
    return 1;
}

OBJECT_MEMBERS(RadioButton)
    {"get_IsChecked", Widget_getIsChecked},
    {"set_IsChecked", Widget_setIsChecked},
    {"get_Content", Widget_getContent},
    {"set_Content", Widget_setContent},
END

OBJECT_METAFIELDS(RadioButton)
    {"__metaindex", Widget___metaindex},
    {"__metanewindex", Widget___metanewindex},
    {"__gc", Widget___gc},
END
