#include "pch.h"
#include "CalendarDatePicker.hpp"
#include "DateTime.hpp"

using namespace winrt;
using namespace Microsoft::UI::Xaml::Controls;

luart_type TCalendarDatePicker;

LUA_PROPERTY_GET(CalendarDatePicker, Date) {
    auto value = UIGetControl<CalendarDatePicker>(L, 1, TCalendarDatePicker, [](auto control) {
        return control.Date();
    });
    if (!value) {
        lua_pushnil(L);
        return 1;
    }
    winui::datetime::PushDate(L, value.Value());
    return 1;
}

LUA_PROPERTY_SET(CalendarDatePicker, Date) {
    if (lua_isnil(L, 2)) {
        UISetControl<CalendarDatePicker>(L, 1, TCalendarDatePicker, [](auto control) {
            control.Date(nullptr);
        });
        return 0;
    }

    int year;
    unsigned month;
    unsigned day;
    winui::datetime::ReadDate(L, 2, year, month, day);
    UISetControl<CalendarDatePicker>(L, 1, TCalendarDatePicker, [year, month, day](auto control) {
        control.Date(box_value(winui::datetime::DateTimeFromCivil(year, month, day))
            .as<winrt::Windows::Foundation::IReference<winrt::Windows::Foundation::DateTime>>());
    });
    return 0;
}

LUA_CONSTRUCTOR(CalendarDatePicker) {
    auto value = CreateWidgetControl<CalendarDatePicker>(L);
    auto* ctrl = InitializeWidget(L, value, TCalendarDatePicker);
    REGISTER_EVENT(DateChanged);
    return 1;
}

OBJECT_MEMBERS(CalendarDatePicker)
    READWRITE_PROPERTY(CalendarDatePicker, Date)
END

OBJECT_METAFIELDS(CalendarDatePicker)
    {"__metaindex", Widget___metaindex},
    {"__metanewindex", Widget___metanewindex},
    {"__gc", Widget___gc},
END
