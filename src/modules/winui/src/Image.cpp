#include "pch.h"
#include "Image.hpp"

#include <string>
#include <winrt/Microsoft.UI.Xaml.Media.h>
#include <winrt/Microsoft.UI.Xaml.Media.Imaging.h>

using namespace winrt;
using namespace Microsoft::UI::Xaml;
using namespace Microsoft::UI::Xaml::Controls;
using namespace Microsoft::UI::Xaml::Media;
using namespace Microsoft::UI::Xaml::Media::Imaging;
using namespace Windows::Foundation;

luart_type TImage;

static Uri UriFromLua(lua_State* L, int index) {
    auto text = lua_towstring(L, index);
    std::wstring value(text);
    free(text);
    for (auto& ch : value)
        if (ch == L'\\')
            ch = L'/';
    if (value.find(L"://") == std::wstring::npos)
        value = L"file:///" + value;
    return Uri(hstring(value));
}

LUA_PROPERTY_GET(Image, Source) {
    auto uri = UIGetControl<Image>(L, 1, TImage, [](auto control) -> hstring {
        auto source = control.Source();
        if (auto bitmap = source.try_as<BitmapImage>()) {
            auto value = bitmap.UriSource();
            if (value)
                return value.ToString();
        }
        return hstring{};
    });
    if (uri.empty())
        lua_pushnil(L);
    else
        lua_pushwstring(L, uri.c_str());
    return 1;
}

LUA_PROPERTY_SET(Image, Source) {
    auto uri = UriFromLua(L, 2);
    UISetControl<Image>(L, 1, TImage, [uri](auto control) {
        BitmapImage bitmap;
        bitmap.UriSource(uri);
        control.Source(bitmap);
    });
    return 0;
}

static Stretch StretchFromLua(lua_State* L, int index) {
    const char* value = luaL_checkstring(L, index);
    if (strcmp(value, "None") == 0) return Stretch::None;
    if (strcmp(value, "Fill") == 0) return Stretch::Fill;
    if (strcmp(value, "Uniform") == 0) return Stretch::Uniform;
    if (strcmp(value, "UniformToFill") == 0) return Stretch::UniformToFill;
    luaL_error(L, "Invalid Image.Stretch '%s'", value);
    return Stretch::Uniform;
}

static const char* StretchToLua(Stretch value) {
    switch (value) {
    case Stretch::None: return "None";
    case Stretch::Fill: return "Fill";
    case Stretch::UniformToFill: return "UniformToFill";
    case Stretch::Uniform:
    default: return "Uniform";
    }
}

LUA_PROPERTY_GET(Image, Stretch) {
    auto value = UIGetControl<Image>(L, 1, TImage, [](auto control) {
        return control.Stretch();
    });
    lua_pushstring(L, StretchToLua(value));
    return 1;
}

LUA_PROPERTY_SET(Image, Stretch) {
    auto value = StretchFromLua(L, 2);
    UISetControl<Image>(L, 1, TImage, [value](auto control) {
        control.Stretch(value);
    });
    return 0;
}

LUA_CONSTRUCTOR(Image) {
    auto value = CreateWidgetControl<Image>(L);
    InitializeWidget(L, value, TImage);
    return 1;
}

OBJECT_MEMBERS(Image)
    READWRITE_PROPERTY(Image, Source)
    READWRITE_PROPERTY(Image, Stretch)
END

OBJECT_METAFIELDS(Image)
    {"__metaindex", Widget___metaindex},
    {"__metanewindex", Widget___metanewindex},
    {"__gc", Widget___gc},
END
