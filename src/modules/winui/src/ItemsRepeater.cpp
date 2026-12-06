#include "pch.h"
#include "ItemsRepeater.hpp"

using namespace winrt;
using namespace Microsoft::UI::Xaml::Controls;
using namespace Windows::Foundation::Collections;

luart_type TItemsRepeater;

LUA_PROPERTY_SET(ItemsRepeater, ItemsSource) {
    luaL_checktype(L, 2, LUA_TTABLE);
    auto length = static_cast<lua_Integer>(lua_rawlen(L, 2));
    std::vector<IInspectable> values;
    values.reserve(static_cast<size_t>(length));

    for (lua_Integer index = 1; index <= length; ++index) {
        lua_rawgeti(L, 2, index);
        values.emplace_back(LuaToInspectable(L, -1));
        lua_pop(L, 1);
    }

    UISetControl<ItemsRepeater>(L, 1, TItemsRepeater, [values = std::move(values)](auto control) {
        auto items = single_threaded_observable_vector<IInspectable>();
        for (auto const& value : values)
            items.Append(value);
        control.ItemsSource(items);
    });
    return 0;
}

LUA_PROPERTY_SET(ItemsRepeater, ItemTemplate) {
    auto text = lua_towstring(L, 2);
    auto xaml = hstring(text);
    free(text);
    UISetControl<ItemsRepeater>(L, 1, TItemsRepeater, [xaml](auto control) {
        auto object = Microsoft::UI::Xaml::Markup::XamlReader::Load(xaml);
        auto dataTemplate = object.try_as<Microsoft::UI::Xaml::DataTemplate>();
        if (!dataTemplate)
            throw std::runtime_error("ItemTemplate must load a DataTemplate");
        control.ItemTemplate(dataTemplate);
    });
    return 0;
}

LUA_CONSTRUCTOR(ItemsRepeater) {
    auto value = CreateWidgetControl<ItemsRepeater>(L);
    auto* ctrl = InitializeWidget(L, value, TItemsRepeater);
    REGISTER_EVENT(ElementPrepared);
    REGISTER_EVENT(ElementClearing);
    return 1;
}

OBJECT_MEMBERS(ItemsRepeater)
    {"set_ItemsSource", ItemsRepeater_setItemsSource},
    {"set_ItemTemplate", ItemsRepeater_setItemTemplate},
END

OBJECT_METAFIELDS(ItemsRepeater)
    {"__metaindex", Widget___metaindex},
    {"__metanewindex", Widget___metanewindex},
    {"__gc", Widget___gc},
END
