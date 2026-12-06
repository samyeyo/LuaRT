#include "pch.h"
#include "TeachingTip.hpp"

using namespace winrt;
using namespace Microsoft::UI::Xaml;
using namespace Microsoft::UI::Xaml::Controls;

luart_type TTeachingTip;

LUAWINRT_INSPECTABLE_GET(TeachingTip, CloseButtonContent, TeachingTip, CloseButtonContent)
LUAWINRT_INSPECTABLE_SET(TeachingTip, CloseButtonContent, TeachingTip, CloseButtonContent)
LUAWINRT_INSPECTABLE_GET(TeachingTip, ActionButtonContent, TeachingTip, ActionButtonContent)
LUAWINRT_INSPECTABLE_SET(TeachingTip, ActionButtonContent, TeachingTip, ActionButtonContent)

LUA_PROPERTY_SET(TeachingTip, Target) {
    auto value = LuaToInspectable(L, 2);
    UISetControl<TeachingTip>(L, 1, TTeachingTip, [value](auto control) {
        if (auto element = value.try_as<FrameworkElement>())
            control.Target(element);
        else
            throw std::runtime_error("TeachingTip.Target requires a FrameworkElement");
    });
    return 0;
}

LUA_PROPERTY_GET(TeachingTip, IsOpen) {
    auto value = UIGetControl<TeachingTip>(L, 1, TTeachingTip, [](auto control) {
        return control.IsOpen();
    });
    lua_pushboolean(L, value);
    return 1;
}

// A TeachingTip hosts a Popup, so WinUI fails (and takes the process down) when it is
// opened while it is not part of a live visual tree. Lua code usually creates the tip
// detached and only sets Target, so attach it next to its target (or at the root of
// the window) the first time it is opened.
static void AttachToVisualTree(TeachingTip const& control) {
    if (control.XamlRoot())
        return;

    if (auto parent = control.Parent()) {
        if (auto oldPanel = parent.try_as<Panel>()) {
            uint32_t index = 0;
            if (oldPanel.Children().IndexOf(control, index))
                oldPanel.Children().RemoveAt(index);
        }
    }

    XamlRoot xamlRoot{ nullptr };
    Panel panel{ nullptr };
    if (auto target = control.Target()) {
        xamlRoot = target.XamlRoot();
        if (xamlRoot)
            panel = target.Parent().try_as<Panel>();
    }
    if (!panel) {
        if (!xamlRoot)
            xamlRoot = App::ContentXamlRoot();
        if (xamlRoot)
            panel = xamlRoot.Content().try_as<Panel>();
    }
    if (!panel)
        throw std::runtime_error("TeachingTip must be added to a panel (panel:Add(tip)) before it can be opened");
    panel.Children().Append(control);
}

LUA_PROPERTY_SET(TeachingTip, IsOpen) {
    auto value = lua_toboolean(L, 2) != 0;
    UISetControl<TeachingTip>(L, 1, TTeachingTip, [value](auto control) {
        if (value)
            AttachToVisualTree(control);
        control.IsOpen(value);
    });
    return 0;
}

LUA_CONSTRUCTOR(TeachingTip) {
    auto value = CreateWidgetControl<TeachingTip>(L);
    auto* ctrl = InitializeWidget(L, value, TTeachingTip);
    REGISTER_EVENT(ActionButtonClick);
    REGISTER_EVENT(Closed);
    REGISTER_EVENT(Closing);
    return 1;
}

OBJECT_MEMBERS(TeachingTip)
    READWRITE_PROPERTY(TeachingTip, IsOpen)
    READWRITE_PROPERTY(TeachingTip, CloseButtonContent)
    READWRITE_PROPERTY(TeachingTip, ActionButtonContent)
    {"set_Target", TeachingTip_setTarget},
    {"get_Content", Widget_getContent},
    {"set_Content", Widget_setContent},
END

OBJECT_METAFIELDS(TeachingTip)
    {"__metaindex", Widget___metaindex},
    {"__metanewindex", Widget___metanewindex},
    {"__gc", Widget___gc},
END
