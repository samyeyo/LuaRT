/*
 | LuaRT - A Windows programming framework for Lua
 | Luart.org, Copyright (c) Tine Samir 2025
 | See Copyright Notice in LICENSE.TXT
 |-------------------------------------------------
 | Window.c | Window winUI3 object implementation
*/

#include "pch.h"

using namespace winrt;
using namespace Microsoft::UI::Xaml;
using namespace Microsoft::UI::Xaml::Controls;
using namespace Microsoft::UI::Xaml::XamlTypeInfo;
using namespace Microsoft::UI::Xaml::Markup;
using namespace Windows::UI::Xaml::Interop;
using namespace winrt::Microsoft::UI::Dispatching;
using namespace winrt::Microsoft::UI::Windowing;
 
#include <microsoft.ui.xaml.window.h>
#include <winrt/Microsoft.UI.Windowing.h>
#include <winrt/Microsoft.UI.Xaml.Media.h>
#include <winrt/Windows.Storage.h>
#include <winrt/Windows.Storage.Streams.h>
#include <luart.h>
#include <future>
#include <string>
#include <cmath>
#include <cwctype>

#include "../resource.h"
#include "App.h"
#include "Events.h"
#include "window.h"
#include "Widget.hpp"
#include "LuaWinRT.h"
#include "ObjectFactory.hpp"
#include "MediaPlayerElement.hpp"

#define LUA_LIB


#define catch_uierror(msg) catch (const winrt::hresult_error ex) {  \
		std::lock_guard<std::mutex> lock(errorMutex); \
		lastError = winrt::to_string(ex.message()).c_str(); \
		lastError = std::string(msg) + *lastError; \
		return; \
	} catch (...) {\
		std::lock_guard<std::mutex> lock(errorMutex);\
		lastError = std::string(msg);\
	}

LRESULT CALLBACK SubClassProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam, UINT_PTR uintptr, DWORD_PTR data)
{
	UIWindow *win =reinterpret_cast<UIWindow*>(data);

	switch (uMsg)
	{
		case WM_CLOSE:
		{
			if (!win->canclose->load(std::memory_order_acquire))
				return 0;
			RemoveWindowSubclass(hwnd, SubClassProc, 1);
			SetFocus(NULL);
			ShutdownMediaPlayers();
			LRESULT result = DefSubclassProc(hwnd, uMsg, wParam, lParam);
			PostQuitMessage(0);
			if (auto app = winrt::Microsoft::UI::Xaml::Application::Current()) {
				if (auto xamlApp = app.try_as<App>())
					xamlApp.get()->ExitNow();
				app.Exit();
			}
			return result;
		}
	}
	return DefSubclassProc(hwnd, uMsg, wParam, lParam);
}
	
luart_type TWindow;

static void ApplyTheme(Window win, FrameworkElement fe) {
	auto titleBar = win.AppWindow().TitleBar();
	bool dark = static_cast<int32_t>(fe.ActualTheme()) == static_cast<int32_t>(winrt::Microsoft::UI::Xaml::ElementTheme::Dark);
	if (dark)
	{
		titleBar.BackgroundColor(winrt::Windows::UI::Colors::Black());
		titleBar.ForegroundColor(winrt::Windows::UI::Colors::White());
		titleBar.ButtonBackgroundColor(winrt::Windows::UI::Colors::Black());
		titleBar.ButtonForegroundColor(winrt::Windows::UI::Colors::White());
	}
	else
	{
		titleBar.BackgroundColor(winrt::Windows::UI::Colors::White());
		titleBar.ForegroundColor(winrt::Windows::UI::Colors::Black());
		titleBar.ButtonBackgroundColor(winrt::Windows::UI::Colors::White());
		titleBar.ButtonForegroundColor(winrt::Windows::UI::Colors::Black());
	}

	try {
		winrt::Windows::UI::Color fill = dark
			? winrt::Windows::UI::Color{ 0xFF, 0x20, 0x20, 0x20 }
			: winrt::Windows::UI::Color{ 0xFF, 0xF3, 0xF3, 0xF3 };

		Microsoft::UI::Xaml::Media::SolidColorBrush brush{};
		brush.Color(fill);
		if (auto panel = fe.try_as<Panel>())
			panel.Background(brush);
		else if (auto control = fe.try_as<Control>())
			control.Background(brush);
	} catch (...) {}
};

