#pragma once

#include "Widget.hpp"

namespace winui_text {

using TextWrapping = winrt::Microsoft::UI::Xaml::TextWrapping;
using TextAlignment = winrt::Microsoft::UI::Xaml::TextAlignment;

inline TextWrapping FromWrapping(lua_State* L, int index) {
    const char* value = luaL_checkstring(L, index);
    if (strcmp(value, "NoWrap") == 0)
        return TextWrapping::NoWrap;
    if (strcmp(value, "Wrap") == 0)
        return TextWrapping::Wrap;
    if (strcmp(value, "WrapWholeWords") == 0)
        return TextWrapping::WrapWholeWords;
    luaL_error(L, "Invalid TextWrapping '%s'", value);
    return TextWrapping::NoWrap;
}

inline const char* ToWrapping(TextWrapping value) {
    switch (value) {
    case TextWrapping::Wrap:
        return "Wrap";
    case TextWrapping::WrapWholeWords:
        return "WrapWholeWords";
    case TextWrapping::NoWrap:
    default:
        return "NoWrap";
    }
}

inline TextAlignment FromAlignment(lua_State* L, int index) {
    const char* value = luaL_checkstring(L, index);
    if (strcmp(value, "Left") == 0)
        return TextAlignment::Left;
    if (strcmp(value, "Center") == 0)
        return TextAlignment::Center;
    if (strcmp(value, "Right") == 0)
        return TextAlignment::Right;
    if (strcmp(value, "Justify") == 0)
        return TextAlignment::Justify;
    if (strcmp(value, "DetectFromContent") == 0)
        return TextAlignment::DetectFromContent;
    luaL_error(L, "Invalid TextAlignment '%s'", value);
    return TextAlignment::Left;
}

inline const char* ToAlignment(TextAlignment value) {
    switch (value) {
    case TextAlignment::Center:
        return "Center";
    case TextAlignment::Right:
        return "Right";
    case TextAlignment::Justify:
        return "Justify";
    case TextAlignment::DetectFromContent:
        return "DetectFromContent";
    case TextAlignment::Left:
    default:
        return "Left";
    }
}

}
