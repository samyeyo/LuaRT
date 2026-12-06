#pragma once

#include <type_traits>
#include <luart.h>
#include "App.h"
#include "window.h"
#include "LuaWinRT.h"

LUA_CONSTRUCTOR(Widget);
LUA_METHOD(Widget, __gc);
LUA_METHOD(Widget, __metaindex);
LUA_METHOD(Widget, __metanewindex);

int InspectableToLua(lua_State* L, winrt::Windows::Foundation::IInspectable const& value);
winrt::Windows::Foundation::IInspectable LuaToInspectable(lua_State* L, int index);

extern luart_type TWidget;
extern const luaL_Reg Widget_methods[];
extern const luaL_Reg Widget_metafields[];

inline ExistingControl* GetExistingControl(lua_State* L) {
    if (lua_gettop(L) < 2 || !lua_islightuserdata(L, 2))
        return nullptr;
    auto* existing = static_cast<ExistingControl*>(lua_touserdata(L, 2));
    if (!existing || existing->magic != ExistingControl::Magic || !existing->reference)
        luaL_error(L, "Invalid internal WinUI control descriptor");
    return existing;
}

inline bool WidgetHasExistingControl(lua_State* L) {
    return GetExistingControl(L) != nullptr;
}

inline winrt::Windows::Foundation::IInspectable ResolveInspectable(UIControlBase* wrapper) {
    if (wrapper->existing)
        return wrapper->existing->get();
    return wrapper->inspectable.get();
}

[[noreturn]] inline void RaiseWinRTError(lua_State* L, const char* message) {
    lua_pushstring(L, message);
    lua_error(L);
}

template<typename T>
T UIGetValue(lua_State* L, std::function<T()> func) {
    try {
        return UIGetSync<T>(std::move(func));
    } catch (const std::exception& e) {
        RaiseWinRTError(L, e.what());
    } catch (...) {
        RaiseWinRTError(L, "WinUI operation failed");
    }
}

inline void UISetValue(lua_State* L, std::function<void()> func) {
    try {
        UISetSync(std::move(func));
    } catch (const std::exception& e) {
        RaiseWinRTError(L, e.what());
    } catch (...) {
        RaiseWinRTError(L, "WinUI operation failed");
    }
}

template<typename T, typename F>
auto UIGetControl(lua_State* L, int index, luart_type type, F&& func)
    -> decltype(func(std::declval<T>())) {
    auto* wrapper = reinterpret_cast<UIControl<T>*>(lua_checkcinstance(L, index, type));
    using Result = decltype(func(std::declval<T>()));
    return UIGetValue<Result>(L, [wrapper, func = std::forward<F>(func)]() mutable {
        auto object = ResolveInspectable(wrapper);
        auto value = object.template try_as<T>();
        if (!value)
            throw std::runtime_error("Control has been destroyed");
        return func(value);
    });
}

template<typename T, typename F>
void UISetControl(lua_State* L, int index, luart_type type, F&& func) {
    auto* wrapper = reinterpret_cast<UIControl<T>*>(lua_checkcinstance(L, index, type));
    UISetValue(L, [wrapper, func = std::forward<F>(func)]() mutable {
        auto object = ResolveInspectable(wrapper);
        auto value = object.template try_as<T>();
        if (!value)
            throw std::runtime_error("Control has been destroyed");
        func(value);
    });
}

template<typename F>
auto UIGetInspectable(lua_State* L, int index, F&& func)
    -> decltype(func(std::declval<winrt::Windows::Foundation::IInspectable>())) {
    auto* wrapper = GetUIControlBase(L, index);
    using Result = decltype(func(std::declval<winrt::Windows::Foundation::IInspectable>()));
    return UIGetValue<Result>(L, [wrapper, func = std::forward<F>(func)]() mutable {
        auto object = ResolveInspectable(wrapper);
        if (!object)
            throw std::runtime_error("Control has been destroyed");
        return func(object);
    });
}

template<typename F>
void UISetInspectable(lua_State* L, int index, F&& func) {
    auto* wrapper = GetUIControlBase(L, index);
    UISetValue(L, [wrapper, func = std::forward<F>(func)]() mutable {
        auto object = ResolveInspectable(wrapper);
        if (!object)
            throw std::runtime_error("Control has been destroyed");
        func(object);
    });
}

inline winrt::Windows::Foundation::IInspectable GetInspectableControl(lua_State* L, int index) {
    return UIGetInspectable(L, index, [](auto object) { return object; });
}

template<typename T>
T CreateWidgetControl(lua_State* L) {
    if (auto existing = GetExistingControl(L)) {
        auto valid = UIGetSync<bool>([existing]() {
            return existing && existing->reference && existing->reference->get().template try_as<T>() != nullptr;
        });
        if (!valid)
            luaL_error(L, "Invalid WinUI control");
        return nullptr;
    }

    if constexpr (std::is_same_v<T, winrt::Microsoft::UI::Xaml::FrameworkElement>) {
        luaL_error(L, "A FrameworkElement must be created from a WinUI object");
        return nullptr;
    } else {
        T value{ nullptr };
        try {
            UISetSync([&value]() { value = T{}; });
        } catch (const std::exception& e) {
            luaL_error(L, "Unable to create WinUI control: %s", e.what());
        } catch (...) {
            luaL_error(L, "Unable to create WinUI control");
        }
        if (!value)
            luaL_error(L, "Unable to create WinUI control");
        return value;
    }
}

