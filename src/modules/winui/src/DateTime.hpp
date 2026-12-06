#pragma once

#include <cstdint>
#include <luart.h>
#include <winrt/Windows.Foundation.h>

namespace winui::datetime {

constexpr int64_t TicksPerSecond = 10000000LL;
constexpr int64_t SecondsFrom1601To1970 = 11644473600LL;

inline int64_t DaysFromCivil(int year, unsigned month, unsigned day) {
    year -= month <= 2;
    const int64_t era = (year >= 0 ? year : year - 399) / 400;
    const unsigned yoe = static_cast<unsigned>(year - era * 400);
    const unsigned doy = (153 * (month + (month > 2 ? -3 : 9)) + 2) / 5 + day - 1;
    const unsigned doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
    return era * 146097 + static_cast<int64_t>(doe) - 719468;
}

inline void CivilFromDays(int64_t days, int& year, unsigned& month, unsigned& day) {
    days += 719468;
    const int64_t era = (days >= 0 ? days : days - 146096) / 146097;
    const unsigned doe = static_cast<unsigned>(days - era * 146097);
    const unsigned yoe = (doe - doe / 1460 + doe / 36524 - doe / 146096) / 365;
    const auto y = static_cast<int64_t>(yoe) + era * 400;
    const unsigned doy = doe - (365 * yoe + yoe / 4 - yoe / 100);
    const unsigned mp = (5 * doy + 2) / 153;
    const unsigned d = doy - (153 * mp + 2) / 5 + 1;
    const unsigned m = mp + (mp < 10 ? 3 : -9);
    year = static_cast<int>(y + (m <= 2));
    month = m;
    day = d;
}

inline winrt::Windows::Foundation::DateTime FromTicks(int64_t ticks) {
    return winrt::Windows::Foundation::DateTime{ winrt::Windows::Foundation::DateTime::duration(ticks) };
}

inline int64_t ToTicks(winrt::Windows::Foundation::DateTime const& value) {
    return value.time_since_epoch().count();
}

inline winrt::Windows::Foundation::DateTime DateTimeFromCivil(int year, unsigned month, unsigned day) {
    auto seconds = DaysFromCivil(year, month, day) * 86400 + SecondsFrom1601To1970;
    return FromTicks(seconds * TicksPerSecond);
}

inline void CivilFromDateTime(winrt::Windows::Foundation::DateTime const& value, int& year, unsigned& month, unsigned& day) {
    auto seconds = ToTicks(value) / TicksPerSecond - SecondsFrom1601To1970;
    auto days = seconds / 86400;
    if (seconds % 86400 < 0)
        --days;
    CivilFromDays(days, year, month, day);
}

inline int DaysInMonth(int year, unsigned month) {
    static const unsigned days[] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    if (month == 2 && ((year % 4 == 0 && year % 100 != 0) || year % 400 == 0))
        return 29;
    return static_cast<int>(days[month - 1]);
}

inline void ReadDate(lua_State* L, int index, int& year, unsigned& month, unsigned& day) {
    luaL_checktype(L, index, LUA_TTABLE);
    lua_getfield(L, index, "year");
    year = static_cast<int>(luaL_checkinteger(L, -1));
    lua_pop(L, 1);
    lua_getfield(L, index, "month");
    month = static_cast<unsigned>(luaL_checkinteger(L, -1));
    lua_pop(L, 1);
    lua_getfield(L, index, "day");
    day = static_cast<unsigned>(luaL_checkinteger(L, -1));
    lua_pop(L, 1);

    if (month < 1 || month > 12)
        luaL_error(L, "Invalid date month %d (expected 1-12)", static_cast<int>(month));
    auto last = DaysInMonth(year, month);
    if (day < 1 || day > static_cast<unsigned>(last))
        luaL_error(L, "Invalid date day %d for %04d-%02u (expected 1-%d)",
            static_cast<int>(day), year, month, last);
}

inline void PushDate(lua_State* L, winrt::Windows::Foundation::DateTime const& value) {
    int year;
    unsigned month;
    unsigned day;
    CivilFromDateTime(value, year, month, day);
    lua_newtable(L);
    lua_pushinteger(L, year);           lua_setfield(L, -2, "year");
    lua_pushinteger(L, month);          lua_setfield(L, -2, "month");
    lua_pushinteger(L, day);            lua_setfield(L, -2, "day");
}

inline void ReadTime(lua_State* L, int index, int& hour, int& minute, int& second) {
    luaL_checktype(L, index, LUA_TTABLE);
    lua_getfield(L, index, "hour");
    hour = static_cast<int>(luaL_optinteger(L, -1, 0));
    lua_pop(L, 1);
    lua_getfield(L, index, "minute");
    minute = static_cast<int>(luaL_optinteger(L, -1, 0));
    lua_pop(L, 1);
    lua_getfield(L, index, "second");
    second = static_cast<int>(luaL_optinteger(L, -1, 0));
    lua_pop(L, 1);

    if (hour < 0 || hour > 23)
        luaL_error(L, "Invalid time hour %d (expected 0-23)", hour);
    if (minute < 0 || minute > 59)
        luaL_error(L, "Invalid time minute %d (expected 0-59)", minute);
    if (second < 0 || second > 59)
        luaL_error(L, "Invalid time second %d (expected 0-59)", second);
}

inline winrt::Windows::Foundation::TimeSpan TimeSpanFromTime(int hour, int minute, int second) {
    auto ticks = (static_cast<int64_t>(hour) * 3600 + minute * 60 + second) * TicksPerSecond;
    return winrt::Windows::Foundation::TimeSpan{ ticks };
}

inline void PushTime(lua_State* L, winrt::Windows::Foundation::TimeSpan const& value) {
    auto total = value.count() / TicksPerSecond;
    if (total < 0)
        total = 0;
    total %= 86400;
    lua_newtable(L);
    lua_pushinteger(L, static_cast<lua_Integer>(total / 3600));         lua_setfield(L, -2, "hour");
    lua_pushinteger(L, static_cast<lua_Integer>((total / 60) % 60));    lua_setfield(L, -2, "minute");
    lua_pushinteger(L, static_cast<lua_Integer>(total % 60));          lua_setfield(L, -2, "second");
}

}
