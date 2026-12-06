#include "pch.h"
#include "MediaPlayerElement.hpp"

#include <chrono>
#include <string>
#include <unordered_map>
#include <winrt/Microsoft.UI.Input.h>
#include <winrt/Microsoft.UI.Xaml.Input.h>
#include <winrt/Windows.Media.Core.h>
#include <winrt/Windows.Media.Playback.h>

using namespace winrt;
using namespace Microsoft::UI::Xaml::Controls;
using namespace Windows::Foundation;
using namespace Windows::Media::Core;
using namespace Windows::Media::Playback;

luart_type TMediaPlayerElement;

static Uri UriFromLua(lua_State* L, int index) {
    auto text = lua_towstring(L, index);
    std::wstring value(text);
    free(text);
    for (auto& ch : value)
        if (ch == L'\\')
            ch = L'/';
    if (value.find(L"://") == std::wstring::npos)
        value = L"file:///" + value;
    return Uri(hstring(value));
}

struct MediaEventTokens {
    std::mutex mutex;
    winrt::event_token opened{};
    winrt::event_token ended{};
    winrt::event_token failed{};
    winrt::Windows::Foundation::IInspectable doubleTapped{ nullptr };
};

static std::mutex g_mediaRegistryMutex;
static std::vector<std::shared_ptr<winrt::agile_ref<MediaPlayerElement>>> g_mediaRegistry;

static void RegisterMediaPlayer(MediaPlayerElement const& element) {
    std::lock_guard<std::mutex> lock(g_mediaRegistryMutex);
    g_mediaRegistry.emplace_back(std::make_shared<winrt::agile_ref<MediaPlayerElement>>(winrt::make_agile(element)));
}

void ShutdownMediaPlayers() {
    std::vector<std::shared_ptr<winrt::agile_ref<MediaPlayerElement>>> elements;
    {
        std::lock_guard<std::mutex> lock(g_mediaRegistryMutex);
        elements.swap(g_mediaRegistry);
    }
    for (auto& ref : elements) {
        try {
            auto element = ref->get();
            if (!element)
                continue;
            element.Source(nullptr);
            auto player = element.MediaPlayer();
            if (player)
                player.Close();
        } catch (...) {
        }
    }
}

struct AutoHideState {
    bool enabled = true;
    bool installed = false;
    bool shown = false;
    winrt::Microsoft::UI::Dispatching::DispatcherQueueTimer timer{ nullptr };
    winrt::Windows::Foundation::IInspectable pointerPressed{ nullptr };
    winrt::Microsoft::UI::Xaml::UIElement rootContent{ nullptr };
    winrt::weak_ref<MediaPlayerElement> element{ nullptr };
};

static std::mutex g_autoHideMutex;
static std::unordered_map<uint64_t, std::shared_ptr<AutoHideState>> g_autoHide;

static constexpr auto AutoHideDelay = std::chrono::seconds(3);

static uint64_t MediaKey(MediaPlayerElement const& element) {
    return reinterpret_cast<uint64_t>(winrt::get_abi(element));
}

static std::shared_ptr<AutoHideState> AutoHideFor(MediaPlayerElement const& element, bool create) {
    auto key = MediaKey(element);
    std::lock_guard<std::mutex> lock(g_autoHideMutex);
    auto it = g_autoHide.find(key);
    if (it != g_autoHide.end())
        return it->second;
    if (!create)
        return nullptr;
    auto state = std::make_shared<AutoHideState>();
    g_autoHide.emplace(key, state);
    return state;
}

static void HideTransportControls(MediaPlayerElement const& element) {
    try {
        auto controls = element.TransportControls();
        if (controls) {
            controls.Hide();
            controls.IsHitTestVisible(false);
            controls.Visibility(winrt::Microsoft::UI::Xaml::Visibility::Collapsed);
        }
    } catch (...) {
    }
}

static void ShowTransportControls(MediaPlayerElement const& element) {
    try {
        auto controls = element.TransportControls();
        if (controls) {
            controls.Visibility(winrt::Microsoft::UI::Xaml::Visibility::Visible);
            controls.IsHitTestVisible(true);
            controls.Show();
        }
    } catch (...) {
    }
}