static void SetWindowContent(UIWindow* ctrl, FrameworkElement content) {
	auto win = ctrl->owned;
	ctrl->contentRoot = content;
	Grid root{};
	root.HorizontalAlignment(HorizontalAlignment::Stretch);
	root.VerticalAlignment(VerticalAlignment::Stretch);
	root.Children().Append(content);
	win.Content(root);
	App::SetContentXamlRoot(root.XamlRoot());
	root.Loaded([root](auto&&, auto&&) {
		App::SetContentXamlRoot(root.XamlRoot());
	});
	root.ActualThemeChanged([root, win](auto&&, auto&&) {
		ApplyTheme(win, root);
	});
	ApplyTheme(win, root);
}

winrt::hstring ReadXamlFile(const std::wstring& filePath)
{
    // StorageFile::GetFileFromPathAsync only accepts absolute paths with
    // backslashes, while luaL_checkFilename() returns the Lua string as-is
    // (relative paths and forward slashes included).
    std::wstring path = filePath;
    std::replace(path.begin(), path.end(), L'/', L'\\');

    DWORD length = GetFullPathNameW(path.c_str(), 0, nullptr, nullptr);
    if (length > 0)
    {
        std::wstring fullPath(length, L'\0');
        if (GetFullPathNameW(path.c_str(), length, fullPath.data(), nullptr) == length - 1)
            path = fullPath.c_str();
    }

    try
    {
        using namespace winrt::Windows::Storage;
        using namespace winrt::Windows::Storage::Streams;

        auto file = StorageFile::GetFileFromPathAsync(path).get();
        return FileIO::ReadTextAsync(file, UnicodeEncoding::Utf8).get();
    }
    catch (const winrt::hresult_error&)
    {
        return {};
    }
}

static std::mutex windowsMutex;
static std::vector<UIWindow*> liveWindows;

static void RegisterWindow(UIWindow* win) {
	std::lock_guard<std::mutex> lock(windowsMutex);
	liveWindows.push_back(win);
}

static void UnregisterWindow(UIWindow* win) {
	std::lock_guard<std::mutex> lock(windowsMutex);
	liveWindows.erase(std::remove(liveWindows.begin(), liveWindows.end(), win), liveWindows.end());
}

static HMODULE CurrentModule() {
	HMODULE module = nullptr;
	GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
		reinterpret_cast<LPCWSTR>(&CurrentModule), &module);
	return module;
}

static void SetDefaultIcon(Window const& w) {
	HICON icon = static_cast<HICON>(LoadImageW(CurrentModule(), MAKEINTRESOURCEW(WINUI_ICON), IMAGE_ICON, 0, 0, LR_DEFAULTSIZE));
	if (icon)
		w.AppWindow().SetIcon(Microsoft::UI::IconId { reinterpret_cast<uint64_t>(icon) });
}

LUA_CONSTRUCTOR(Window) {
	auto ctrl = new UIWindow();
	ctrl->destroy = [](UIControlBase* value) {
		auto* win = static_cast<UIWindow*>(value);
		UnregisterWindow(win);
		delete win;
	};
	
	App::TryEnqueue(DispatcherQueueHandler([ctrl]()
	{
		Window w = Window {nullptr};
		winrt::Windows::Foundation::IInspectable root;
		try {
			root = Markup::XamlReader::Load(L"<Window xmlns=\"http://schemas.microsoft.com/winfx/2006/xaml/presentation\" xmlns:x=\"http://schemas.microsoft.com/winfx/2006/xaml\"><StackPanel></StackPanel></Window>");
			w = root.as<Window>();
		} catch_uierror("XAML loading failed : ");			
		auto content = w.Content().as<FrameworkElement>();
		if (content)
		{
			content.ActualThemeChanged([content, w](auto&&, auto&&)
			{
				ApplyTheme(w, content);
			});
			ApplyTheme(w, content);
		}
		
		w.Activate();
		try {
			SetDefaultIcon(w);
		} catch_uierror("Setting window icon failed : ");
		HWND hwnd = nullptr;
		if (auto native = w.try_as<IWindowNative>())
			native->get_WindowHandle(&hwnd);
		SetWindowSubclass(hwnd, SubClassProc, 1, reinterpret_cast<DWORD_PTR>(ctrl));
		ctrl->hwnd = hwnd;
		RegisterWindow(ctrl);
		ctrl->set_control(w, true);
	}));
	if (lastError.has_value())
		luaL_error(L, lastError->c_str());
	
	REGISTER_EVENT(Activated);
    REGISTER_EVENT(Closed);
    REGISTER_EVENT(SizeChanged);
	REGISTER_EVENT(VisibilityChanged);

	lua_newinstance(L, ctrl, Window);

	lua_pushvalue(L, 1);
	lua_pushvalue(L, 1);    ctrl->ref = luaL_ref(L, LUA_REGISTRYINDEX);
    {
        std::lock_guard<std::mutex> lock(ctrl->eventState->mutex);
        ctrl->eventState->ref = ctrl->ref;
    }
    ctrl->Initialize(L);

	return 1;
}

