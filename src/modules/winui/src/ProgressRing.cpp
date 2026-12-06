#include "pch.h"
#include "ProgressRing.hpp"

using namespace winrt;
using namespace Microsoft::UI::Xaml::Controls;

luart_type TProgressRing;

LUA_CONSTRUCTOR(ProgressRing) {
    auto value = CreateWidgetControl<ProgressRing>(L);
    InitializeWidget(L, value, TProgressRing);
    return 1;
}

OBJECT_MEMBERS(ProgressRing)
END

OBJECT_METAFIELDS(ProgressRing)
    {"__metaindex", Widget___metaindex},
    {"__metanewindex", Widget___metanewindex},
    {"__gc", Widget___gc},
END
