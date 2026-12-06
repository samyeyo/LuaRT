#pragma once

#include "Widget.hpp"

extern luart_type TWebView2;
LUA_CONSTRUCTOR(WebView2);
LUA_PROPERTY_GET(WebView2, Source);
LUA_PROPERTY_SET(WebView2, Source);
LUA_PROPERTY_GET(WebView2, CanGoBack);
LUA_PROPERTY_GET(WebView2, CanGoForward);
LUA_METHOD(WebView2, NavigateToString);
LUA_METHOD(WebView2, EnsureCoreWebView2);
LUA_METHOD(WebView2, ExecuteScriptAsync);
LUA_METHOD(WebView2, GoBack);
LUA_METHOD(WebView2, GoForward);
LUA_METHOD(WebView2, Reload);
extern const luaL_Reg WebView2_methods[];
extern const luaL_Reg WebView2_metafields[];
