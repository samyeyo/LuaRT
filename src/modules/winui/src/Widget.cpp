#include "pch.h"
#include "Widget.hpp"
#include "LuaWinRT.h"
#include "ObjectFactory.hpp"
#include <unordered_map>
#include <functional>

using namespace winrt;
using namespace Microsoft::UI::Xaml;
using namespace Microsoft::UI::Xaml::Markup;
using namespace Microsoft::UI::Xaml::Controls;
using namespace Microsoft::UI::Xaml::Controls::Primitives;
using namespace Windows::Foundation;
using namespace Windows::Foundation::Collections;
using namespace Windows::UI::Xaml::Interop;

luart_type TWidget;

static bool IsVisibilityName(hstring const& name) {
    return name == L"Visibility" || name == L"Microsoft.UI.Xaml.Visibility";
}

struct FrameworkElementProperty {
    DependencyProperty property;
    std::function<IInspectable(lua_State*, int)> box;
    std::function<int(lua_State*, IInspectable const&)> toLua;
};

static IInspectable BoxLuaNumber(lua_State* L, int index) {
    return box_value(static_cast<double>(luaL_checknumber(L, index)));
}

static IInspectable BoxLuaString(lua_State* L, int index) {
    auto text = lua_towstring(L, index);
    auto value = box_value(hstring(text));
    free(text);
    return value;
}

static IInspectable BoxLuaBool(lua_State* L, int index) {
    return box_value(lua_toboolean(L, index) != 0);
}

static double LuaTableField(lua_State* L, int index, const char* key, double fallback) {
    lua_getfield(L, index, key);
    double result = lua_isnumber(L, -1) ? lua_tonumber(L, -1) : fallback;
    lua_pop(L, 1);
    return result;
}

static Thickness LuaToThickness(lua_State* L, int index) {
    if (lua_type(L, index) == LUA_TNUMBER) {
        auto all = static_cast<double>(luaL_checknumber(L, index));
        return Thickness{ all, all, all, all };
    }
    luaL_checktype(L, index, LUA_TTABLE);
    return Thickness{
        LuaTableField(L, index, "left", 0),
        LuaTableField(L, index, "top", 0),
        LuaTableField(L, index, "right", 0),
        LuaTableField(L, index, "bottom", 0)
    };
}

static IInspectable BoxLuaThickness(lua_State* L, int index) {
    return box_value(LuaToThickness(L, index));
}

static int ThicknessToLua(lua_State* L, IInspectable const& value) {
    auto ref = value.try_as<IReference<Thickness>>();
    if (!ref) {
        lua_pushnil(L);
        return 1;
    }
    auto t = ref.Value();
    lua_newtable(L);
    lua_pushnumber(L, t.Left);   lua_setfield(L, -2, "left");
    lua_pushnumber(L, t.Top);    lua_setfield(L, -2, "top");
    lua_pushnumber(L, t.Right);  lua_setfield(L, -2, "right");
    lua_pushnumber(L, t.Bottom); lua_setfield(L, -2, "bottom");
    return 1;
}

static CornerRadius LuaToCornerRadius(lua_State* L, int index) {
    if (lua_type(L, index) == LUA_TNUMBER) {
        auto all = static_cast<double>(luaL_checknumber(L, index));
        return CornerRadius{ all, all, all, all };
    }
    luaL_checktype(L, index, LUA_TTABLE);
    return CornerRadius{
        LuaTableField(L, index, "topLeft", 0),
        LuaTableField(L, index, "topRight", 0),
        LuaTableField(L, index, "bottomRight", 0),
        LuaTableField(L, index, "bottomLeft", 0)
    };
}

static IInspectable BoxLuaCornerRadius(lua_State* L, int index) {
    return box_value(LuaToCornerRadius(L, index));
}

static int CornerRadiusToLua(lua_State* L, IInspectable const& value) {
    auto ref = value.try_as<IReference<CornerRadius>>();
    if (!ref) {
        lua_pushnil(L);
        return 1;
    }
    auto c = ref.Value();
    lua_newtable(L);
    lua_pushnumber(L, c.TopLeft);     lua_setfield(L, -2, "topLeft");
    lua_pushnumber(L, c.TopRight);    lua_setfield(L, -2, "topRight");
    lua_pushnumber(L, c.BottomRight); lua_setfield(L, -2, "bottomRight");
    lua_pushnumber(L, c.BottomLeft);  lua_setfield(L, -2, "bottomLeft");
    return 1;
}

