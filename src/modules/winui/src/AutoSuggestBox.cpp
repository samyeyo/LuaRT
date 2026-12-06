#include "pch.h"
#include "AutoSuggestBox.hpp"

using namespace winrt;
using namespace Microsoft::UI::Xaml::Controls;

luart_type TAutoSuggestBox;

LUA_PROPERTY_GET(AutoSuggestBox, IsSuggestionListOpen) {
    auto value = UIGetControl<AutoSuggestBox>(L, 1, TAutoSuggestBox, [](auto control) {
        return control.IsSuggestionListOpen();
    });
    lua_pushboolean(L, value);
    return 1;
}

LUA_PROPERTY_SET(AutoSuggestBox, IsSuggestionListOpen) {
    auto value = lua_toboolean(L, 2) != 0;
    UISetControl<AutoSuggestBox>(L, 1, TAutoSuggestBox, [value](auto control) {
        control.IsSuggestionListOpen(value);
    });
    return 0;
}

LUA_PROPERTY_SET(AutoSuggestBox, Suggestions) {
    luaL_checktype(L, 2, LUA_TTABLE);

    std::vector<hstring> values;
    auto length = static_cast<lua_Integer>(lua_rawlen(L, 2));
    values.reserve(static_cast<size_t>(length));
    for (lua_Integer index = 1; index <= length; ++index) {
        lua_rawgeti(L, 2, index);
        luaL_checktype(L, -1, LUA_TSTRING);
        auto text = lua_towstring(L, -1);
        values.emplace_back(text);
        free(text);
        lua_pop(L, 1);
    }

    UISetControl<AutoSuggestBox>(L, 1, TAutoSuggestBox, [values = std::move(values)](auto control) {
        auto suggestions = single_threaded_observable_vector<IInspectable>();
        for (auto const& value : values)
            suggestions.Append(box_value(value));
        control.ItemsSource(suggestions);
    });
    return 0;
}

LUA_CONSTRUCTOR(AutoSuggestBox) {
    auto value = CreateWidgetControl<AutoSuggestBox>(L);
    auto* ctrl = InitializeWidget(L, value, TAutoSuggestBox);
    REGISTER_EVENT(TextChanged);
    REGISTER_EVENT(SuggestionChosen);
    REGISTER_EVENT(QuerySubmitted);
    return 1;
}

OBJECT_MEMBERS(AutoSuggestBox)
    READWRITE_PROPERTY(AutoSuggestBox, IsSuggestionListOpen)
    {"set_Suggestions", AutoSuggestBox_setSuggestions},
END

OBJECT_METAFIELDS(AutoSuggestBox)
    {"__metaindex", Widget___metaindex},
    {"__metanewindex", Widget___metanewindex},
    {"__gc", Widget___gc},
END
