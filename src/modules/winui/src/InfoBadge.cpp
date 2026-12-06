#include "pch.h"
#include "InfoBadge.hpp"

using namespace winrt;
using namespace Microsoft::UI::Xaml::Controls;

luart_type TInfoBadge;

LUA_CONSTRUCTOR(InfoBadge) {
    auto value = CreateWidgetControl<InfoBadge>(L);
    InitializeWidget(L, value, TInfoBadge);
    return 1;
}

OBJECT_MEMBERS(InfoBadge)
END

OBJECT_METAFIELDS(InfoBadge)
    {"__metaindex", Widget___metaindex},
    {"__metanewindex", Widget___metanewindex},
    {"__gc", Widget___gc},
END
