#include "pch.h"
#include "ListView.hpp"

using namespace winrt;
using namespace Microsoft::UI::Xaml::Controls;
using namespace Windows::Foundation::Collections;

luart_type TListView;

LUA_PROPERTY_GET(ListView, Items) {
    auto values = UIGetControl<ListView>(L, 1, TListView, [](auto control) {
        std::vector<IInspectable> values;
        auto source = control.ItemsSource();

        if (source) {
            if (auto vector = source.try_as<IVector<IInspectable>>()) {
                auto count = vector.Size();
                values.reserve(count);
                for (uint32_t index = 0; index < count; ++index)
                    values.emplace_back(vector.GetAt(index));
                return values;
            }
            if (auto view = source.try_as<IVectorView<IInspectable>>()) {
                auto count = view.Size();
                values.reserve(count);
                for (uint32_t index = 0; index < count; ++index)
                    values.emplace_back(view.GetAt(index));
                return values;
            }
        }

        auto items = control.Items();
        auto count = items.Size();
        values.reserve(count);
        for (uint32_t index = 0; index < count; ++index)
            values.emplace_back(items.GetAt(index));
        return values;
    });

    lua_newtable(L);
    for (size_t index = 0; index < values.size(); ++index) {
        InspectableToLua(L, values[index]);
        lua_rawseti(L, -2, static_cast<lua_Integer>(index + 1));
    }
    return 1;
}

LUA_PROPERTY_SET(ListView, Items) {
    luaL_checktype(L, 2, LUA_TTABLE);
    auto length = static_cast<lua_Integer>(lua_rawlen(L, 2));
    std::vector<IInspectable> values;
    values.reserve(static_cast<size_t>(length));

    for (lua_Integer index = 1; index <= length; ++index) {
        lua_rawgeti(L, 2, index);
        values.emplace_back(LuaToInspectable(L, -1));
        lua_pop(L, 1);
    }

    UISetControl<ListView>(L, 1, TListView, [values = std::move(values)](auto control) {
        auto items = single_threaded_observable_vector<IInspectable>();
        for (auto const& value : values)
            items.Append(value);

        if (control.ItemsSource())
            control.ItemsSource(nullptr);
        else
            control.Items().Clear();
        control.ItemsSource(items);
    });
    return 0;
}

LUAWINRT_INTEGER_GET(ListView, SelectedIndex, ListView, SelectedIndex)
LUAWINRT_INTEGER_SET(ListView, SelectedIndex, ListView, SelectedIndex)

LUA_PROPERTY_GET(ListView, SelectedItem) {
    auto value = UIGetControl<ListView>(L, 1, TListView, [](auto control) {
        return control.SelectedItem();
    });
    return InspectableToLua(L, value);
}

LUA_CONSTRUCTOR(ListView) {
    auto value = CreateWidgetControl<ListView>(L);
    auto* ctrl = InitializeWidget(L, value, TListView);
    REGISTER_EVENT(SelectionChanged);
    return 1;
}

OBJECT_MEMBERS(ListView)
    READWRITE_PROPERTY(ListView, Items)
    READWRITE_PROPERTY(ListView, SelectedIndex)
    READONLY_PROPERTY(ListView, SelectedItem)
END

OBJECT_METAFIELDS(ListView)
    {"__metaindex", Widget___metaindex},
    {"__metanewindex", Widget___metanewindex},
    {"__gc", Widget___gc},
END
