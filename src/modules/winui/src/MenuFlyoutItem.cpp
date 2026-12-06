#include "pch.h"
#include "MenuFlyoutItem.hpp"

using namespace winrt;
using namespace Microsoft::UI::Xaml::Controls;

luart_type TMenuFlyoutItem;

LUA_CONSTRUCTOR(MenuFlyoutItem) {
    auto value = CreateWidgetControl<MenuFlyoutItem>(L);
    auto* ctrl = InitializeWidget(L, value, TMenuFlyoutItem);
    REGISTER_EVENT(Click);
    return 1;
}

OBJECT_MEMBERS(MenuFlyoutItem)
END

OBJECT_METAFIELDS(MenuFlyoutItem)
    {"__metaindex", Widget___metaindex},
    {"__metanewindex", Widget___metanewindex},
    {"__gc", Widget___gc},
END
