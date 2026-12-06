#pragma once

#include "pch.h"
#include <luart.h>
#include <functional>

void PushUIObject(lua_State* L, winrt::Windows::Foundation::IInspectable const& object);
void PushUIObject(lua_State* L, std::function<winrt::Windows::Foundation::IInspectable()> resolver);
