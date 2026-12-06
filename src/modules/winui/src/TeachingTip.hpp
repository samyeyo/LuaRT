#pragma once

#include "Widget.hpp"

extern luart_type TTeachingTip;
LUA_CONSTRUCTOR(TeachingTip);
LUA_PROPERTY_GET(TeachingTip, Title);
LUA_PROPERTY_SET(TeachingTip, Title);
LUA_PROPERTY_GET(TeachingTip, Subtitle);
LUA_PROPERTY_SET(TeachingTip, Subtitle);
LUA_PROPERTY_GET(TeachingTip, IsOpen);
LUA_PROPERTY_SET(TeachingTip, IsOpen);
LUA_PROPERTY_GET(TeachingTip, IsLightDismissEnabled);
LUA_PROPERTY_SET(TeachingTip, IsLightDismissEnabled);
LUA_PROPERTY_GET(TeachingTip, CloseButtonContent);
LUA_PROPERTY_SET(TeachingTip, CloseButtonContent);
LUA_PROPERTY_GET(TeachingTip, ActionButtonContent);
LUA_PROPERTY_SET(TeachingTip, ActionButtonContent);
LUA_PROPERTY_SET(TeachingTip, Target);
extern const luaL_Reg TeachingTip_methods[];
extern const luaL_Reg TeachingTip_metafields[];
