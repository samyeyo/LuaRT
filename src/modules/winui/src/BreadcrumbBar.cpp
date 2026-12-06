#include "pch.h"
#include "BreadcrumbBar.hpp"

using namespace winrt;
using namespace Microsoft::UI::Xaml::Controls;
using namespace Windows::Foundation::Collections;

luart_type TBreadcrumbBar;

LUA_PROPERTY_SET(BreadcrumbBar, ItemsSource) {
    luaL_checktype(L, 2, LUA_TTABLE);
    auto length = static_cast<lua_Integer>(lua_rawlen(L, 2));
    std::vector<hstring> values;
    values.reserve(static_cast<size_t>(length));

    for (lua_Integer index = 1; index <= length; ++index) {
        lua_rawgeti(L, 2, index);
        luaL_checktype(L, -1, LUA_TSTRING);
        auto text = lua_towstring(L, -1);
        values.emplace_back(text);
        free(text);
        lua_pop(L, 1);
    }

    UISetControl<BreadcrumbBar>(L, 1, TBreadcrumbBar, [values = std::move(values)](auto control) {
        auto items = single_threaded_observable_vector<IInspectable>();
        for (auto const& value : values)
            items.Append(box_value(value));
        control.ItemsSource(items);
    });
    return 0;
}

LUA_CONSTRUCTOR(BreadcrumbBar) {
    auto value = CreateWidgetControl<BreadcrumbBar>(L);
    auto* ctrl = InitializeWidget(L, value, TBreadcrumbBar);
    REGISTER_EVENT(ItemClicked);
    return 1;
}

OBJECT_MEMBERS(BreadcrumbBar)
    {"set_ItemsSource", BreadcrumbBar_setItemsSource},
END

OBJECT_METAFIELDS(BreadcrumbBar)
    {"__metaindex", Widget___metaindex},
    {"__metanewindex", Widget___metanewindex},
    {"__gc", Widget___gc},
END
