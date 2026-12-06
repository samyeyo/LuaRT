#include "pch.h"
#include "Flyout.hpp"

using namespace winrt;
using namespace Microsoft::UI::Xaml;
using namespace Microsoft::UI::Xaml::Controls;

luart_type TFlyout;

LUA_PROPERTY_GET(Flyout, Content) {
    auto value = UIGetControl<Flyout>(L, 1, TFlyout, [](auto control) -> IInspectable {
        return control.Content().as<IInspectable>();
    });
    return InspectableToLua(L, value);
}

LUA_PROPERTY_SET(Flyout, Content) {
    auto value = LuaToInspectable(L, 2);
    UISetControl<Flyout>(L, 1, TFlyout, [value](auto control) {
        if (auto element = value.try_as<UIElement>())
            control.Content(element);
        else
            throw std::runtime_error("Flyout.Content requires a UIElement");
    });
    return 0;
}

LUA_METHOD(Flyout, ShowAt) {
    auto target = GetInspectableControl(L, 2);
    UISetControl<Flyout>(L, 1, TFlyout, [target](auto control) {
        auto element = target.try_as<FrameworkElement>();
        if (!element)
            throw std::runtime_error("Flyout.ShowAt requires a FrameworkElement target");
        control.ShowAt(element);
    });
    return 0;
}

LUA_CONSTRUCTOR(Flyout) {
    auto value = CreateWidgetControl<Flyout>(L);
    auto* ctrl = InitializeWidget(L, value, TFlyout);
    REGISTER_EVENT(Opening);
    REGISTER_EVENT(Opened);
    REGISTER_EVENT(Closing);
    REGISTER_EVENT(Closed);
    return 1;
}

OBJECT_MEMBERS(Flyout)
    READWRITE_PROPERTY(Flyout, Content)
    METHOD(Flyout, ShowAt)
END

OBJECT_METAFIELDS(Flyout)
    {"__metaindex", Widget___metaindex},
    {"__metanewindex", Widget___metanewindex},
    {"__gc", Widget___gc},
END