static const std::unordered_map<std::wstring, FrameworkElementProperty>& FrameworkElementProperties() {
    static const std::unordered_map<std::wstring, FrameworkElementProperty> table = {
        { L"Width",     { FrameworkElement::WidthProperty(),     BoxLuaNumber, InspectableToLua } },
        { L"Height",    { FrameworkElement::HeightProperty(),    BoxLuaNumber, InspectableToLua } },
        { L"MinWidth",  { FrameworkElement::MinWidthProperty(),  BoxLuaNumber, InspectableToLua } },
        { L"MaxWidth",  { FrameworkElement::MaxWidthProperty(),  BoxLuaNumber, InspectableToLua } },
        { L"MinHeight", { FrameworkElement::MinHeightProperty(), BoxLuaNumber, InspectableToLua } },
        { L"MaxHeight", { FrameworkElement::MaxHeightProperty(), BoxLuaNumber, InspectableToLua } },
        { L"Opacity",   { UIElement::OpacityProperty(),          BoxLuaNumber, InspectableToLua } },
        { L"Tag",       { FrameworkElement::TagProperty(),       [](lua_State* L, int index) { return LuaToInspectable(L, index); }, InspectableToLua } },
        { L"ToolTip",   { Microsoft::UI::Xaml::Controls::ToolTipService::ToolTipProperty(), [](lua_State* L, int index) { return LuaToInspectable(L, index); }, InspectableToLua } },
        { L"Margin",         { FrameworkElement::MarginProperty(),                                    BoxLuaThickness,    ThicknessToLua } },
        { L"Padding",        { Microsoft::UI::Xaml::Controls::Control::PaddingProperty(),              BoxLuaThickness,    ThicknessToLua } },
        { L"BorderThickness",{ Microsoft::UI::Xaml::Controls::Control::BorderThicknessProperty(),      BoxLuaThickness,    ThicknessToLua } },
        { L"CornerRadius",   { Microsoft::UI::Xaml::Controls::Control::CornerRadiusProperty(),         BoxLuaCornerRadius, CornerRadiusToLua } },
    };
    return table;
}

static const std::unordered_map<std::wstring, FrameworkElementProperty>& ControlProperties() {
    static const std::unordered_map<std::wstring, FrameworkElementProperty> table = {
        { L"Microsoft.UI.Xaml.Controls.TextBox.Text",                     { TextBox::TextProperty(),                     BoxLuaString, InspectableToLua } },
        { L"Microsoft.UI.Xaml.Controls.TextBox.PlaceholderText",          { TextBox::PlaceholderTextProperty(),          BoxLuaString, InspectableToLua } },
        { L"Microsoft.UI.Xaml.Controls.TextBox.IsReadOnly",               { TextBox::IsReadOnlyProperty(),               BoxLuaBool,   InspectableToLua } },
        { L"Microsoft.UI.Xaml.Controls.TextBox.AcceptsReturn",            { TextBox::AcceptsReturnProperty(),            BoxLuaBool,   InspectableToLua } },
        { L"Microsoft.UI.Xaml.Controls.PasswordBox.Password",             { PasswordBox::PasswordProperty(),             BoxLuaString, InspectableToLua } },
        { L"Microsoft.UI.Xaml.Controls.PasswordBox.PlaceholderText",      { PasswordBox::PlaceholderTextProperty(),      BoxLuaString, InspectableToLua } },
        { L"Microsoft.UI.Xaml.Controls.AutoSuggestBox.Text",              { AutoSuggestBox::TextProperty(),              BoxLuaString, InspectableToLua } },
        { L"Microsoft.UI.Xaml.Controls.AutoSuggestBox.PlaceholderText",   { AutoSuggestBox::PlaceholderTextProperty(),   BoxLuaString, InspectableToLua } },
        { L"Microsoft.UI.Xaml.Controls.MenuFlyoutItem.Text",              { MenuFlyoutItem::TextProperty(),              BoxLuaString, InspectableToLua } },
        { L"Microsoft.UI.Xaml.Controls.RadioButton.GroupName",            { RadioButton::GroupNameProperty(),            BoxLuaString, InspectableToLua } },
        { L"Microsoft.UI.Xaml.Controls.CheckBox.IsThreeState",            { ToggleButton::IsThreeStateProperty(),        BoxLuaBool,   InspectableToLua } },
        { L"Microsoft.UI.Xaml.Controls.Primitives.ToggleButton.IsThreeState", { ToggleButton::IsThreeStateProperty(),    BoxLuaBool,   InspectableToLua } },
        { L"Microsoft.UI.Xaml.Controls.ToggleSwitch.IsOn",                { ToggleSwitch::IsOnProperty(),                BoxLuaBool,   InspectableToLua } },
        { L"Microsoft.UI.Xaml.Controls.RichTextBlock.IsTextSelectionEnabled", { RichTextBlock::IsTextSelectionEnabledProperty(), BoxLuaBool, InspectableToLua } },
        { L"Microsoft.UI.Xaml.Controls.ProgressBar.Minimum",              { RangeBase::MinimumProperty(),                BoxLuaNumber, InspectableToLua } },
        { L"Microsoft.UI.Xaml.Controls.ProgressBar.Maximum",              { RangeBase::MaximumProperty(),                BoxLuaNumber, InspectableToLua } },
        { L"Microsoft.UI.Xaml.Controls.ProgressBar.Value",                { RangeBase::ValueProperty(),                  BoxLuaNumber, InspectableToLua } },
    };
    return table;
}