template<typename T>
UIControl<T>* InitializeWidget(lua_State* L, T const& value, luart_type type) {
    ExistingControl* existing = nullptr;
    existing = GetExistingControl(L);

    auto* wrapper = new UIControl<T>();
    if (existing) {
        wrapper->existing = existing->reference;
    } else {
        wrapper->set_control(value, true);
    }
    lua_createcinstance(L, wrapper, type);
    lua_pushvalue(L, 1);
    wrapper->ref = luaL_ref(L, LUA_REGISTRYINDEX);
    {
        std::lock_guard<std::mutex> lock(wrapper->eventState->mutex);
        wrapper->eventState->ref = wrapper->ref;
    }
    wrapper->Initialize(L);
    delete existing;
    return wrapper;
}

#define LUAWINRT_STRING_GET(LuaObj, LuaProp, WinRTType, WinRTProp) \
LUA_PROPERTY_GET(LuaObj, LuaProp) { \
    auto value = UIGetControl<WinRTType>(L, 1, T##LuaObj, [](auto control) { return control.WinRTProp(); }); \
    lua_pushwstring(L, value.c_str()); \
    return 1; \
}

#define LUAWINRT_STRING_SET(LuaObj, LuaProp, WinRTType, WinRTProp) \
LUA_PROPERTY_SET(LuaObj, LuaProp) { \
    auto text = lua_towstring(L, 2); \
    auto value = winrt::hstring(text); \
    free(text); \
    UISetControl<WinRTType>(L, 1, T##LuaObj, [value](auto control) { control.WinRTProp(value); }); \
    return 0; \
}

#define LUAWINRT_BOOL_GET(LuaObj, LuaProp, WinRTType, WinRTProp) \
LUA_PROPERTY_GET(LuaObj, LuaProp) { \
    auto value = UIGetControl<WinRTType>(L, 1, T##LuaObj, [](auto control) { return control.WinRTProp(); }); \
    lua_pushboolean(L, value); \
    return 1; \
}

#define LUAWINRT_BOOL_SET(LuaObj, LuaProp, WinRTType, WinRTProp) \
LUA_PROPERTY_SET(LuaObj, LuaProp) { \
    auto value = lua_toboolean(L, 2) != 0; \
    UISetControl<WinRTType>(L, 1, T##LuaObj, [value](auto control) { control.WinRTProp(value); }); \
    return 0; \
}

#define LUAWINRT_INTEGER_GET(LuaObj, LuaProp, WinRTType, WinRTProp) \
LUA_PROPERTY_GET(LuaObj, LuaProp) { \
    auto value = UIGetControl<WinRTType>(L, 1, T##LuaObj, [](auto control) { return control.WinRTProp(); }); \
    lua_pushinteger(L, value); \
    return 1; \
}

#define LUAWINRT_INTEGER_SET(LuaObj, LuaProp, WinRTType, WinRTProp) \
LUA_PROPERTY_SET(LuaObj, LuaProp) { \
    auto value = static_cast<int32_t>(luaL_checkinteger(L, 2)); \
    UISetControl<WinRTType>(L, 1, T##LuaObj, [value](auto control) { control.WinRTProp(value); }); \
    return 0; \
}

#define LUAWINRT_DOUBLE_GET(LuaObj, LuaProp, WinRTType, WinRTProp) \
LUA_PROPERTY_GET(LuaObj, LuaProp) { \
    auto value = UIGetControl<WinRTType>(L, 1, T##LuaObj, [](auto control) { return control.WinRTProp(); }); \
    lua_pushnumber(L, value); \
    return 1; \
}

#define LUAWINRT_DOUBLE_SET(LuaObj, LuaProp, WinRTType, WinRTProp) \
LUA_PROPERTY_SET(LuaObj, LuaProp) { \
    auto value = luaL_checknumber(L, 2); \
    UISetControl<WinRTType>(L, 1, T##LuaObj, [value](auto control) { control.WinRTProp(value); }); \
    return 0; \
}

#define LUAWINRT_INSPECTABLE_GET(LuaObj, LuaProp, WinRTType, WinRTProp) \
LUA_PROPERTY_GET(LuaObj, LuaProp) { \
    auto value = UIGetControl<WinRTType>(L, 1, T##LuaObj, [](auto control) { return control.WinRTProp(); }); \
    return InspectableToLua(L, value); \
}

#define LUAWINRT_INSPECTABLE_SET(LuaObj, LuaProp, WinRTType, WinRTProp) \
LUA_PROPERTY_SET(LuaObj, LuaProp) { \
    auto value = LuaToInspectable(L, 2); \
    UISetControl<WinRTType>(L, 1, T##LuaObj, [value](auto control) { control.WinRTProp(value); }); \
    return 0; \
}

int Widget_getContent(lua_State* L);
int Widget_setContent(lua_State* L);
int Widget_getIsChecked(lua_State* L);
int Widget_setIsChecked(lua_State* L);

