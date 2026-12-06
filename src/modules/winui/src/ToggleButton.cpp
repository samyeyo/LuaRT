#include "pch.h"
#include "ToggleButton.hpp"

using namespace winrt;
using namespace Microsoft::UI::Xaml::Controls::Primitives;
using namespace Windows::Foundation;

luart_type TToggleButton;

LUA_CONSTRUCTOR(ToggleButton) {
    auto value = CreateWidgetControl<ToggleButton>(L);
    auto* ctrl = InitializeWidget(L, value, TToggleButton);
    REGISTER_THREESTATE_EVENTS_AS(ToggleButton);
    return 1;
}

OBJECT_MEMBERS(ToggleButton)
    {"get_IsChecked", Widget_getIsChecked},
    {"set_IsChecked", Widget_setIsChecked},
    {"get_Content", Widget_getContent},
    {"set_Content", Widget_setContent},
END

OBJECT_METAFIELDS(ToggleButton)
    {"__metaindex", Widget___metaindex},
    {"__metanewindex", Widget___metanewindex},
    {"__gc", Widget___gc},
END
