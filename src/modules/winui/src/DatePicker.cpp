#include "pch.h"
#include "DatePicker.hpp"
#include "DateTime.hpp"

using namespace winrt;
using namespace Microsoft::UI::Xaml::Controls;

luart_type TDatePicker;

LUA_PROPERTY_GET(DatePicker, Date) {
    auto value = UIGetControl<DatePicker>(L, 1, TDatePicker, [](auto control) {
        return control.Date();
    });
    winui::datetime::PushDate(L, value);
    return 1;
}

LUA_PROPERTY_SET(DatePicker, Date) {
    int year;
    unsigned month;
    unsigned day;
    winui::datetime::ReadDate(L, 2, year, month, day);
    UISetControl<DatePicker>(L, 1, TDatePicker, [year, month, day](auto control) {
        control.Date(winui::datetime::DateTimeFromCivil(year, month, day));
    });
    return 0;
}

LUA_CONSTRUCTOR(DatePicker) {
    auto value = CreateWidgetControl<DatePicker>(L);
    auto* ctrl = InitializeWidget(L, value, TDatePicker);
    REGISTER_EVENT(DateChanged);
    return 1;
}

OBJECT_MEMBERS(DatePicker)
    READWRITE_PROPERTY(DatePicker, Date)
END

OBJECT_METAFIELDS(DatePicker)
    {"__metaindex", Widget___metaindex},
    {"__metanewindex", Widget___metanewindex},
    {"__gc", Widget___gc},
END