static void SetTransportControlsShown(std::shared_ptr<AutoHideState> const& state, MediaPlayerElement const& element, bool shown) {
    if (shown) {
        ShowTransportControls(element);
    } else {
        HideTransportControls(element);
    }
    state->shown = shown;
}

static void RestartAutoHideTimer(std::shared_ptr<AutoHideState> const& state) {
    if (!state->enabled || !state->timer)
        return;
    try {
        state->timer.Stop();
        state->timer.Start();
    } catch (...) {
    }
}

static void ApplyAutoHide(std::shared_ptr<AutoHideState> const& state) {
    auto element = state->element.get();
    if (!element)
        return;
    if (state->timer)
        state->timer.Stop();
    SetTransportControlsShown(state, element, true);
    if (state->enabled)
        RestartAutoHideTimer(state);
}

static void InstallAutoHide(MediaPlayerElement const& element, std::shared_ptr<AutoHideState> const& state) {
    if (state->installed)
        return;
    if (!element.TransportControls())
        return;
    state->installed = true;
    state->element = winrt::make_weak(element);

    auto queue = winrt::Microsoft::UI::Dispatching::DispatcherQueue::GetForCurrentThread();
    if (queue) {
        auto timer = queue.CreateTimer();
        timer.Interval(AutoHideDelay);
        timer.IsRepeating(false);
        timer.Tick([state](auto const&, auto const&) {
            if (!state->enabled)
                return;
            if (auto element = state->element.get())
                SetTransportControlsShown(state, element, false);
        });
        state->timer = timer;
    }

    auto reveal = [state](winrt::Microsoft::UI::Xaml::Input::PointerRoutedEventArgs const& args) {
        if (!state->enabled)
            return;
        auto element = state->element.get();
        if (!element)
            return;
        if (state->shown)
            return;
        auto point = args.GetCurrentPoint(element).Position();
        if (point.X < 0 || point.Y < 0 || point.X > element.ActualWidth() || point.Y > element.ActualHeight())
            return;
        SetTransportControlsShown(state, element, true);
        RestartAutoHideTimer(state);
    };

    auto pressed = winrt::box_value(winrt::Microsoft::UI::Xaml::Input::PointerEventHandler(
        [reveal](auto const&, auto const& args) { reveal(args); }));
    element.AddHandler(winrt::Microsoft::UI::Xaml::UIElement::PointerPressedEvent(), pressed, true);
    state->pointerPressed = pressed;

    try {
        if (auto xamlRoot = element.XamlRoot()) {
            if (auto content = xamlRoot.Content()) {
                content.AddHandler(winrt::Microsoft::UI::Xaml::UIElement::PointerPressedEvent(), pressed, true);
                state->rootContent = content;
            }
        }
    } catch (...) {
    }

    state->shown = true;
    if (state->enabled)
        RestartAutoHideTimer(state);
}


static void UninstallAutoHide(std::shared_ptr<AutoHideState> const& state) {
    if (state->timer) {
        try {
            state->timer.Stop();
        } catch (...) {
        }
        state->timer = nullptr;
    }
    if (auto element = state->element.get()) {
        try {
            if (state->pointerPressed)
                element.RemoveHandler(winrt::Microsoft::UI::Xaml::UIElement::PointerPressedEvent(), state->pointerPressed);
        } catch (...) {
        }
    }
    try {
        if (state->rootContent && state->pointerPressed)
            state->rootContent.RemoveHandler(winrt::Microsoft::UI::Xaml::UIElement::PointerPressedEvent(), state->pointerPressed);
    } catch (...) {
    }
    state->pointerPressed = nullptr;
    state->rootContent = nullptr;
    state->installed = false;
    std::lock_guard<std::mutex> lock(g_autoHideMutex);
    for (auto it = g_autoHide.begin(); it != g_autoHide.end(); ++it) {
        if (it->second == state) {
            g_autoHide.erase(it);
            break;
        }
    }
}

