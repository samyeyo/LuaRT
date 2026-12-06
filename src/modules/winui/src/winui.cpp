#include "pch.h"

using namespace winrt;
using namespace winrt::Microsoft::UI::Xaml;
using namespace winrt::Microsoft::UI::Xaml::Controls;
using namespace winrt::Microsoft::UI::Xaml::XamlTypeInfo;
using namespace winrt::Microsoft::UI::Xaml::Markup;
using namespace winrt::Windows::UI::Xaml::Interop;
using namespace winrt::Windows::Foundation;
using namespace winrt::Microsoft::UI::Dispatching;

#include <MddBootstrap.h>
#include <appmodel.h>
#include <luart.h>
#include <Task.h>

#include "App.h"
#include "window.h"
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
#include "ObjectFactory.hpp"

Task *uiTask = nullptr;
	
LUA_METHOD(winui, finalize) {
	L=L;
	if (App::RequestClose())
		App::WaitUIExit(5000);
	if (pfnShutdown)
		pfnShutdown();
	return 0;
}

static int AppTaskContinue(lua_State* L, int status, lua_KContext ctx) {	
	App::DispatchUIEvents(L);
	if (!App::isReady())
		return 0;
	return lua_yieldk(L, 0, ctx, AppTaskContinue);
}

LUA_PROPERTY_GET(winui, task) {
	if (uiTask)
		lua_rawgeti(L, LUA_REGISTRYINDEX, uiTask->taskref);
	else lua_pushnil(L);
	return 1;
}

LUA_METHOD(winui, Xaml) {
	wchar_t *xaml = lua_towstring(L, 1);
	auto xamlString = winrt::hstring(xaml);
	free(xaml);

	PushUIObject(L, [xamlString]() -> IInspectable {
		return Markup::XamlReader::Load(xamlString);
	});
	return 1;
}

MODULE_PROPERTIES(winui)
	READONLY_PROPERTY(winui, task)
END

MODULE_FUNCTIONS(winui)
	METHOD(winui, Xaml)
END

using namespace winrt;
using namespace Microsoft::UI::Xaml;

extern "C" {
	extern int __declspec(dllexport) luaopen_winui(lua_State* L) {
		App::Start(L);
		while (!App::isReady())
			std::this_thread::sleep_for(std::chrono::milliseconds(100));
		
		lua_pushtask(L, AppTaskContinue, NULL, NULL);
		uiTask = lua_self(L, -1, Task);
		lua_regmodulefinalize(L, winui);
		lua_regobjectmt(L, Window);
		lua_regobjectmt(L, Widget);
		lua_regobjectmt(L, Button);
		lua_regobjectmt(L, ToggleButton);
		lua_regobjectmt(L, SplitButton);
		lua_regobjectmt(L, MenuFlyoutItem);
		lua_regobjectmt(L, RadioButton);
		lua_regobjectmt(L, TextBox);
		lua_regobjectmt(L, ToggleSwitch);
		lua_regobjectmt(L, CheckBox);
		lua_regobjectmt(L, ComboBox);
		lua_regobjectmt(L, AutoSuggestBox);
		lua_regobjectmt(L, PasswordBox);
		lua_regobjectmt(L, NumberBox);
		lua_regobjectmt(L, Slider);
		lua_regobjectmt(L, TextBlock);
		lua_regobjectmt(L, RichTextBlock);
		lua_regobjectmt(L, NavigationView);
		lua_regobjectmt(L, InfoBadge);
		lua_regobjectmt(L, InfoBar);
		lua_regobjectmt(L, ListView);
		lua_regobjectmt(L, GridView);
		lua_regobjectmt(L, ScrollViewer);
		lua_regobjectmt(L, ProgressBar);
		lua_regobjectmt(L, ProgressRing);
		lua_regobjectmt(L, Expander);
		lua_regobjectmt(L, SplitView);
		lua_regobjectmt(L, TeachingTip);
		lua_regobjectmt(L, BreadcrumbBar);
		lua_regobjectmt(L, ItemsRepeater);
		lua_regobjectmt(L, TreeView);
		lua_regobjectmt(L, ContentDialog);
		lua_regobjectmt(L, Flyout);
		lua_regobjectmt(L, MenuFlyout);
		lua_regobjectmt(L, WebView2);
		lua_regobjectmt(L, StackPanel);
		lua_regobjectmt(L, Grid);
		lua_regobjectmt(L, Border);
		lua_regobjectmt(L, TabView);
		lua_regobjectmt(L, CommandBar);
		lua_regobjectmt(L, AppBarButton);
		lua_regobjectmt(L, DatePicker);
		lua_regobjectmt(L, TimePicker);
		lua_regobjectmt(L, CalendarDatePicker);
		lua_regobjectmt(L, Image);
		lua_regobjectmt(L, MediaPlayerElement);
		return 1;
	}
}