LUA_STRING_PROPERTY_GET(Window, Title)
bool RequestCloseAllWindows() {
	std::vector<HWND> handles;
	{
		std::lock_guard<std::mutex> lock(windowsMutex);
		for (UIWindow* win : liveWindows)
			if (win->hwnd)
				handles.push_back(win->hwnd);
	}
	for (HWND hwnd : handles)
		PostMessageW(hwnd, WM_CLOSE, 0, 0);
	return !handles.empty();
}

LUA_STRING_PROPERTY_SET(Window, Title)

static Window CurrentWindow(UIWindow* c) {
	auto win = c->control.get();
	if (!win)
		throw std::runtime_error("Window is no longer available");
	return win;
}

static double WindowDpiScale(winrt::Microsoft::UI::Xaml::Window const& win);

static OverlappedPresenter OverlappedPresenterFor(UIWindow* c) {
	auto presenter = CurrentWindow(c).AppWindow().Presenter().try_as<OverlappedPresenter>();
	if (!presenter)
		throw std::runtime_error("Window is not in overlapped state (set Window.FullScreen = false first)");
	return presenter;
}

LUA_PROPERTY_GET(Window, Visible) {
	auto c = static_cast<UIWindow*>(self(Window));
	auto result = UIGetSync<bool>([c]() {
		return CurrentWindow(c).AppWindow().IsVisible();
	});
	lua_pushboolean(L, result);
	return 1;
}

LUA_PROPERTY_SET(Window, Visible) {
	auto c = static_cast<UIWindow*>(self(Window));
	bool value = lua_toboolean(L, 2);
	UISetSync([c, value]() {
		auto appWindow = CurrentWindow(c).AppWindow();
		if (value)
			appWindow.Show(true);
		else
			appWindow.Hide();
	});
	return 0;
}

LUA_METHOD(Window, Maximize) {
	auto c = static_cast<UIWindow*>(self(Window));
	UISetSync([c]() { OverlappedPresenterFor(c).Maximize(); });
	return 0;
}

LUA_METHOD(Window, Minimize) {
	auto c = static_cast<UIWindow*>(self(Window));
	UISetSync([c]() { OverlappedPresenterFor(c).Minimize(); });
	return 0;
}

LUA_METHOD(Window, Restore) {
	auto c = static_cast<UIWindow*>(self(Window));
	UISetSync([c]() { OverlappedPresenterFor(c).Restore(); });
	return 0;
}

LUA_METHOD(Window, Activate) {
	auto c = static_cast<UIWindow*>(self(Window));
	UISetSync([c]() { CurrentWindow(c).Activate(); });
	return 0;
}

LUA_METHOD(Window, Close) {
	auto c = static_cast<UIWindow*>(self(Window));
	if (c->hwnd)
		PostMessageW(c->hwnd, WM_CLOSE, 0, 0);
	return 0;
}

LUA_METHOD(Window, Center) {
	auto c = static_cast<UIWindow*>(self(Window));
	UISetSync([c]() {
		auto appWindow = CurrentWindow(c).AppWindow();
		auto work = DisplayArea::GetFromWindowId(appWindow.Id(), DisplayAreaFallback::Primary).WorkArea();
		auto size = appWindow.ClientSize();
		appWindow.Move({
			work.X + (work.Width - size.Width) / 2,
			work.Y + (work.Height - size.Height) / 2 });
	});
	return 0;
}

