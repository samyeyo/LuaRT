#include "pch.h"
#include "InfoBar.hpp"

using namespace winrt;
using namespace Microsoft::UI::Xaml::Controls;

luart_type TInfoBar;

static InfoBarSeverity SeverityFromLua(lua_State* L, int index) {
    const char* value = luaL_checkstring(L, index);
    if (strcmp(value, "Informational") == 0)
        return InfoBarSeverity::Informational;
    if (strcmp(value, "Success") == 0)
        return InfoBarSeverity::Success;
    if (strcmp(value, "Warning") == 0)
        return InfoBarSeverity::Warning;
    if (strcmp(value, "Error") == 0)
        return InfoBarSeverity::Error;
    luaL_error(L, "Invalid InfoBar.Severity '%s'", value);
    return InfoBarSeverity::Informational;
}

static const char* SeverityToLua(InfoBarSeverity value) {
    switch (value) {
    case InfoBarSeverity::Success:
        return "Success";
    case InfoBarSeverity::Warning:
        return "Warning";
    case InfoBarSeverity::Error:
        return "Error";
    case InfoBarSeverity::Informational:
    default:
        return "Informational";
    }
}

LUA_PROPERTY_GET(InfoBar, Severity) {
    auto value = UIGetControl<InfoBar>(L, 1, TInfoBar, [](auto control) {
        return control.Severity();
    });
    lua_pushstring(L, SeverityToLua(value));
    return 1;
}

LUA_PROPERTY_SET(InfoBar, Severity) {
    auto value = SeverityFromLua(L, 2);
    UISetControl<InfoBar>(L, 1, TInfoBar, [value](auto control) {
        control.Severity(value);
    });
    return 0;
}

LUA_CONSTRUCTOR(InfoBar) {
    auto value = CreateWidgetControl<InfoBar>(L);
    auto* ctrl = InitializeWidget(L, value, TInfoBar);
    REGISTER_EVENT(Closing);
    REGISTER_EVENT(Closed);
    return 1;
}

OBJECT_MEMBERS(InfoBar)
    READWRITE_PROPERTY(InfoBar, Severity)
END

OBJECT_METAFIELDS(InfoBar)
    {"__metaindex", Widget___metaindex},
    {"__metanewindex", Widget___metanewindex},
    {"__gc", Widget___gc},
END
