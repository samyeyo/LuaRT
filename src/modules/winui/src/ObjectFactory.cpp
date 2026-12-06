#include "pch.h"
#include "ObjectFactory.hpp"
#include "Widget.hpp"
#include "Button.hpp"
#include "ToggleButton.hpp"
#include "SplitButton.hpp"
#include "MenuFlyoutItem.hpp"
#include "RadioButton.hpp"
#include "TextBox.hpp"
#include "ToggleSwitch.hpp"
#include "CheckBox.hpp"
#include "ComboBox.hpp"
#include "AutoSuggestBox.hpp"
#include "PasswordBox.hpp"
#include "NumberBox.hpp"
#include "Slider.hpp"
#include "TextBlock.hpp"
#include "RichTextBlock.hpp"
#include "NavigationView.hpp"
#include "InfoBadge.hpp"
#include "InfoBar.hpp"
#include "ListView.hpp"
#include "GridView.hpp"
#include "ScrollViewer.hpp"
#include "ProgressBar.hpp"
#include "ProgressRing.hpp"
#include "Expander.hpp"
#include "SplitView.hpp"
#include "TeachingTip.hpp"
#include "BreadcrumbBar.hpp"
#include "ItemsRepeater.hpp"
#include "TreeView.hpp"
#include "ContentDialog.hpp"
#include "Flyout.hpp"
#include "MenuFlyout.hpp"
#include "WebView2.hpp"
#include "StackPanel.hpp"
#include "Grid.hpp"
#include "Border.hpp"
#include "TabView.hpp"
#include "CommandBar.hpp"
#include "AppBarButton.hpp"
#include "DatePicker.hpp"
#include "TimePicker.hpp"
#include "CalendarDatePicker.hpp"
#include "Image.hpp"
#include "MediaPlayerElement.hpp"
using namespace winrt;
using namespace Microsoft::UI::Xaml;
using namespace Microsoft::UI::Xaml::Controls;
using namespace Microsoft::UI::Xaml::Controls::Primitives;

struct ExistingWidgetInfo {
    const char* type = nullptr;
    ExistingControl* control = nullptr;
};

static const char* GetWidgetType(IInspectable const& object) {
    if (object.try_as<AppBarButton>()) return "AppBarButton";
    if (object.try_as<Button>()) return "Button";
    if (object.try_as<RadioButton>()) return "RadioButton";
    if (object.try_as<CheckBox>()) return "CheckBox";
    if (object.try_as<ToggleButton>()) return "ToggleButton";
    if (object.try_as<SplitButton>()) return "SplitButton";
    if (object.try_as<MenuFlyoutItem>()) return "MenuFlyoutItem";
    if (object.try_as<TextBox>()) return "TextBox";
    if (object.try_as<ToggleSwitch>()) return "ToggleSwitch";
    if (object.try_as<ComboBox>()) return "ComboBox";
    if (object.try_as<AutoSuggestBox>()) return "AutoSuggestBox";
    if (object.try_as<PasswordBox>()) return "PasswordBox";
    if (object.try_as<NumberBox>()) return "NumberBox";
    if (object.try_as<Slider>()) return "Slider";
    if (object.try_as<TextBlock>()) return "TextBlock";
    if (object.try_as<RichTextBlock>()) return "RichTextBlock";
    if (object.try_as<NavigationView>()) return "NavigationView";
    if (object.try_as<InfoBadge>()) return "InfoBadge";
    if (object.try_as<InfoBar>()) return "InfoBar";
    if (object.try_as<ListView>()) return "ListView";
    if (object.try_as<GridView>()) return "GridView";
    if (object.try_as<ScrollViewer>()) return "ScrollViewer";
    if (object.try_as<ProgressBar>()) return "ProgressBar";
    if (object.try_as<ProgressRing>()) return "ProgressRing";
    if (object.try_as<Expander>()) return "Expander";
    if (object.try_as<SplitView>()) return "SplitView";
    if (object.try_as<TeachingTip>()) return "TeachingTip";
    if (object.try_as<BreadcrumbBar>()) return "BreadcrumbBar";
    if (object.try_as<ItemsRepeater>()) return "ItemsRepeater";
    if (object.try_as<TreeView>()) return "TreeView";
    if (object.try_as<ContentDialog>()) return "ContentDialog";
    if (object.try_as<Flyout>()) return "Flyout";
    if (object.try_as<MenuFlyout>()) return "MenuFlyout";
    if (object.try_as<WebView2>()) return "WebView2";
    if (object.try_as<StackPanel>()) return "StackPanel";
    if (object.try_as<Grid>()) return "Grid";
    if (object.try_as<Border>()) return "Border";
    if (object.try_as<TabView>()) return "TabView";
    if (object.try_as<CommandBar>()) return "CommandBar";
    if (object.try_as<DatePicker>()) return "DatePicker";
    if (object.try_as<TimePicker>()) return "TimePicker";
    if (object.try_as<CalendarDatePicker>()) return "CalendarDatePicker";
    if (object.try_as<Image>()) return "Image";
    if (object.try_as<MediaPlayerElement>()) return "MediaPlayerElement";
    if (object.try_as<FrameworkElement>()) return "Widget";
    return nullptr;
}

static void PushInstance(lua_State* L, ExistingWidgetInfo& info) {
    auto* control = info.control;
    info.control = nullptr;
    lua_pushlightuserdata(L, control);
    lua_pushnewinstance(L, info.type, 1);
    lua_replace(L, -2);
}



void PushUIObject(lua_State* L, std::function<IInspectable()> resolver) {
    auto info = UIGetValue<ExistingWidgetInfo>(L, [resolver = std::move(resolver)]() {
        auto object = resolver();
        if (!object)
            return ExistingWidgetInfo{};
        auto type = GetWidgetType(object);
        if (!type)
            return ExistingWidgetInfo{};
        auto* control = new ExistingControl();
        control->type = type;
        control->reference = std::make_shared<agile_ref<IInspectable>>(make_agile(object));
        return ExistingWidgetInfo{ type, control };
    });
    if (!info.type || !info.control) {
        lua_pushnil(L);
        return;
    }
    PushInstance(L, info);
}

void PushUIObject(lua_State* L, IInspectable const& object) {
    PushUIObject(L, [object]() { return object; });
}