LUA_METHOD(Window, Move) {
	auto c = static_cast<UIWindow*>(self(Window));
	double x = luaL_checknumber(L, 2);
	double y = luaL_checknumber(L, 3);
	UISetSync([c, x, y]() {
		auto win = CurrentWindow(c);
		double scale = WindowDpiScale(win);
		win.AppWindow().Move({
			static_cast<int32_t>(std::lround(x * scale)),
			static_cast<int32_t>(std::lround(y * scale)) });
	});
	return 0;
}

LUA_PROPERTY_GET(Window, Position) {
	auto c = static_cast<UIWindow*>(self(Window));
	struct Point { double x, y; };
	auto result = UIGetSync<Point>([c]() {
		auto win = CurrentWindow(c);
		auto position = win.AppWindow().Position();
		double scale = WindowDpiScale(win);
		return Point{ position.X / scale, position.Y / scale };
	});
	lua_newtable(L);
	lua_pushnumber(L, result.x);
	lua_setfield(L, -2, "X");
	lua_pushnumber(L, result.y);
	lua_setfield(L, -2, "Y");
	return 1;
}

LUA_PROPERTY_GET(Window, Monitor) {
	auto c = static_cast<UIWindow*>(self(Window));
	struct Area { double left, top, width, height, scale; };
	auto result = UIGetSync<Area>([c]() {
		auto win = CurrentWindow(c);
		auto work = DisplayArea::GetFromWindowId(win.AppWindow().Id(), DisplayAreaFallback::Primary).WorkArea();
		double scale = WindowDpiScale(win);
		return Area{ work.X / scale, work.Y / scale, work.Width / scale, work.Height / scale, scale };
	});
	lua_newtable(L);
	lua_pushnumber(L, result.left);
	lua_setfield(L, -2, "Left");
	lua_pushnumber(L, result.top);
	lua_setfield(L, -2, "Top");
	lua_pushnumber(L, result.width);
	lua_setfield(L, -2, "Width");
	lua_pushnumber(L, result.height);
	lua_setfield(L, -2, "Height");
	lua_pushnumber(L, result.scale);
	lua_setfield(L, -2, "Scale");
	return 1;
}

LUA_METHOD(Window, SetIcon) {
	auto c = static_cast<UIWindow*>(self(Window));
	wchar_t* fname = luaL_checkFilename(L, 2);
	hstring path(fname);
	free(fname);
	if (GetFileAttributesW(path.c_str()) == INVALID_FILE_ATTRIBUTES)
		luaL_error(L, "Window.SetIcon: icon file not found");
	lastError.reset();
	UISetSync([c, path]() {
		try {
			CurrentWindow(c).AppWindow().SetIcon(path);
		}
		catch_uierror("Setting window icon failed : ");
	});
	if (lastError.has_value())
		luaL_error(L, lastError->c_str());
	return 0;
}

LUA_PROPERTY_GET(Window, Topmost) {
	auto c = static_cast<UIWindow*>(self(Window));
	auto result = UIGetSync<bool>([c]() {
		return OverlappedPresenterFor(c).IsAlwaysOnTop();
	});
	lua_pushboolean(L, result);
	return 1;
}

LUA_PROPERTY_SET(Window, Topmost) {
	auto c = static_cast<UIWindow*>(self(Window));
	bool value = lua_toboolean(L, 2);
	UISetSync([c, value]() { OverlappedPresenterFor(c).IsAlwaysOnTop(value); });
	return 0;
}

LUA_PROPERTY_GET(Window, IsMaximized) {
	auto c = static_cast<UIWindow*>(self(Window));
	auto result = UIGetSync<bool>([c]() {
		auto presenter = CurrentWindow(c).AppWindow().Presenter().try_as<OverlappedPresenter>();
		return presenter && presenter.State() == OverlappedPresenterState::Maximized;
	});
	lua_pushboolean(L, result);
	return 1;
}

LUA_PROPERTY_GET(Window, IsMinimized) {
	auto c = static_cast<UIWindow*>(self(Window));
	auto result = UIGetSync<bool>([c]() {
		auto presenter = CurrentWindow(c).AppWindow().Presenter().try_as<OverlappedPresenter>();
		return presenter && presenter.State() == OverlappedPresenterState::Minimized;
	});
	lua_pushboolean(L, result);
	return 1;
}

LUA_PROPERTY_GET(Window, FullScreen) {
	auto c = static_cast<UIWindow*>(self(Window));
	auto result = UIGetSync<bool>([c]() {
		return CurrentWindow(c).AppWindow().Presenter().Kind() == AppWindowPresenterKind::FullScreen;
	});
	lua_pushboolean(L, result);
	return 1;
}

