#include "pch.h"
#include "App.h"
#include "Events.h"

#include <cstdio>
#include <future>
#include <mutex>
#include <locale.h>
#include <luart.h>
#include <WindowsAppSDK-VersionInfo.h>

std::thread App::uiThread;
std::mutex errorMutex;
std::mutex App::eventQueueMutex;
std::optional<std::string> lastError;
std::deque<UIEvent> App::eventQueue;

void QueueUIEvent(std::shared_ptr<UIEventState> const& state,
                  const char* eventName,
                  winrt::Windows::Foundation::IInspectable const& args,
                  std::string const& payload)
{
    std::lock_guard<std::mutex> stateLock(state->mutex);
    if (!state->active || state->ref == LUA_NOREF)
        return;
    std::lock_guard<std::mutex> queueLock(App::eventQueueMutex);
    (void)args;
    // Coalesce bursts: if this handler already has the same state event pending,
    // a newer one supersedes it. The handler reads the live control state when it
    // runs, so only the latest event needs to be delivered. Events that carry a
    // payload (e.g. KeyDown) are discrete inputs and are always queued.
    if (payload.empty()) {
        for (auto it = App::eventQueue.rbegin(); it != App::eventQueue.rend(); ++it) {
            if (it->state == state && it->eventName == eventName)
                return;
        }
    }
    App::eventQueue.push_back({ state, state->ref, eventName, {}, payload });
}

PFN_MddBootstrapShutdown pfnShutdown;

std::wstring GetCurrentDllDirectory(HMODULE hModule) {
    wchar_t path[MAX_PATH];
    GetModuleFileNameW(hModule, path, MAX_PATH);

    std::wstring fullPath(path);
    size_t pos = fullPath.find_last_of(L"\\/");
    return (pos != std::wstring::npos) ? fullPath.substr(0, pos) : L"";
}

HMODULE LoadBootstrapDll(HMODULE currentDllModule) {
    std::wstring dir = GetCurrentDllDirectory(currentDllModule);
    std::wstring dllPath = dir + L"\\Microsoft.WindowsAppRuntime.Bootstrap.dll";

    HMODULE hBootstrap = LoadLibraryW(dllPath.c_str());
    return hBootstrap;
}

void InitializeWindowsAppRuntime(lua_State* L) {
    HMODULE hModule;
    const UINT32 majorMinorVersion{ WINDOWSAPPSDK_RELEASE_MAJORMINOR };
    HRESULT hr = E_FAIL;
    bool bootstrapLoaded = false;
    
    if (GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS, reinterpret_cast<LPCWSTR>(&InitializeWindowsAppRuntime), &hModule)) {
        HMODULE hBootstrap = LoadBootstrapDll(hModule);
        if (hBootstrap) {
            PFN_MddBootstrapInitialize pfnInitialize;            

            if ((pfnInitialize = reinterpret_cast<PFN_MddBootstrapInitialize>(GetProcAddress(hBootstrap, "MddBootstrapInitialize")))) {
                PCWSTR versionTag{ L"" };
                const PACKAGE_VERSION minVersion{ static_cast<UINT64>(WINDOWSAPPSDK_RUNTIME_VERSION_UINT64) };

                bootstrapLoaded = true;
                if (SUCCEEDED(hr = pfnInitialize(majorMinorVersion, versionTag, minVersion))) {
                    pfnShutdown = reinterpret_cast<PFN_MddBootstrapShutdown>(GetProcAddress(hBootstrap, "MddBootstrapShutdown"));
                    return;
                }

            }
        }
    }

    char message[512];
    if (bootstrapLoaded)
        _snprintf_s(message, sizeof(message), _TRUNCATE,
            "Windows App SDK %u.%u initialization failed (error 0x%08X). Please ensure the Windows App Runtime %u.%u or later is installed.",
            majorMinorVersion >> 16, majorMinorVersion & 0xFFFF, (unsigned)hr,
            majorMinorVersion >> 16, majorMinorVersion & 0xFFFF);
    else
        _snprintf_s(message, sizeof(message), _TRUNCATE,
            "Windows App Runtime bootstrap not found (Microsoft.WindowsAppRuntime.Bootstrap.dll missing from the winui module folder). Please ensure the Windows App Runtime %u.%u or later is installed.",
            majorMinorVersion >> 16, majorMinorVersion & 0xFFFF);
    luaL_error(L, "%s", message);
}

