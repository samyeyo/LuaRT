#pragma once

#include "pch.h"
#include <MddBootstrap.h>
#include "window.h"
#include "Events.h"
#include <deque>
#include <mutex>
#include <optional>
#include <atomic>
#include <condition_variable>

#include <luart.h>

using namespace winrt;
using namespace Microsoft::UI::Xaml;
using namespace Microsoft::UI::Xaml::Controls;
using namespace Microsoft::UI::Xaml::XamlTypeInfo;
using namespace Microsoft::UI::Xaml::Markup;
using namespace Windows::UI::Xaml::Interop;
using namespace Windows::Foundation;
using namespace winrt::Microsoft::UI::Dispatching;

typedef HRESULT (WINAPI *PFN_MddBootstrapInitialize)(
    UINT32 majorMinorVersion,
    PCWSTR versionTag,
    const PACKAGE_VERSION minVersion
);

typedef void (WINAPI *PFN_MddBootstrapShutdown)();

extern std::mutex errorMutex;
extern std::optional<std::string> lastError;
extern PFN_MddBootstrapShutdown pfnShutdown;

class App : public ApplicationT<App, IXamlMetadataProvider>
{
public:
    static std::thread uiThread;
    static std::mutex eventQueueMutex;
    static std::deque<UIEvent> eventQueue;

    static void Start(lua_State *L);
    static bool TryEnqueue(DispatcherQueueHandler const& callback);
    static bool WaitUIExit(unsigned timeoutMs);
    static bool RequestClose();
    static inline std::atomic_bool uiExited{ false };
    static inline std::mutex uiExitMutex;
    static inline std::condition_variable uiExitCond;
    static bool isReady();
    // True when the calling thread is the thread running the WinUI dispatcher.
    static bool IsUIThread();
    // Dispatcher of the UI thread, cached when the window is created. A
    // DispatcherQueue is agile, so Lua-thread marshalling can use this directly
    // instead of going through the apartment-bound Window object.
    static void PushUIEvent(int ref, const std::string& name, const std::vector<winrt::Windows::Foundation::IInspectable>& args);
	void ExitNow();
    static void DispatchUIEvents(lua_State* L);
    void OnLaunched(LaunchActivatedEventArgs const&);

    static XamlRoot ContentXamlRoot() { return contentXamlRoot; }
    static void SetContentXamlRoot(XamlRoot const& root) { contentXamlRoot = root; }
    
    IXamlType GetXamlType(TypeName const& type);
    IXamlType GetXamlType(hstring const& fullname);
    com_array<XmlnsDefinition> GetXmlnsDefinitions();


private:
    static inline Window mainWindow{ nullptr };
    static inline DispatcherQueue uiDispatcher{ nullptr };
    static inline std::atomic<unsigned long> uiThreadId{ 0 };
    static inline std::atomic_bool uiDispatcherReady{ false };
    static inline XamlRoot contentXamlRoot{ nullptr };
    XamlControlsXamlMetaDataProvider provider {};
};