LUA_PROPERTY_SET(Window, FullScreen) {
	auto c = static_cast<UIWindow*>(self(Window));
	bool value = lua_toboolean(L, 2);
	UISetSync([c, value]() {
		CurrentWindow(c).AppWindow().SetPresenter(value ? AppWindowPresenterKind::FullScreen : AppWindowPresenterKind::Default);
	});
	return 0;
}

LUA_PROPERTY_GET(Window, Resizable) {
	auto c = static_cast<UIWindow*>(self(Window));
	auto result = UIGetSync<bool>([c]() { return OverlappedPresenterFor(c).IsResizable(); });
	lua_pushboolean(L, result);
	return 1;
}

LUA_PROPERTY_SET(Window, Resizable) {
	auto c = static_cast<UIWindow*>(self(Window));
	bool value = lua_toboolean(L, 2);
	UISetSync([c, value]() { OverlappedPresenterFor(c).IsResizable(value); });
	return 0;
}

LUA_PROPERTY_GET(Window, Maximizable) {
	auto c = static_cast<UIWindow*>(self(Window));
	auto result = UIGetSync<bool>([c]() { return OverlappedPresenterFor(c).IsMaximizable(); });
	lua_pushboolean(L, result);
	return 1;
}

LUA_PROPERTY_SET(Window, Maximizable) {
	auto c = static_cast<UIWindow*>(self(Window));
	bool value = lua_toboolean(L, 2);
	UISetSync([c, value]() { OverlappedPresenterFor(c).IsMaximizable(value); });
	return 0;
}

LUA_PROPERTY_GET(Window, Minimizable) {
	auto c = static_cast<UIWindow*>(self(Window));
	auto result = UIGetSync<bool>([c]() { return OverlappedPresenterFor(c).IsMinimizable(); });
	lua_pushboolean(L, result);
	return 1;
}

LUA_PROPERTY_SET(Window, Minimizable) {
	auto c = static_cast<UIWindow*>(self(Window));
	bool value = lua_toboolean(L, 2);
	UISetSync([c, value]() { OverlappedPresenterFor(c).IsMinimizable(value); });
	return 0;
}

static bool SupportsSystemMaterial() {
	struct OsVersion {
		ULONG size;
		ULONG major;
		ULONG minor;
		ULONG build;
		ULONG platform;
		WCHAR servicePack[128];
	};
	using RtlGetVersionFn = LONG (WINAPI*)(OsVersion*);
	HMODULE ntdll = GetModuleHandleW(L"ntdll.dll");
	auto rtlGetVersion = ntdll
		? reinterpret_cast<RtlGetVersionFn>(GetProcAddress(ntdll, "RtlGetVersion"))
		: nullptr;
	OsVersion info{ sizeof(OsVersion) };
	if (!rtlGetVersion || rtlGetVersion(&info) != 0)
		return false;
	return info.major > 10 || (info.major == 10 && info.build >= 22000);
}

LUA_PROPERTY_GET(Window, Material) {
	auto c = static_cast<UIWindow*>(self(Window));
	auto result = UIGetSync<std::string>([c]() {
		auto backdrop = CurrentWindow(c).SystemBackdrop();
		if (backdrop.try_as<Microsoft::UI::Xaml::Media::MicaBackdrop>())
			return std::string("Mica");
		if (backdrop.try_as<Microsoft::UI::Xaml::Media::DesktopAcrylicBackdrop>())
			return std::string("Acrylic");
		return std::string("None");
	});
	lua_pushstring(L, result.c_str());
	return 1;
}

LUA_PROPERTY_SET(Window, Material) {
	auto c = static_cast<UIWindow*>(self(Window));
	const char* value = luaL_checkstring(L, 2);
	bool none = strcmp(value, "None") == 0 || strcmp(value, "Default") == 0;
	if (!none && strcmp(value, "Mica") && strcmp(value, "Acrylic"))
		luaL_error(L, "Invalid Window.Material '%s' (expected 'Mica', 'Acrylic' or 'None')", value);
	if (!none && !SupportsSystemMaterial())
		luaL_error(L, "Window.Material '%s' requires Windows 11", value);
	std::string name(value);
	lastError.reset();
	UISetSync([c, name]() {
		if (name == "None" || name == "Default") {
			CurrentWindow(c).SystemBackdrop(nullptr);
			return;
		}
		try {
			auto win = CurrentWindow(c);
			if (name == "Mica")
				win.SystemBackdrop(Microsoft::UI::Xaml::Media::MicaBackdrop{});
			else
				win.SystemBackdrop(Microsoft::UI::Xaml::Media::DesktopAcrylicBackdrop{});
		}
		catch (const winrt::hresult_error& ex) {
			std::lock_guard<std::mutex> lock(errorMutex);
			lastError = std::string("Window.Material '") + name + "' is not supported : " + winrt::to_string(ex.message());
		}
	});
	if (lastError.has_value())
		luaL_error(L, lastError->c_str());
	return 0;
}

