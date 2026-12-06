#pragma once

#include "pch.h"
#include <winrt/Windows.System.h>
#include <winrt/Microsoft.UI.Xaml.Input.h>
#include <memory>
#include <mutex>
#include <string>
#include <vector>
#include <type_traits>

struct UIEventState {
    std::mutex mutex;
    int ref = LUA_NOREF;
    bool active = true;
};

struct UIEvent {
    std::shared_ptr<UIEventState> state;
    int ref;
    std::string eventName;
    std::vector<winrt::Windows::Foundation::IInspectable> args;
    std::string payload;
};

void QueueUIEvent(std::shared_ptr<UIEventState> const& state,
                  const char* eventName,
                  winrt::Windows::Foundation::IInspectable const& args,
                  std::string const& payload = std::string());

inline std::string WinKeyName(winrt::Windows::System::VirtualKey key) {
    using VK = winrt::Windows::System::VirtualKey;
    switch (key) {
    case VK::Enter: return "Enter";
    case VK::Escape: return "Escape";
    case VK::Tab: return "Tab";
    case VK::Space: return "Space";
    case VK::Back: return "Backspace";
    case VK::Delete: return "Delete";
    case VK::Left: return "Left";
    case VK::Right: return "Right";
    case VK::Up: return "Up";
    case VK::Down: return "Down";
    case VK::Home: return "Home";
    case VK::End: return "End";
    case VK::PageUp: return "PageUp";
    case VK::PageDown: return "PageDown";
    default: break;
    }
    auto value = static_cast<int32_t>(key);
    if (value >= static_cast<int32_t>(VK::A) && value <= static_cast<int32_t>(VK::Z))
        return std::string(1, static_cast<char>(value));
    if (value >= static_cast<int32_t>(VK::Number0) && value <= static_cast<int32_t>(VK::Number9))
        return std::string(1, static_cast<char>(value));
    if (value >= static_cast<int32_t>(VK::F1) && value <= static_cast<int32_t>(VK::F12))
        return "F" + std::to_string(value - static_cast<int32_t>(VK::F1) + 1);
    return std::to_string(value);
}

// Unregistering a XAML event handler happens from a Lua finalizer, where a
// C++ exception would cross the Lua C API boundary and take the process down.
#define UNREGISTER_EVENT_HANDLER(Unsubscribe) \
    do { \
        try { \
            Unsubscribe; \
        } catch (...) { \
        } \
    } while (false)

#define REGISTER_EVENT_AS(eventName, ControlType) \
    do { \
        auto state = ctrl->eventState; \
        auto reference = ctrl->existing; \
        auto token = UIGetSync<winrt::event_token>([ctrl, reference, state]() { \
            if (reference) { \
                auto control = reference->get().try_as<ControlType>(); \
                if (!control) \
                    throw std::runtime_error("Control has been destroyed"); \
                return control.eventName([state](auto const&, auto const& args) { \
                    QueueUIEvent(state, #eventName, args); \
                }); \
            } \
            auto control = ctrl->owned ? ctrl->owned : ctrl->control.get(); \
            return control.eventName([state](auto const&, auto const& args) { \
                QueueUIEvent(state, #eventName, args); \
            }); \
        }); \
        ctrl->revokers.emplace_back([ctrl, reference, token, state]() { \
            { \
                std::lock_guard<std::mutex> stateLock(state->mutex); \
                state->active = false; \
            } \
            UNREGISTER_EVENT_HANDLER(UISetSync([ctrl, reference, token]() { \
                if (reference) { \
                    auto control = reference->get().try_as<ControlType>(); \
                    if (control) control.eventName(token); \
                } else { \
                    auto control = ctrl->owned ? ctrl->owned : ctrl->control.get(); \
                    if (control) control.eventName(token); \
                } \
            })); \
        }); \
    } while (false)

#define REGISTER_EVENT(eventName) REGISTER_EVENT_AS(eventName, std::remove_cvref_t<decltype(ctrl->owned)>)

#define REGISTER_KEY_DOWN_EVENT_AS(ControlType) \
    do { \
        auto state = ctrl->eventState; \
        auto reference = ctrl->existing; \
        auto token = UIGetSync<winrt::event_token>([ctrl, reference, state]() { \
            if (reference) { \
                auto control = reference->get().try_as<ControlType>(); \
                if (!control) \
                    throw std::runtime_error("Control has been destroyed"); \
                return control.KeyDown([state](auto const&, auto const& args) { \
                    QueueUIEvent(state, "KeyDown", args, WinKeyName(args.Key())); \
                }); \
            } \
            auto control = ctrl->owned ? ctrl->owned : ctrl->control.get(); \
            return control.KeyDown([state](auto const&, auto const& args) { \
                QueueUIEvent(state, "KeyDown", args, WinKeyName(args.Key())); \
            }); \
        }); \
        ctrl->revokers.emplace_back([ctrl, reference, token, state]() { \
            { \
                std::lock_guard<std::mutex> stateLock(state->mutex); \
                state->active = false; \
            } \
            UNREGISTER_EVENT_HANDLER(UISetSync([ctrl, reference, token]() { \
                if (reference) { \
                    auto control = reference->get().try_as<ControlType>(); \
                    if (control) control.KeyDown(token); \
                } else { \
                    auto control = ctrl->owned ? ctrl->owned : ctrl->control.get(); \
                    if (control) control.KeyDown(token); \
                } \
            })); \
        }); \
    } while (false)

#define REGISTER_KEY_DOWN_EVENT() REGISTER_KEY_DOWN_EVENT_AS(std::remove_cvref_t<decltype(ctrl->owned)>)

#define REGISTER_CHECKED_EVENTS_AS(ControlType) \
    do { \
        REGISTER_EVENT_AS(Checked, ControlType); \
        REGISTER_EVENT_AS(Unchecked, ControlType); \
    } while (false)

#define REGISTER_THREESTATE_EVENTS_AS(ControlType) \
    do { \
        REGISTER_CHECKED_EVENTS_AS(ControlType); \
        REGISTER_EVENT_AS(Indeterminate, ControlType); \
    } while (false)

#define REGISTER_CHECKED_EVENTS() REGISTER_CHECKED_EVENTS_AS(std::remove_cvref_t<decltype(ctrl->owned)>)
#define REGISTER_THREESTATE_EVENTS() REGISTER_THREESTATE_EVENTS_AS(std::remove_cvref_t<decltype(ctrl->owned)>)