void App::Start(lua_State *L)
{
    InitializeWindowsAppRuntime(L);
    XamlControlsXamlMetaDataProvider::Initialize();
    App::uiThread = std::thread([]() {
        // WinUI formats numbers in its theme resources with the CRT locale, so a comma
        // decimal separator produces invalid geometry strings: keep the UI thread neutral.
        _configthreadlocale(_ENABLE_PER_THREAD_LOCALE);
        setlocale(LC_NUMERIC, "C");
        Application::Start([&](auto&&) {
            auto app = make<App>();
        });
        {
            std::lock_guard<std::mutex> lock(App::uiExitMutex);
            App::uiExited.store(true, std::memory_order_release);
        }
        App::uiExitCond.notify_all();
    });
    App::uiThread.detach(); 
}

bool App::WaitUIExit(unsigned timeoutMs)
{
    std::unique_lock<std::mutex> lock(App::uiExitMutex);
    return App::uiExitCond.wait_for(lock, std::chrono::milliseconds(timeoutMs),
        []{ return App::uiExited.load(std::memory_order_acquire); });
}

bool App::TryEnqueue(DispatcherQueueHandler const& callback)
{
    if (uiExited.load(std::memory_order_acquire))
        return false;
    if (!uiDispatcherReady.load(std::memory_order_acquire))
        return false;
    auto dispatcher = uiDispatcher;
    if (!dispatcher)
        return false;
    if (dispatcher.HasThreadAccess()) {
        callback();
        return true;
    }
    return dispatcher.TryEnqueue(callback);
}

void App::ExitNow() {
    uiDispatcherReady.store(false, std::memory_order_release);
    mainWindow = nullptr;
}

bool App::RequestClose()
{
    return RequestCloseAllWindows();
}

bool App::isReady()
{
    return uiDispatcherReady.load(std::memory_order_acquire);
}

bool App::IsUIThread()
{
    auto id = uiThreadId.load(std::memory_order_acquire);
    return id != 0 && id == GetCurrentThreadId();
}

void App::OnLaunched(LaunchActivatedEventArgs const&)
{
    Resources().MergedDictionaries().Append(XamlControlsResources());
    mainWindow = Window();
    uiDispatcher = mainWindow.DispatcherQueue();
    uiThreadId.store(GetCurrentThreadId(), std::memory_order_release);
    uiDispatcherReady.store(true, std::memory_order_release);
}

IXamlType App::GetXamlType(TypeName const& type)
{
    return provider.GetXamlType(type);
}

IXamlType App::GetXamlType(hstring const& fullname)
{
    return provider.GetXamlType(fullname);
}

com_array<XmlnsDefinition> App::GetXmlnsDefinitions()
{
    return provider.GetXmlnsDefinitions();
}

void App::PushUIEvent(int ref, const std::string& name, const std::vector<winrt::Windows::Foundation::IInspectable>& args)
{
    std::lock_guard<std::mutex> lock(App::eventQueueMutex);
    App::eventQueue.push_back(UIEvent{ nullptr, ref, name, args });
}

void App::DispatchUIEvents(lua_State* L)
{
    UIEvent evt;
    {
        std::lock_guard<std::mutex> lock(eventQueueMutex);
        if (eventQueue.empty())
            return;
        evt = std::move(eventQueue.front());
        eventQueue.pop_front();
    }

    if (!isReady())
        return;

    int ref = evt.ref;
    if (evt.state) {
        {
            std::lock_guard<std::mutex> lock(evt.state->mutex);
            if (!evt.state->active || evt.state->ref == LUA_NOREF)
                return;
            ref = evt.state->ref;
        }
        lua_rawgeti(L, LUA_REGISTRYINDEX, ref);
    } else {
        lua_rawgeti(L, LUA_REGISTRYINDEX, ref);
    }

    lua_pushstring(L, evt.eventName.c_str());
    lua_rawget(L, -2);
    if (lua_isfunction(L, -1)) {
        lua_insert(L, -2);
        int nargs = 1;
        if (!evt.payload.empty()) {
            lua_pushstring(L, evt.payload.c_str());
            nargs = 2;
        }
        if (lua_pcall(L, nargs, 0, 0) != LUA_OK) {
            // An error raised by a UI event handler must not take the whole
            // application down: report it and keep the window usable.
            const char* message = lua_tostring(L, -1);
            std::string text = "winui: error in ";
            text += evt.eventName;
            text += " handler: ";
            text += message ? message : "(unknown error)";
            text += "\n";
            fwrite(text.c_str(), 1, text.size(), stderr);
            fflush(stderr);
            OutputDebugStringA(text.c_str());
            lua_pop(L, 1);
        }
    } else {
        lua_pop(L, 1);
        lua_pop(L, 1);
    }
}