static FrameworkElementProperty const* FindDependencyPropertyEntry(IInspectable const& object, hstring const& name) {
    auto className = get_class_name(object);
    auto key = std::wstring(className.c_str()) + L"." + name.c_str();
    if (auto it = ControlProperties().find(key); it != ControlProperties().end())
        return &it->second;
    if (auto it = FrameworkElementProperties().find(name.c_str()); it != FrameworkElementProperties().end())
        return &it->second;
    return nullptr;
}

int InspectableToLua(lua_State* L, IInspectable const& value) {
    if (!value) {
        lua_pushnil(L);
        return 1;
    }

    if (auto visibility = value.try_as<IReference<Visibility>>()) {
        lua_pushboolean(L, visibility.Value() == Visibility::Visible);
        return 1;
    }

    if (auto property = value.try_as<IPropertyValue>()) {
        switch (property.Type()) {
        case PropertyType::String:
            lua_pushwstring(L, property.GetString().c_str());
            return 1;
        case PropertyType::Int32:
            lua_pushinteger(L, property.GetInt32());
            return 1;
        case PropertyType::Double:
            lua_pushnumber(L, property.GetDouble());
            return 1;
        case PropertyType::Boolean:
            lua_pushboolean(L, property.GetBoolean());
            return 1;
        default:
            break;
        }
    }

    if (value.try_as<FrameworkElement>()) {
        PushUIObject(L, value);
        return 1;
    }
    if (auto reference = value.try_as<IReference<bool>>()) {
        lua_pushboolean(L, reference.Value());
        return 1;
    }

    lua_pushnil(L);
    return 1;
}

int Widget_getContent(lua_State* L) {
    auto value = UIGetInspectable(L, 1, [](auto object) -> IInspectable {
        auto control = object.try_as<Microsoft::UI::Xaml::Controls::ContentControl>();
        if (!control)
            throw std::runtime_error("Control does not expose Content");
        return control.Content();
    });
    return InspectableToLua(L, value);
}

int Widget_setContent(lua_State* L) {
    auto value = LuaToInspectable(L, 2);
    UISetInspectable(L, 1, [value](auto object) {
        auto control = object.try_as<Microsoft::UI::Xaml::Controls::ContentControl>();
        if (!control)
            throw std::runtime_error("Control does not expose Content");
        control.Content(value);
    });
    return 0;
}

int Widget_getIsChecked(lua_State* L) {
    auto value = UIGetInspectable(L, 1, [](auto object) -> IReference<bool> {
        auto control = object.try_as<Microsoft::UI::Xaml::Controls::Primitives::ToggleButton>();
        if (!control)
            throw std::runtime_error("Control does not expose IsChecked");
        return control.IsChecked();
    });
    if (value)
        lua_pushboolean(L, value.Value());
    else
        lua_pushnil(L);
    return 1;
}

