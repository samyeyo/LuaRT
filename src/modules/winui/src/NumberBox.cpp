#include "pch.h"
#include "NumberBox.hpp"

using namespace winrt;
using namespace Microsoft::UI::Xaml::Controls;

luart_type TNumberBox;

LUA_CONSTRUCTOR(NumberBox) {
    auto value = CreateWidgetControl<NumberBox>(L);
    auto* ctrl = InitializeWidget(L, value, TNumberBox);
    REGISTER_EVENT(ValueChanged);
    return 1;
}

OBJECT_MEMBERS(NumberBox)
END

OBJECT_METAFIELDS(NumberBox)
    {"__metaindex", Widget___metaindex},
    {"__metanewindex", Widget___metanewindex},
    {"__gc", Widget___gc},
END