LUA_PROPERTY_GET(Window, ExtendsContentIntoTitleBar) {
	auto c = static_cast<UIWindow*>(self(Window));
	auto result = UIGetSync<bool>([c]() {
		return CurrentWindow(c).ExtendsContentIntoTitleBar();
	});
	lua_pushboolean(L, result);
	return 1;
}

LUA_PROPERTY_SET(Window, ExtendsContentIntoTitleBar) {
	auto c = static_cast<UIWindow*>(self(Window));
	bool value = lua_toboolean(L, 2);
	UISetSync([c, value]() {
		CurrentWindow(c).ExtendsContentIntoTitleBar(value);
	});
	return 0;
}

LUA_METHOD(Window, SetTitleBar) {
	auto c = static_cast<UIWindow*>(self(Window));
	auto object = GetInspectableControl(L, 2);
	UISetSync([c, object]() {
		auto element = object.try_as<UIElement>();
		if (!element)
			throw std::runtime_error("Window.SetTitleBar requires a UIElement");
		auto win = CurrentWindow(c);
		if (!win.ExtendsContentIntoTitleBar())
			win.ExtendsContentIntoTitleBar(true);
		win.SetTitleBar(element);
	});
	return 0;
}

static double WindowDpiScale(winrt::Microsoft::UI::Xaml::Window const& win) {
	HWND hwnd = nullptr;
	if (auto native = win.try_as<IWindowNative>())
		native->get_WindowHandle(&hwnd);
	UINT dpi = hwnd ? GetDpiForWindow(hwnd) : 96;
	return dpi ? static_cast<double>(dpi) / 96.0 : 1.0;
}

LUA_PROPERTY_GET(Window, Width) {
	auto c = self(Window);
	auto result = UIGetSync<double>([c]() {
		auto win = c->control.get();
		return win.AppWindow().ClientSize().Width / WindowDpiScale(win);
	});
	lua_pushnumber(L, result);
	return 1;
}

LUA_PROPERTY_SET(Window, Width) {
	auto c = self(Window);
	auto value = luaL_checknumber(L, 2);
	UISetSync([c, value]() {
		auto win = c->control.get();
		auto size = win.AppWindow().ClientSize();
		size.Width = static_cast<int32_t>(std::lround(value * WindowDpiScale(win)));
		win.AppWindow().ResizeClient(size);
	});
	return 0;
}

LUA_PROPERTY_GET(Window, Height) {
	auto c = self(Window);
	auto result = UIGetSync<double>([c]() {
		auto win = c->control.get();
		return win.AppWindow().ClientSize().Height / WindowDpiScale(win);
	});
	lua_pushnumber(L, result);
	return 1;
}

LUA_PROPERTY_SET(Window, Height) {
	auto c = self(Window);
	auto value = luaL_checknumber(L, 2);
	UISetSync([c, value]() {
		auto win = c->control.get();
		auto size = win.AppWindow().ClientSize();
		size.Height = static_cast<int32_t>(std::lround(value * WindowDpiScale(win)));
		win.AppWindow().ResizeClient(size);
	});
	return 0;
}

static ElementTheme ThemeFromLua(lua_State* L, int index) {
	const char* value = luaL_checkstring(L, index);
	if (strcmp(value, "Dark") == 0)
		return ElementTheme::Dark;
	if (strcmp(value, "Light") == 0)
		return ElementTheme::Light;
	if (strcmp(value, "Default") == 0 || strcmp(value, "System") == 0)
		return ElementTheme::Default;
	luaL_error(L, "Invalid Window.Theme '%s' (expected 'Dark', 'Light' or 'Default')", value);
	return ElementTheme::Default;
}

