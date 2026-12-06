#include "pch.h"
#include "CommandBar.hpp"
#include "AppBarButton.hpp"
#include "ObjectFactory.hpp"

using namespace winrt;
using namespace Microsoft::UI::Xaml::Controls;

luart_type TCommandBar;

static hstring OptionalString(lua_State* L, int index) {
    if (lua_isnoneornil(L, index))
        return hstring();
    auto text = lua_towstring(L, index);
    auto value = hstring(text);
    free(text);
    return value;
}

LUA_METHOD(CommandBar, AddButton) {
    auto label = OptionalString(L, 2);
    auto icon = OptionalString(L, 3);
    auto secondary = lua_toboolean(L, 4) != 0;

    auto item = UIGetInspectable(L, 1, [label, icon, secondary](auto object) -> IInspectable {
        auto control = object.try_as<CommandBar>();
        if (!control)
            throw std::runtime_error("Control has been destroyed");

        AppBarButton button;
        button.Label(label);
        if (!icon.empty()) {
            FontIcon fontIcon;
            fontIcon.Glyph(icon);
            button.Icon(fontIcon);
        }
        if (secondary)
            control.SecondaryCommands().Append(button);
        else
            control.PrimaryCommands().Append(button);
        return button;
    });
    PushUIObject(L, item);
    return 1;
}

LUA_METHOD(CommandBar, AddSeparator) {
    auto secondary = lua_toboolean(L, 2) != 0;
    UISetControl<CommandBar>(L, 1, TCommandBar, [secondary](auto control) {
        AppBarSeparator separator;
        if (secondary)
            control.SecondaryCommands().Append(separator);
        else
            control.PrimaryCommands().Append(separator);
    });
    return 0;
}

LUAWINRT_BOOL_GET(CommandBar, IsOpen, CommandBar, IsOpen)
LUAWINRT_BOOL_SET(CommandBar, IsOpen, CommandBar, IsOpen)

LUA_CONSTRUCTOR(CommandBar) {
    auto value = CreateWidgetControl<CommandBar>(L);
    auto* ctrl = InitializeWidget(L, value, TCommandBar);
    REGISTER_EVENT(Opening);
    REGISTER_EVENT(Opened);
    REGISTER_EVENT(Closing);
    REGISTER_EVENT(Closed);
    return 1;
}

OBJECT_MEMBERS(CommandBar)
    READWRITE_PROPERTY(CommandBar, IsOpen)
    METHOD(CommandBar, AddButton)
    METHOD(CommandBar, AddSeparator)
END

OBJECT_METAFIELDS(CommandBar)
    {"__metaindex", Widget___metaindex},
    {"__metanewindex", Widget___metanewindex},
    {"__gc", Widget___gc},
END
