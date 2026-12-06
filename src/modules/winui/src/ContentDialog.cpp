#include "pch.h"
#include "ContentDialog.hpp"

using namespace winrt;
using namespace Microsoft::UI::Xaml::Controls;

luart_type TContentDialog;

LUAWINRT_INSPECTABLE_GET(ContentDialog, Title, ContentDialog, Title)
LUAWINRT_INSPECTABLE_SET(ContentDialog, Title, ContentDialog, Title)
LUAWINRT_INSPECTABLE_GET(ContentDialog, Content, ContentDialog, Content)
LUAWINRT_INSPECTABLE_SET(ContentDialog, Content, ContentDialog, Content)
LUAWINRT_STRING_GET(ContentDialog, PrimaryButtonText, ContentDialog, PrimaryButtonText)
LUAWINRT_STRING_SET(ContentDialog, PrimaryButtonText, ContentDialog, PrimaryButtonText)
LUAWINRT_STRING_GET(ContentDialog, SecondaryButtonText, ContentDialog, SecondaryButtonText)
LUAWINRT_STRING_SET(ContentDialog, SecondaryButtonText, ContentDialog, SecondaryButtonText)
LUAWINRT_STRING_GET(ContentDialog, CloseButtonText, ContentDialog, CloseButtonText)
LUAWINRT_STRING_SET(ContentDialog, CloseButtonText, ContentDialog, CloseButtonText)

static ContentDialogButton DefaultButtonFromLua(lua_State* L, int index) {
    const char* value = luaL_checkstring(L, index);
    if (strcmp(value, "None") == 0) return ContentDialogButton::None;
    if (strcmp(value, "Primary") == 0) return ContentDialogButton::Primary;
    if (strcmp(value, "Secondary") == 0) return ContentDialogButton::Secondary;
    if (strcmp(value, "Close") == 0) return ContentDialogButton::Close;
    luaL_error(L, "Invalid ContentDialog.DefaultButton '%s'", value);
    return ContentDialogButton::None;
}

static const char* DefaultButtonToLua(ContentDialogButton value) {
    switch (value) {
    case ContentDialogButton::Primary: return "Primary";
    case ContentDialogButton::Secondary: return "Secondary";
    case ContentDialogButton::Close: return "Close";
    case ContentDialogButton::None:
    default: return "None";
    }
}

LUA_PROPERTY_GET(ContentDialog, DefaultButton) {
    auto value = UIGetControl<ContentDialog>(L, 1, TContentDialog, [](auto control) {
        return control.DefaultButton();
    });
    lua_pushstring(L, DefaultButtonToLua(value));
    return 1;
}

LUA_PROPERTY_SET(ContentDialog, DefaultButton) {
    auto value = DefaultButtonFromLua(L, 2);
    UISetControl<ContentDialog>(L, 1, TContentDialog, [value](auto control) {
        control.DefaultButton(value);
    });
    return 0;
}

LUA_METHOD(ContentDialog, ShowAsync) {
    std::shared_ptr<ContentDialog> dialog;
    auto operation = UIGetControl<ContentDialog>(L, 1, TContentDialog, [&dialog](auto control) {
        dialog = std::make_shared<ContentDialog>(control);
        auto xamlRoot = App::ContentXamlRoot();
        if (!xamlRoot)
            throw std::runtime_error("ContentDialog.ShowAsync requires a window with content");
        dialog->XamlRoot(xamlRoot);
        return dialog->ShowAsync();
    });

    lua_pushAsyncOperation<ContentDialogResult>(L, operation,
        [dialog](lua_State* L, ContentDialogResult result) {
            static const char* values[] = { "None", "Primary", "Secondary" };
            lua_pushstring(L, values[static_cast<int>(result)]);
            return 1;
        });
    return 1;
}

LUA_CONSTRUCTOR(ContentDialog) {
    auto value = CreateWidgetControl<ContentDialog>(L);
    auto* ctrl = InitializeWidget(L, value, TContentDialog);
    REGISTER_EVENT(PrimaryButtonClick);
    REGISTER_EVENT(SecondaryButtonClick);
    REGISTER_EVENT(CloseButtonClick);
    REGISTER_EVENT(Closing);
    REGISTER_EVENT(Closed);
    return 1;
}

OBJECT_MEMBERS(ContentDialog)
    READWRITE_PROPERTY(ContentDialog, Title)
    READWRITE_PROPERTY(ContentDialog, Content)
    READWRITE_PROPERTY(ContentDialog, PrimaryButtonText)
    READWRITE_PROPERTY(ContentDialog, SecondaryButtonText)
    READWRITE_PROPERTY(ContentDialog, CloseButtonText)
    READWRITE_PROPERTY(ContentDialog, DefaultButton)
    METHOD(ContentDialog, ShowAsync)
END

OBJECT_METAFIELDS(ContentDialog)
    {"__metaindex", Widget___metaindex},
    {"__metanewindex", Widget___metanewindex},
    {"__gc", Widget___gc},
END