int Widget_setIsChecked(lua_State* L) {
    if (lua_isnil(L, 2)) {
        UISetInspectable(L, 1, [](auto object) {
            auto control = object.try_as<Microsoft::UI::Xaml::Controls::Primitives::ToggleButton>();
            if (!control)
                throw std::runtime_error("Control does not expose IsChecked");
            control.IsChecked(nullptr);
        });
    } else {
        auto checked = lua_toboolean(L, 2) != 0;
        UISetInspectable(L, 1, [checked](auto object) {
            auto control = object.try_as<Microsoft::UI::Xaml::Controls::Primitives::ToggleButton>();
            if (!control)
                throw std::runtime_error("Control does not expose IsChecked");
            control.IsChecked(box_value(checked).as<IReference<bool>>());
        });
    }
    return 0;
}

IInspectable LuaToInspectable(lua_State* L, int index) {
    switch (lua_type(L, index)) {
    case LUA_TSTRING: {
        auto text = lua_towstring(L, index);
        auto value = box_value(hstring(text));
        free(text);
        return value;
    }
    case LUA_TNUMBER:
        if (lua_isinteger(L, index))
            return box_value(static_cast<int32_t>(lua_tointeger(L, index)));
        return box_value(static_cast<double>(lua_tonumber(L, index)));
    case LUA_TBOOLEAN:
        return box_value(lua_toboolean(L, index) != 0);
    case LUA_TNIL:
        return nullptr;
    case LUA_TTABLE:
        return GetInspectableControl(L, index);
    default:
        if (lua_islightuserdata(L, index)) {
            IInspectable value;
            copy_from_abi(value, lua_touserdata(L, index));
            return value;
        }
        luaL_typeerror(L, index, "string, number, boolean, lightuserdata, or nil");
    }
    return nullptr;
}

static IXamlMember FindMember(IInspectable const& object, hstring const& name) {
    auto typeName = get_class_name(object);
    auto metadata = Application::Current().try_as<IXamlMetadataProvider>();
    if (!metadata)
        return nullptr;

    auto type = metadata.GetXamlType(typeName);
    while (type) {
        if (auto member = type.GetMember(name))
            return member;
        type = type.BaseType();
    }
    return nullptr;
}

static hstring ResolvePropertyName(hstring const& name) {
    return name == L"Visible" ? hstring(L"Visibility") : name;
}

LUA_METHOD(Widget, __metaindex) {
    auto requestedName = to_hstring(luaL_checkstring(L, 2));
    auto name = ResolvePropertyName(requestedName);
    auto value = UIGetInspectable(L, 1, [name](auto object) -> IInspectable {
        if (name == L"Visibility") {
            if (auto element = object.try_as<FrameworkElement>())
                return box_value(element.Visibility());
        }
        if (auto entry = FindDependencyPropertyEntry(object, name)) {
            if (auto element = object.try_as<DependencyObject>())
                return element.GetValue(entry->property);
        }
        auto member = FindMember(object, name);
        if (!member)
            throw std::runtime_error(("Unknown WinUI property '" + to_string(name) + "'").c_str());
        return member.GetValue(object);
    });
    if (!value)
        luaL_error(L, "Unknown WinUI property '%s'", to_string(requestedName).c_str());
    return InspectableToLua(L, value);
}
static IInspectable LuaToMemberValue(lua_State* L, int index, hstring const& typeName) {
    if (lua_type(L, index) == LUA_TNUMBER) {
        if (typeName == L"Double" || typeName == L"double")
            return box_value(static_cast<double>(lua_tonumber(L, index)));
        if (typeName == L"Single" || typeName == L"float")
            return box_value(static_cast<float>(lua_tonumber(L, index)));
        if (typeName == L"Int32" || typeName == L"int")
            return box_value(static_cast<int32_t>(lua_tointeger(L, index)));
        if (typeName == L"UInt32" || typeName == L"uint")
            return box_value(static_cast<uint32_t>(luaL_checkinteger(L, index)));
        if (typeName == L"Int64" || typeName == L"long")
            return box_value(static_cast<int64_t>(luaL_checkinteger(L, index)));
    }
    if (lua_type(L, index) == LUA_TBOOLEAN && (typeName == L"Boolean" || typeName == L"bool"))
        return box_value(lua_toboolean(L, index) != 0);
    if (lua_type(L, index) == LUA_TBOOLEAN && IsVisibilityName(typeName))
        return box_value(lua_toboolean(L, index) ? Visibility::Visible : Visibility::Collapsed);
    if (lua_type(L, index) == LUA_TSTRING && (typeName == L"String" || typeName == L"string")) {
        auto text = lua_towstring(L, index);
        auto value = box_value(hstring(text));
        free(text);
        return value;
    }
    return LuaToInspectable(L, index);
}