static void MediaPlayerAction(lua_State* L, std::function<void(winrt::Windows::Media::Playback::MediaPlayer const&)> const& action) {
    UISetControl<MediaPlayerElement>(L, 1, TMediaPlayerElement, [action](auto control) {
        auto player = control.MediaPlayer();
        if (!player)
            throw std::runtime_error("Media player is not ready: set Source first");
        action(player);
    });
}

LUA_METHOD(MediaPlayerElement, Play) {
    MediaPlayerAction(L, [](auto player) { player.Play(); });
    return 0;
}

LUA_METHOD(MediaPlayerElement, Pause) {
    MediaPlayerAction(L, [](auto player) { player.Pause(); });
    return 0;
}

LUA_METHOD(MediaPlayerElement, Stop) {
    MediaPlayerAction(L, [](auto player) {
        player.Pause();
        if (auto session = player.PlaybackSession())
            session.Position(winrt::Windows::Foundation::TimeSpan{});
    });
    return 0;
}

static MediaPlayerElement ResolveElement(
    std::shared_ptr<winrt::agile_ref<winrt::Windows::Foundation::IInspectable>> const& reference,
    UIControl<MediaPlayerElement>* ctrl) {
    if (reference) {
        auto object = reference->get();
        return object ? object.try_as<MediaPlayerElement>() : MediaPlayerElement{ nullptr };
    }
    return ctrl->owned ? ctrl->owned : ctrl->control.get();
}

LUA_PROPERTY_GET(MediaPlayerElement, Source) {
    auto uri = UIGetControl<MediaPlayerElement>(L, 1, TMediaPlayerElement, [](auto control) -> hstring {
        auto source = control.Source();
        if (auto media = source.try_as<MediaSource>()) {
            auto value = media.Uri();
            if (value)
                return value.ToString();
        }
        return hstring{};
    });
    if (uri.empty())
        lua_pushnil(L);
    else
        lua_pushwstring(L, uri.c_str());
    return 1;
}

LUA_PROPERTY_SET(MediaPlayerElement, Source) {
    auto uri = UriFromLua(L, 2);
    UISetControl<MediaPlayerElement>(L, 1, TMediaPlayerElement, [uri](auto control) {
        control.Source(MediaSource::CreateFromUri(uri));
    });
    return 0;
}

LUAWINRT_BOOL_GET(MediaPlayerElement, AutoPlay, MediaPlayerElement, AutoPlay)
LUAWINRT_BOOL_SET(MediaPlayerElement, AutoPlay, MediaPlayerElement, AutoPlay)
LUAWINRT_BOOL_GET(MediaPlayerElement, AreTransportControlsEnabled, MediaPlayerElement, AreTransportControlsEnabled)
LUAWINRT_BOOL_SET(MediaPlayerElement, AreTransportControlsEnabled, MediaPlayerElement, AreTransportControlsEnabled)

LUA_PROPERTY_GET(MediaPlayerElement, AutoHide) {
    auto value = UIGetControl<MediaPlayerElement>(L, 1, TMediaPlayerElement, [](auto control) {
        auto state = AutoHideFor(control, false);
        return state ? state->enabled : true;
    });
    lua_pushboolean(L, value);
    return 1;
}

LUA_PROPERTY_SET(MediaPlayerElement, AutoHide) {
    auto value = lua_toboolean(L, 2) != 0;
    UISetControl<MediaPlayerElement>(L, 1, TMediaPlayerElement, [value](auto control) {
        auto state = AutoHideFor(control, true);
        state->enabled = value;
        ApplyAutoHide(state);
    });
    return 0;
}

