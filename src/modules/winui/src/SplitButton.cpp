#include "pch.h"
#include "SplitButton.hpp"

using namespace winrt;
using namespace Microsoft::UI::Xaml::Controls;

luart_type TSplitButton;

LUA_CONSTRUCTOR(SplitButton) {
    auto value = CreateWidgetControl<SplitButton>(L);
    auto* ctrl = InitializeWidget(L, value, TSplitButton);
    REGISTER_EVENT(Click);
    return 1;
}

OBJECT_MEMBERS(SplitButton)
    {"get_Content", Widget_getContent},
    {"set_Content", Widget_setContent},
END

OBJECT_METAFIELDS(SplitButton)
    {"__metaindex", Widget___metaindex},
    {"__metanewindex", Widget___metanewindex},
    {"__gc", Widget___gc},
END
