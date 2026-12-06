#include "pch.h"
#include "MenuFlyout.hpp"

using namespace winrt;
using namespace Microsoft::UI::Xaml;
using namespace Microsoft::UI::Xaml::Controls;

luart_type TMenuFlyout;

LUA_METHOD(MenuFlyout, ShowAt) {
    auto target = GetInspectableControl(L, 2);
    UISetControl<MenuFlyout>(L, 1, TMenuFlyout, [target](auto control) {
        auto element = target.try_as<FrameworkElement>();
        if (!element)
            throw std::runtime_error("MenuFlyout.ShowAt requires a FrameworkElement target");
        control.ShowAt(element);
    });
    return 0;
}

LUA_CONSTRUCTOR(MenuFlyout) {
    auto value = CreateWidgetControl<MenuFlyout>(L);
    auto* ctrl = InitializeWidget(L, value, TMenuFlyout);
    REGISTER_EVENT(Opening);
    REGISTER_EVENT(Opened);
    REGISTER_EVENT(Closing);
    REGISTER_EVENT(Closed);
    return 1;
}

OBJECT_MEMBERS(MenuFlyout)
    METHOD(MenuFlyout, ShowAt)
END

OBJECT_METAFIELDS(MenuFlyout)
    {"__metaindex", Widget___metaindex},
    {"__metanewindex", Widget___metanewindex},
    {"__gc", Widget___gc},
END
