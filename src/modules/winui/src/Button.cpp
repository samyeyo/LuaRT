#include "pch.h"
#include "Button.hpp"

using namespace winrt;
using namespace Microsoft::UI::Xaml::Controls;

luart_type TButton;

LUA_CONSTRUCTOR(Button) {
    auto value = CreateWidgetControl<Button>(L);
    auto* ctrl = InitializeWidget(L, value, TButton);
    REGISTER_EVENT(Click);
    return 1;
}

OBJECT_MEMBERS(Button)
    {"get_Content", Widget_getContent},
    {"set_Content", Widget_setContent},
END

OBJECT_METAFIELDS(Button)
    {"__metaindex", Widget___metaindex},
    {"__metanewindex", Widget___metanewindex},
    {"__gc", Widget___gc},
END
