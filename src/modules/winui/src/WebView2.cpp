#include "pch.h"
#include "WebView2.hpp"
#include <winrt/Microsoft.Web.WebView2.Core.h>

using namespace winrt;
using namespace Microsoft::UI::Xaml::Controls;
using namespace Windows::Foundation;
using namespace Microsoft::Web::WebView2::Core;

luart_type TWebView2;

static std::wstring GetWebView2UserDataFolder() {
    wchar_t buffer[MAX_PATH];
    auto length = GetEnvironmentVariableW(L"LOCALAPPDATA", buffer, MAX_PATH);
    if (length == 0 || length >= MAX_PATH)
        return L"";
    std::wstring folder(buffer);
    folder += L"\\winui\\WebView2";
    return folder;
}

LUA_PROPERTY_GET(WebView2, Source) {
    auto value = UIGetControl<WebView2>(L, 1, TWebView2, [](auto control) {
        return control.Source();
    });
    if (value) {
        auto text = value.ToString();
        lua_pushwstring(L, text.c_str());
    } else {
        lua_pushnil(L);
    }
    return 1;
}

LUA_PROPERTY_SET(WebView2, Source) {
    if (lua_isnil(L, 2)) {
        UISetControl<WebView2>(L, 1, TWebView2, [](auto control) {
            control.Source(nullptr);
        });
    } else {
        auto text = lua_towstring(L, 2);
        auto uri = Uri(hstring(text));
        free(text);
        UISetControl<WebView2>(L, 1, TWebView2, [uri](auto control) {
            control.Source(uri);
        });
    }
    return 0;
}

LUA_PROPERTY_GET(WebView2, CanGoBack) {
    auto value = UIGetControl<WebView2>(L, 1, TWebView2, [](auto control) {
        return control.CanGoBack();
    });
    lua_pushboolean(L, value);
    return 1;
}

LUA_PROPERTY_GET(WebView2, CanGoForward) {
    auto value = UIGetControl<WebView2>(L, 1, TWebView2, [](auto control) {
        return control.CanGoForward();
    });
    lua_pushboolean(L, value);
    return 1;
}

LUA_METHOD(WebView2, NavigateToString) {
    auto text = lua_towstring(L, 2);
    auto html = hstring(text);
    free(text);
    UISetControl<WebView2>(L, 1, TWebView2, [html](auto control) {
        control.NavigateToString(html);
    });
    return 0;
}

LUA_METHOD(WebView2, EnsureCoreWebView2) {
    auto userDataFolder = GetWebView2UserDataFolder();
    try {
        auto environmentOperation = UIGetSync<IAsyncOperation<CoreWebView2Environment>>([userDataFolder]() {
            CoreWebView2EnvironmentOptions options;
            return CoreWebView2Environment::CreateWithOptionsAsync(L"", hstring(userDataFolder), options);
        });
        auto environment = environmentOperation.get();

        auto action = UIGetControl<WebView2>(L, 1, TWebView2, [environment](auto control) {
            return control.EnsureCoreWebView2Async(environment);
        });
        action.get();
    } catch (const winrt::hresult_error& e) {
        lua_pushfstring(L, "WebView2 initialization failed (0x%08X)", static_cast<unsigned>(e.code().value));
        lua_error(L);
    } catch (...) {
        RaiseWinRTError(L, "WebView2 initialization failed");
    }
    return 0;
}

LUA_METHOD(WebView2, ExecuteScriptAsync) {
    auto text = lua_towstring(L, 2);
    auto js = hstring(text);
    free(text);
    auto operation = UIGetControl<WebView2>(L, 1, TWebView2, [js](auto control) {
        return control.ExecuteScriptAsync(js);
    });
    lua_pushAsyncOperation<hstring>(L, operation, [](lua_State* L, hstring result) {
        lua_pushwstring(L, result.c_str());
        return 1;
    });
    return 1;
}

LUA_METHOD(WebView2, GoBack) {
    UISetControl<WebView2>(L, 1, TWebView2, [](auto control) {
        control.GoBack();
    });
    return 0;
}

LUA_METHOD(WebView2, GoForward) {
    UISetControl<WebView2>(L, 1, TWebView2, [](auto control) {
        control.GoForward();
    });
    return 0;
}

LUA_METHOD(WebView2, Reload) {
    UISetControl<WebView2>(L, 1, TWebView2, [](auto control) {
        control.Reload();
    });
    return 0;
}

LUA_CONSTRUCTOR(WebView2) {
    auto value = CreateWidgetControl<WebView2>(L);
    auto* ctrl = InitializeWidget(L, value, TWebView2);
    REGISTER_EVENT(NavigationStarting);
    REGISTER_EVENT(NavigationCompleted);
    REGISTER_EVENT(CoreWebView2Initialized);
    return 1;
}

OBJECT_MEMBERS(WebView2)
    READWRITE_PROPERTY(WebView2, Source)
    READONLY_PROPERTY(WebView2, CanGoBack)
    READONLY_PROPERTY(WebView2, CanGoForward)
    METHOD(WebView2, NavigateToString)
    METHOD(WebView2, EnsureCoreWebView2)
    METHOD(WebView2, ExecuteScriptAsync)
    METHOD(WebView2, GoBack)
    METHOD(WebView2, GoForward)
    METHOD(WebView2, Reload)
END

OBJECT_METAFIELDS(WebView2)
    {"__metaindex", Widget___metaindex},
    {"__metanewindex", Widget___metanewindex},
    {"__gc", Widget___gc},
END
