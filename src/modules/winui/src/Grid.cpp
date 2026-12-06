#include "pch.h"
#include "Grid.hpp"

using namespace winrt;
using namespace Microsoft::UI::Xaml;
using namespace Microsoft::UI::Xaml::Controls;

luart_type TGrid;

static GridLength GridLengthFromLua(lua_State* L, int index) {
    if (lua_type(L, index) == LUA_TNUMBER) {
        auto value = luaL_checknumber(L, index);
        if (value < 0)
            luaL_error(L, "Grid track size cannot be negative");
        return GridLength{ value, GridUnitType::Pixel };
    }

    const char* text = luaL_checkstring(L, index);
    if (_stricmp(text, "Auto") == 0)
        return GridLength{ 1.0, GridUnitType::Auto };

    char* end = nullptr;
    auto weight = strtod(text, &end);
    while (end && *end == ' ')
        ++end;
    if (end && *end == '*' && *(end + 1) == '\0') {
        if (weight < 0)
            luaL_error(L, "Grid track size cannot be negative");
        return GridLength{ weight == 0 ? 1.0 : weight, GridUnitType::Star };
    }

    luaL_error(L, "Invalid Grid track size '%s' (use a number, \"Auto\", \"*\" or \"2*\")", text);
    return GridLength{ 1.0, GridUnitType::Star };
}

LUA_METHOD(Grid, AddRow) {
    auto height = GridLengthFromLua(L, 2);
    UISetControl<Grid>(L, 1, TGrid, [height](auto control) {
        RowDefinition definition;
        definition.Height(height);
        control.RowDefinitions().Append(definition);
    });
    return 0;
}

LUA_METHOD(Grid, AddColumn) {
    auto width = GridLengthFromLua(L, 2);
    UISetControl<Grid>(L, 1, TGrid, [width](auto control) {
        ColumnDefinition definition;
        definition.Width(width);
        control.ColumnDefinitions().Append(definition);
    });
    return 0;
}

LUA_METHOD(Grid, Add) {
    auto child = GetInspectableControl(L, 2);
    auto row = static_cast<int32_t>(luaL_optinteger(L, 3, 1)) - 1;
    auto column = static_cast<int32_t>(luaL_optinteger(L, 4, 1)) - 1;
    auto rowSpan = static_cast<int32_t>(luaL_optinteger(L, 5, 1));
    auto columnSpan = static_cast<int32_t>(luaL_optinteger(L, 6, 1));

    if (row < 0 || column < 0)
        luaL_error(L, "Grid row and column are 1-based");
    if (rowSpan < 1 || columnSpan < 1)
        luaL_error(L, "Grid row and column spans must be at least 1");

    UISetControl<Grid>(L, 1, TGrid, [child, row, column, rowSpan, columnSpan](auto control) {
        auto element = child.try_as<FrameworkElement>();
        if (!element)
            throw std::runtime_error("Grid.Add requires a widget");
        Grid::SetRow(element, row);
        Grid::SetColumn(element, column);
        Grid::SetRowSpan(element, rowSpan);
        Grid::SetColumnSpan(element, columnSpan);
        control.Children().Append(element);
    });
    return 0;
}

LUAWINRT_DOUBLE_GET(Grid, RowSpacing, Grid, RowSpacing)
LUAWINRT_DOUBLE_SET(Grid, RowSpacing, Grid, RowSpacing)
LUAWINRT_DOUBLE_GET(Grid, ColumnSpacing, Grid, ColumnSpacing)
LUAWINRT_DOUBLE_SET(Grid, ColumnSpacing, Grid, ColumnSpacing)

LUA_CONSTRUCTOR(Grid) {
    auto value = CreateWidgetControl<Grid>(L);
    InitializeWidget(L, value, TGrid);
    return 1;
}

OBJECT_MEMBERS(Grid)
    READWRITE_PROPERTY(Grid, RowSpacing)
    READWRITE_PROPERTY(Grid, ColumnSpacing)
    METHOD(Grid, Add)
    METHOD(Grid, AddRow)
    METHOD(Grid, AddColumn)
END

OBJECT_METAFIELDS(Grid)
    {"__metaindex", Widget___metaindex},
    {"__metanewindex", Widget___metanewindex},
    {"__gc", Widget___gc},
END
