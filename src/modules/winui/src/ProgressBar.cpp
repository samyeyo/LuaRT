#include "pch.h"
#include "ProgressBar.hpp"

using namespace winrt;
using namespace Microsoft::UI::Xaml::Controls;

luart_type TProgressBar;

LUA_CONSTRUCTOR(ProgressBar) {
    auto value = CreateWidgetControl<ProgressBar>(L);
    auto* ctrl = InitializeWidget(L, value, TProgressBar);
    REGISTER_EVENT(ValueChanged);
    return 1;
}

OBJECT_MEMBERS(ProgressBar)
END

OBJECT_METAFIELDS(ProgressBar)
    {"__metaindex", Widget___metaindex},
    {"__metanewindex", Widget___metanewindex},
    {"__gc", Widget___gc},
END
