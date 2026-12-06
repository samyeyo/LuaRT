#include "pch.h"
#include "RichTextBlock.hpp"
#include "TextProperties.hpp"


using namespace winrt;
using namespace Microsoft::UI::Xaml;
using namespace Microsoft::UI::Xaml::Controls;
using namespace Microsoft::UI::Xaml::Documents;

luart_type TRichTextBlock;

LUA_PROPERTY_GET(RichTextBlock, Text) {
    auto value = UIGetControl<RichTextBlock>(L, 1, TRichTextBlock, [](auto control) {
        std::wstring result;
        for (auto const& block : control.Blocks()) {
            auto paragraph = block.try_as<Paragraph>();
            if (!paragraph)
                continue;
            for (auto const& inlineObject : paragraph.Inlines()) {
                if (auto run = inlineObject.try_as<Run>())
                    result += run.Text().c_str();
            }
            if (!result.empty())
                result += L"\n";
        }
        if (!result.empty() && result.back() == L'\n')
            result.pop_back();
        return hstring(result);
    });
    lua_pushwstring(L, value.c_str());
    return 1;
}

LUA_PROPERTY_SET(RichTextBlock, Text) {
    auto text = lua_towstring(L, 2);
    auto value = hstring(text);
    free(text);
    UISetControl<RichTextBlock>(L, 1, TRichTextBlock, [value](auto control) {
        control.Blocks().Clear();
        auto paragraph = Paragraph{};
        auto run = Run{};
        run.Text(value);
        paragraph.Inlines().Append(run);
        control.Blocks().Append(paragraph);
    });
    return 0;
}

LUA_PROPERTY_GET(RichTextBlock, TextWrapping) {
    auto value = UIGetControl<RichTextBlock>(L, 1, TRichTextBlock, [](auto control) {
        return control.TextWrapping();
    });
    lua_pushstring(L, winui_text::ToWrapping(value));
    return 1;
}

LUA_PROPERTY_SET(RichTextBlock, TextWrapping) {
    auto value = winui_text::FromWrapping(L, 2);
    UISetControl<RichTextBlock>(L, 1, TRichTextBlock, [value](auto control) {
        control.TextWrapping(value);
    });
    return 0;
}

LUA_PROPERTY_GET(RichTextBlock, TextAlignment) {
    auto value = UIGetControl<RichTextBlock>(L, 1, TRichTextBlock, [](auto control) {
        return control.TextAlignment();
    });
    lua_pushstring(L, winui_text::ToAlignment(value));
    return 1;
}

LUA_PROPERTY_SET(RichTextBlock, TextAlignment) {
    auto value = winui_text::FromAlignment(L, 2);
    UISetControl<RichTextBlock>(L, 1, TRichTextBlock, [value](auto control) {
        control.TextAlignment(value);
    });
    return 0;
}

LUA_CONSTRUCTOR(RichTextBlock) {
    auto value = CreateWidgetControl<RichTextBlock>(L);
    InitializeWidget(L, value, TRichTextBlock);
    return 1;
}

OBJECT_MEMBERS(RichTextBlock)
    READWRITE_PROPERTY(RichTextBlock, Text)
    READWRITE_PROPERTY(RichTextBlock, TextWrapping)
    READWRITE_PROPERTY(RichTextBlock, TextAlignment)
END

OBJECT_METAFIELDS(RichTextBlock)
    {"__metaindex", Widget___metaindex},
    {"__metanewindex", Widget___metanewindex},
    {"__gc", Widget___gc},
END