static const char* ThemeToLua(ElementTheme value) {
	switch (value) {
	case ElementTheme::Dark: return "Dark";
	case ElementTheme::Light: return "Light";
	default: return "Default";
	}
}

LUA_PROPERTY_GET(Window, Theme) {
	auto c = self(Window);
	auto result = UIGetSync<ElementTheme>([c]() {
		auto win = c->owned;
		auto content = win ? win.Content().try_as<FrameworkElement>() : nullptr;
		if (!content)
			return ElementTheme::Default;
		return content.RequestedTheme();
	});
	lua_pushstring(L, ThemeToLua(result));
	return 1;
}

LUA_PROPERTY_SET(Window, Theme) {
	auto c = self(Window);
	auto theme = ThemeFromLua(L, 2);
	UISetSync([c, theme]() {
		auto win = c->owned;
		auto content = win ? win.Content().try_as<FrameworkElement>() : nullptr;
		if (!content)
			throw std::runtime_error("Window.Theme requires window content");
		content.RequestedTheme(theme);
	});
	return 0;
}

static int WidgetsIndex(lua_State* L) {
    luaL_checkstring(L, 2);
    lua_pushvalue(L, lua_upvalueindex(1));
    lua_replace(L, 1);
    return Window_Get(L);
}

LUA_PROPERTY_GET(Window, Widgets) {
    lua_newtable(L);
    lua_newtable(L);
    lua_pushvalue(L, 1);
    lua_pushcclosure(L, WidgetsIndex, 1);
    lua_setfield(L, -2, "__index");
    lua_setmetatable(L, -2);
    return 1;
}

LUA_PROPERTY_SET(Window, Content) {
	lastError.reset();
	const char* name = lua_objectname(L, 2);
	bool isFile = name && strcmp(name, "File") == 0;
	if (lua_type(L, 2) != LUA_TSTRING && !isFile) {
		auto object = GetInspectableControl(L, 2);
		UISetSync([ctrl = self(Window), object]() {
			try {
				auto element = object.try_as<FrameworkElement>();
				if (!element)
					throw std::runtime_error("Window.Content requires a FrameworkElement");
				SetWindowContent(reinterpret_cast<UIWindow*>(ctrl), element);
			} catch_uierror("Setting window content failed : ");
		});
		if (lastError.has_value())
			luaL_error(L, lastError->c_str());
		return 0;
	}

	winrt::hstring xamlString;
	if (!isFile) {
		wchar_t* text = lua_towstring(L, 2);
		winrt::hstring value(text);
		free(text);

		const wchar_t* first = value.c_str();
		while (*first && std::iswspace(*first))
			++first;
		if (*first == L'<') {
			xamlString = value;
		} else {
			wchar_t* fname = luaL_checkFilename(L, 2);
			xamlString = ReadXamlFile(fname);
			free(fname);
		}
	} else {
		wchar_t* fname = luaL_checkFilename(L, 2);
		xamlString = ReadXamlFile(fname);
		free(fname);
	}

	UISetSync([ctrl = self(Window), xamlString]() {
		try {
			FrameworkElement root = Markup::XamlReader::Load(xamlString).as<FrameworkElement>();
			if (root)
				SetWindowContent(reinterpret_cast<UIWindow*>(ctrl), root);
		} catch_uierror("XAML loading failed : ");
	});
	if (lastError.has_value())
		luaL_error(L, lastError->c_str());
	return 0;
}

static FrameworkElement FindNamedElement(FrameworkElement const& root, hstring const& name) {
    if (!root)
        return nullptr;

    if (root.Name() == name)
        return root;

    if (auto splitButton = root.try_as<SplitButton>()) {
        if (auto menu = splitButton.Flyout().try_as<MenuFlyout>()) {
            for (auto const& item : menu.Items()) {
                if (auto element = item.try_as<FrameworkElement>()) {
                    if (element.Name() == name)
                        return element;
                }
            }
        }
    }

    auto dependencyObject = root.as<DependencyObject>();
    auto count = Microsoft::UI::Xaml::Media::VisualTreeHelper::GetChildrenCount(dependencyObject);
    for (int32_t index = 0; index < count; ++index) {
        auto child = Microsoft::UI::Xaml::Media::VisualTreeHelper::GetChild(dependencyObject, index)
            .try_as<FrameworkElement>();
        if (auto result = FindNamedElement(child, name))
            return result;
    }

    return nullptr;
}