LUA_CONSTRUCTOR(MediaPlayerElement) {
    try {
        auto value = CreateWidgetControl<MediaPlayerElement>(L);
        auto* ctrl = InitializeWidget(L, value, TMediaPlayerElement);

        auto state = ctrl->eventState;
        auto reference = ctrl->existing;
        auto tokens = std::make_shared<MediaEventTokens>();

        auto attachMedia = [state, tokens](MediaPlayerElement const& element) {
            auto autoHide = AutoHideFor(element, true);
            InstallAutoHide(element, autoHide);
            {
                std::lock_guard<std::mutex> lock(tokens->mutex);
                if (!tokens->doubleTapped) {
                    auto handler = winrt::box_value(winrt::Microsoft::UI::Xaml::Input::DoubleTappedEventHandler(
                        [state](auto const&, auto const&) {
                            QueueUIEvent(state, "DoubleTapped", winrt::Windows::Foundation::IInspectable{ nullptr });
                        }));
                    element.AddHandler(winrt::Microsoft::UI::Xaml::UIElement::DoubleTappedEvent(), handler, true);
                    tokens->doubleTapped = handler;
                }
            }
            auto player = element.MediaPlayer();
            if (!player)
                return;
            std::lock_guard<std::mutex> lock(tokens->mutex);
            if (tokens->opened || tokens->ended || tokens->failed)
                return;
            RegisterMediaPlayer(element);
            tokens->opened = player.MediaOpened([state](auto const&, auto const& args) { QueueUIEvent(state, "MediaOpened", args); });
            tokens->ended = player.MediaEnded([state](auto const&, auto const& args) { QueueUIEvent(state, "MediaEnded", args); });
            tokens->failed = player.MediaFailed([state](auto const&, auto const& args) { QueueUIEvent(state, "MediaFailed", args); });
        };

        auto loadedToken = UIGetSync<winrt::event_token>([ctrl, reference, tokens, attachMedia]() {
            auto element = ResolveElement(reference, ctrl);
            if (!element)
                throw std::runtime_error("Control has been destroyed");
            if (element.IsLoaded())
                attachMedia(element);
            return element.Loaded([attachMedia](auto const& sender, auto const&) {
                auto element = sender.try_as<MediaPlayerElement>();
                if (element)
                    attachMedia(element);
            });
        });

        ctrl->revokers.emplace_back([ctrl, reference, loadedToken, state, tokens]() {
            {
                std::lock_guard<std::mutex> stateLock(state->mutex);
                state->active = false;
            }
            UISetSync([ctrl, reference, loadedToken, tokens]() {
                auto element = ResolveElement(reference, ctrl);
                if (element) {
                    element.Loaded(loadedToken);
                    if (auto autoHide = AutoHideFor(element, false))
                        UninstallAutoHide(autoHide);
                }
                std::lock_guard<std::mutex> lock(tokens->mutex);
                if (tokens->doubleTapped) {
                    try {
                        if (element)
                            element.RemoveHandler(winrt::Microsoft::UI::Xaml::UIElement::DoubleTappedEvent(), tokens->doubleTapped);
                    } catch (...) {
                    }
                    tokens->doubleTapped = nullptr;
                }
                if (element) {
                    auto player = element.MediaPlayer();
                    if (player) {
                        if (tokens->opened) player.MediaOpened(tokens->opened);
                        if (tokens->ended) player.MediaEnded(tokens->ended);
                        if (tokens->failed) player.MediaFailed(tokens->failed);
                    }
                }
                tokens->opened = tokens->ended = tokens->failed = winrt::event_token{};
            });
        });
    } catch (const std::exception& e) {
        RaiseWinRTError(L, e.what());
    } catch (...) {
        RaiseWinRTError(L, "MediaPlayerElement construction failed");
    }
    return 1;
}

OBJECT_MEMBERS(MediaPlayerElement)
    READWRITE_PROPERTY(MediaPlayerElement, Source)
    READWRITE_PROPERTY(MediaPlayerElement, AutoPlay)
    READWRITE_PROPERTY(MediaPlayerElement, AreTransportControlsEnabled)
    READWRITE_PROPERTY(MediaPlayerElement, AutoHide)
    METHOD(MediaPlayerElement, Play)
    METHOD(MediaPlayerElement, Pause)
    METHOD(MediaPlayerElement, Stop)
END

OBJECT_METAFIELDS(MediaPlayerElement)
    {"__metaindex", Widget___metaindex},
    {"__metanewindex", Widget___metanewindex},
    {"__gc", Widget___gc},
END