LUA_METHOD(Widget, __metanewindex) {
    const char* fieldName = luaL_checkstring(L, 2);
    if (lua_isfunction(L, 3)) {
        lua_pushvalue(L, 2);
        lua_pushvalue(L, 3);
        lua_rawset(L, 1);
        return 0;
    }

    auto requestedName = to_hstring(fieldName);
    auto name = ResolvePropertyName(requestedName);
    if (name == L"Visibility") {
        auto value = lua_toboolean(L, 3) != 0;
        UISetInspectable(L, 1, [value](auto object) {
            auto element = object.try_as<FrameworkElement>();
            if (!element)
                throw std::runtime_error("Unknown WinUI property");
            element.Visibility(value ? Visibility::Visible : Visibility::Collapsed);
        });
        return 0;
    }

    auto dpEntry = UIGetInspectable(L, 1, [name](auto object) -> FrameworkElementProperty const* {
        return FindDependencyPropertyEntry(object, name);
    });
    if (dpEntry) {
        auto boxed = dpEntry->box(L, 3);
        UISetInspectable(L, 1, [dp = dpEntry->property, boxed](auto object) {
            auto element = object.try_as<DependencyObject>();
            if (!element)
                throw std::runtime_error("Unknown WinUI property");
            element.SetValue(dp, boxed);
        });
        return 0;
    }

    auto memberTypeName = UIGetInspectable(L, 1, [name](auto object) -> hstring {
        auto member = FindMember(object, name);
        if (!member)
            throw std::runtime_error(("Unknown WinUI property '" + to_string(name) + "'").c_str());
        if (member.IsReadOnly())
            throw std::runtime_error("WinUI property is read-only");
        return member.Type().FullName();
    });
    auto value = LuaToMemberValue(L, 3, memberTypeName);
    UISetInspectable(L, 1, [name, value](auto object) {
        auto member = FindMember(object, name);
        if (!member)
            throw std::runtime_error(("Unknown WinUI property '" + to_string(name) + "'").c_str());
        if (member.IsReadOnly())
            throw std::runtime_error("WinUI property is read-only");
        member.SetValue(object, value);
    });
    return 0;
}

LUA_CONSTRUCTOR(Widget) {
    auto value = CreateWidgetControl<FrameworkElement>(L);
    InitializeWidget(L, value, TWidget);
    return 1;
}

LUA_METHOD(Widget, __gc) {
    auto* wrapper = reinterpret_cast<UIControlBase*>(lua_tocinstance(L, 1, NULL));
    if (wrapper) {
        {
            std::lock_guard<std::mutex> lock(wrapper->eventState->mutex);
            wrapper->eventState->active = false;
        }
        wrapper->revokers.clear();
        {
            std::lock_guard<std::mutex> lock(wrapper->eventState->mutex);
            wrapper->eventState->ref = LUA_NOREF;
        }
        if (wrapper->ref != LUA_NOREF) {
            luaL_unref(L, LUA_REGISTRYINDEX, wrapper->ref);
            wrapper->ref = LUA_NOREF;
        }
        if (wrapper->destroy) {
            auto destroy = wrapper->destroy;
            wrapper->destroy = nullptr;
            destroy(wrapper);
        }
    }
    return 0;
}

OBJECT_MEMBERS(Widget)
END

OBJECT_METAFIELDS(Widget)
    METHOD(Widget, __metaindex)
    METHOD(Widget, __metanewindex)
    METHOD(Widget, __gc)
END