LUA_METHOD(Window, Get) {
    auto ctrl = self(Window);
    auto name = lua_towstring(L, 2);
    auto targetName = hstring(name);
    free(name);

    auto windowCtrl = reinterpret_cast<UIWindow*>(ctrl);
    PushUIObject(L, [windowCtrl, targetName]() -> IInspectable {
        auto window = windowCtrl->owned;
        auto root = window ? window.Content().try_as<FrameworkElement>() : nullptr;
        if (!root)
            return nullptr;
        FrameworkElement child = nullptr;
        try {
            if (windowCtrl->contentRoot)
                child = windowCtrl->contentRoot.FindName(targetName).try_as<FrameworkElement>();
        } catch (...) {}
        if (!child)
            child = FindNamedElement(root, targetName);
        return child ? child.as<IInspectable>() : nullptr;
    });
    return 1;
}

LUA_METHOD(Window, Dialog) {
	auto ctrl = self(Window);
	auto cfg = ConfigTable(L, 2);
	auto closeState = reinterpret_cast<UIWindow*>(ctrl)->canclose;
	std::shared_ptr<ContentDialog> dialog;

	auto operation = UIGetSync<IAsyncOperation<ContentDialogResult>>([ctrl, cfg, closeState, &dialog]() {
		dialog = std::make_shared<ContentDialog>();
		dialog->Title(box_value(cfg.get<hstring>("Title", L"")));
		dialog->Content(box_value(cfg.get<hstring>("Content", L"")));
		dialog->CloseButtonText(cfg.get<hstring>("CloseButtonText", L""));
		dialog->PrimaryButtonText(cfg.get<hstring>("PrimaryButtonText", L""));
		dialog->SecondaryButtonText(cfg.get<hstring>("SecondaryButtonText", L""));
		dialog->FullSizeDesired(cfg.get<bool>("FullSizeDesired", false));
		if (dialog->PrimaryButtonText().empty() && dialog->SecondaryButtonText().empty() && dialog->CloseButtonText().empty())
			dialog->CloseButtonText(winrt::hstring(L"Ok"));
		dialog->XamlRoot(ctrl->owned.Content().XamlRoot());
		closeState->store(false, std::memory_order_release);
		auto operation = dialog->ShowAsync();
		operation.Completed([closeState](auto&&, auto&&) {
			closeState->store(true, std::memory_order_release);
		});
		return operation;
	});

	lua_pushAsyncOperation<ContentDialogResult>(L, operation,
		[closeState, dialog](lua_State *L, ContentDialogResult result) {
			static const char *values[] = { "None", "Primary", "Secondary" };
			lua_pushstring(L, values[static_cast<int>(result)]);
			return 1;
		});
	return 1;
}

LUA_METHOD(Window, __gc) {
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

OBJECT_MEMBERS(Window)
	READWRITE_PROPERTY(Window, Title)
	READWRITE_PROPERTY(Window, Width)
	READWRITE_PROPERTY(Window, Height)
	READWRITE_PROPERTY(Window, Theme)
	READWRITE_PROPERTY(Window, Visible)
	READWRITE_PROPERTY(Window, Topmost)
	READWRITE_PROPERTY(Window, FullScreen)
	READWRITE_PROPERTY(Window, Resizable)
	READWRITE_PROPERTY(Window, Maximizable)
	READWRITE_PROPERTY(Window, Minimizable)
	READWRITE_PROPERTY(Window, Material)
	READWRITE_PROPERTY(Window, ExtendsContentIntoTitleBar)
	READONLY_PROPERTY(Window, IsMaximized)
	READONLY_PROPERTY(Window, IsMinimized)
	READONLY_PROPERTY(Window, Position)
	READONLY_PROPERTY(Window, Monitor)
	READONLY_PROPERTY(Window, Widgets)
	{"set_Content", Window_setContent},
	METHOD(Window, Get)
	METHOD(Window, Dialog)
	METHOD(Window, Maximize)
	METHOD(Window, Minimize)
	METHOD(Window, Restore)
	METHOD(Window, Activate)
	METHOD(Window, Close)
	METHOD(Window, Center)
	METHOD(Window, Move)
	METHOD(Window, SetIcon)
	METHOD(Window, SetTitleBar)
END

OBJECT_METAFIELDS(Window)
	METHOD(Window, __gc)
END