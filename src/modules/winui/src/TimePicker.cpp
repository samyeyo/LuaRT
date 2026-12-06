#include "pch.h"
#include "TimePicker.hpp"
#include "DateTime.hpp"

using namespace winrt;
using namespace Microsoft::UI::Xaml::Controls;

luart_type TTimePicker;

LUA_PROPERTY_GET(TimePicker, Time) {
    auto value = UIGetControl<TimePicker>(L, 1, TTimePicker, [](auto control) {
        return control.Time();
    });
    winui::datetime::PushTime(L, value);
    return 1;
}

LUA_PROPERTY_SET(TimePicker, Time) {
    int hour;
    int minute;
    int second;
    winui::datetime::ReadTime(L, 2, hour, minute, second);
    auto value = winui::datetime::TimeSpanFromTime(hour, minute, second);
    UISetControl<TimePicker>(L, 1, TTimePicker, [value](auto control) {
        control.Time(value);
    });
    return 0;
}

LUA_CONSTRUCTOR(TimePicker) {
    auto value = CreateWidgetControl<TimePicker>(L);
    auto* ctrl = InitializeWidget(L, value, TTimePicker);
    REGISTER_EVENT(TimeChanged);
    return 1;
}

OBJECT_MEMBERS(TimePicker)
    READWRITE_PROPERTY(TimePicker, Time)
END

OBJECT_METAFIELDS(TimePicker)
    {"__metaindex", Widget___metaindex},
    {"__metanewindex", Widget___metanewindex},
    {"__gc", Widget___gc},
END
