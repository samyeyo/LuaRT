#pragma once

#include "pch.h"
#include <functional>
#include <mutex>
#include <atomic>
#include <type_traits>
#include <utility>
#include <luart.h>
#include "Events.h"

using namespace winrt::Microsoft::UI::Xaml;

extern luart_type TWindow;

struct ExistingControl {
    static constexpr uint64_t Magic = 0x4C525457494E5549ull;
    uint64_t magic = Magic;
    std::shared_ptr<winrt::agile_ref<winrt::Windows::Foundation::IInspectable>> reference;
    const char* type = nullptr;
};

#define self(type) ((UIControl<type>*)lua_toself(L, 1, T##type))

struct UIControlBase {
    luart_type type = 0;
    int ref = LUA_NOREF;
    void (*destroy)(UIControlBase*) = nullptr;
    std::vector<std::function<void()>> revokers;
    std::shared_ptr<UIEventState> eventState = std::make_shared<UIEventState>();
    std::shared_ptr<winrt::agile_ref<winrt::Windows::Foundation::IInspectable>> existing;
    winrt::weak_ref<winrt::Windows::Foundation::IInspectable> inspectable;
};

template<typename T>
class UIControl : public UIControlBase {
public:
    winrt::weak_ref<T> control;
    T owned{ nullptr };

    UIControl() {
        destroy = [](UIControlBase* value) {
            delete static_cast<UIControl<T>*>(value);
        };
    }

    UIControl(T const& value) : UIControl() {
        set_control(value);
    }

    void set_control(T const& value, bool keepAlive = false) {
        if (keepAlive)
            owned = value;
        control = winrt::make_weak(value);
        auto object = value.template as<winrt::Windows::Foundation::IInspectable>();
        inspectable = winrt::make_weak(object);
    }

    void Initialize(lua_State* L) {
        if (lua_type(L, 2) != LUA_TTABLE)
            return;
        lua_pushnil(L);
        while (lua_next(L, 2) != 0) {
            const char* property = luaL_checkstring(L, -2);
            lua_pushvalue(L, -1);
            lua_setfield(L, 1, property);
            lua_pop(L, 1);
        }
    }
};

inline UIControlBase* GetUIControlBase(lua_State* L, int index) {
    auto* wrapper = reinterpret_cast<UIControlBase*>(lua_tocinstance(L, index, NULL));
    if (!wrapper)
        luaL_typeerror(L, index, "WinUI control");
    return wrapper;
}

inline winrt::Windows::Foundation::IInspectable GetInspectableControl(lua_State* L, int index);

class UIWindow : public UIControl<Window> {
public:
    HWND hwnd = nullptr;
    std::shared_ptr<std::atomic_bool> canclose = std::make_shared<std::atomic_bool>(true);
    winrt::Microsoft::UI::Xaml::FrameworkElement contentRoot{ nullptr };
};

bool RequestCloseAllWindows();

LUA_CONSTRUCTOR(Window);
LUA_METHOD(Window, Get);
extern const luaL_Reg Window_methods[];
extern const luaL_Reg Window_metafields[];
