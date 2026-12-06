#pragma once

#include <map>
#include <string>
#include <variant>
#include <luart.h>
#include <winrt/base.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/windows.foundation.h>
#include <chrono>
#include <functional>
#include <future>
#include <luart.h>


using namespace winrt;
using namespace std;
using namespace winrt::Windows::Foundation;


class ConfigTable {
public:
    using Value = variant<string, int, double, bool, hstring>;

    ConfigTable(lua_State* L, int index) : L(L) {
        if (lua_istable(L, index)) {
            if (index < 0)
                index = lua_gettop(L) + index + 1;
            lua_pushnil(L);
            while (lua_next(L, index) != 0) {
                if (lua_type(L, -2) == LUA_TSTRING) {
                    string key = lua_tostring(L, -2);
                    Value value;

                    switch (lua_type(L, -1)) {
                        case LUA_TSTRING: {
                            auto wstr = lua_towstring(L, -1);
                            wstring wcopy(wstr);
                            value = hstring(wcopy);
                            free(wstr);
                            break;
                        }
                        case LUA_TNUMBER:
                            if (lua_isinteger(L, -1))
                                value = static_cast<int>(lua_tointeger(L, -1));
                            else
                                value = static_cast<double>(lua_tonumber(L, -1));
                            break;
                        case LUA_TBOOLEAN:
                            value = static_cast<bool>(lua_toboolean(L, -1));
                            break;
                        default:
                            luaL_error(L, "Unsupported value type for key '%s'", key.c_str());
                            break;
                    }

                    data[key] = value;
                }
                lua_pop(L, 1);
            }
        }
    }

    template<typename T>
    T get(const string& key) const {
        auto it = data.find(key);
        if (it == data.end()) {
            luaL_error(L, "Missing required key '%s'", key.c_str());
        }
        if (!holds_alternative<T>(it->second)) {
            luaL_error(L, "Key '%s' has incorrect type", key.c_str());
        }
        return get<T>(it->second);
    }

    template<typename T>
    T get(const wstring& key) const {
        return get<T>(string(key.begin(), key.end()));
    }

    template<typename T>
    T get(const string& key, T defaultValue) const {
        auto it = data.find(key);
        if (it != data.end() && holds_alternative<T>(it->second)) {
            return std::get<T>(it->second);
        }
        return defaultValue;
    }

    template<typename T>
    T get(const wstring& key, T defaultValue) const {
        return get<T>(string(key.begin(), key.end()), defaultValue);
    }

    bool has(const string& key) const {
        return data.find(key) != data.end();
    }

private:
    lua_State* L;
    map<string, Value> data;
};

template<typename T>
struct AsyncOperation {
    IAsyncOperation<T> operation;
    function<int(lua_State*, T)> handler;
};

template<typename T>
int AsyncOperationContinue(lua_State* L, int status, lua_KContext ctx) {
  AsyncOperation<T>* context = reinterpret_cast<AsyncOperation<T>*>(ctx);
  int nresults = 1;
  
  switch (context->operation.Status()) {
    case AsyncStatus::Completed: {
      auto results = context->operation.GetResults();
      nresults = context->handler(L, results);
      break;
    }
    case AsyncStatus::Error: {
      HRESULT hr = context->operation.ErrorCode();
      lua_pushfstring(L, "Asynchronous operation failed: 0x%X", hr);
      delete context;
      return lua_error(L);
    }
  
    case AsyncStatus::Canceled:
      nresults = 0;
      break;

    default:
      return lua_yieldk(L, 0, ctx, AsyncOperationContinue<T>);
  }
  delete context;
  return nresults;
}  

template<typename T>
Task *lua_pushAsyncOperation(lua_State* L, IAsyncOperation<T> op, function<int(lua_State*, T)> handler) {
  auto* context = new AsyncOperation<T>{ op, handler };
  return lua_pushtask(L, AsyncOperationContinue<T>, reinterpret_cast<void*>(context), NULL);
};

template <typename TResult, typename TProgress>
struct AsyncOperationWithProgress {
    IAsyncOperationWithProgress<TResult, TProgress> operation;
    function<int(lua_State*, TResult)> handler;
    bool isobject;
    int ref;
    TProgress progress;
};

template <typename TResult, typename TProgress>
int AsyncOperationWithProgressContinue(lua_State* L, int status, lua_KContext ctx) {
  auto* context = reinterpret_cast<AsyncOperationWithProgress<TResult, TProgress>*>(ctx);
  int nresults = 1;
  
  switch (context->operation.Status()) {
    case AsyncStatus::Completed: {
      auto results = context->operation.GetResults();
      nresults = context->handler(L, results);
      break;
    }
    case AsyncStatus::Error: {
      HRESULT hr = context->operation.ErrorCode();
      lua_pushfstring(L, "Asynchronous operation failed: 0x%X", hr);
      delete context;
      return lua_error(L);
    }
  
    case AsyncStatus::Canceled:
      nresults = 0;
      break;

      case AsyncStatus::Started: {
        if (context->ref != LUA_NOREF) {
          if (context->isobject) {
            lua_rawgeti(L, LUA_REGISTRYINDEX, context->ref);
            lua_getfield(L, -1, "onProgress");
            lua_insert(L, -2);
          } else lua_rawgeti(L, LUA_REGISTRYINDEX, context->ref);
          lua_pushinteger(L, context->progress.BytesRetrieved);
          lua_pushinteger(L, context->progress.TotalBytesToRetrieve);
          if (lua_pcall(L, context->isobject + 2, 0, 0) != LUA_OK) {
            context->operation.Cancel();
            delete context;
            return lua_error(L);        
          }
        }
      }
      default:
      return lua_yieldk(L, 0, ctx, AsyncOperationWithProgressContinue<TResult, TProgress>);
  }
  delete context;
  return nresults;
}  

template<typename TResult, typename TProgress>
int lua_pushAsyncOperationWithProgress(lua_State* L, IAsyncOperationWithProgress<TResult, TProgress> op, function<int(lua_State*, TResult)> handler, int idx = 0) {
  bool isobject = false;
  int ref = LUA_NOREF;

  if (idx) {
    isobject = lua_istable(L, idx);
    lua_pushvalue(L, idx);
    ref = luaL_ref(L, LUA_REGISTRYINDEX);
  }
  auto* context = new AsyncOperationWithProgress<TResult, TProgress> { op, handler, isobject, ref, {} };
  context->operation.Progress([context](auto const& op, auto const& progress) {
    context->progress = progress;
  });
  return lua_pushtask(L, AsyncOperationWithProgressContinue<TResult, TProgress>, reinterpret_cast<void*>(context), NULL);
};

template<typename T>
T UIGetSync(std::function<T()> func) {
	// Staying on the UI thread is decided by thread id: relying on the
	// dispatcher lookup alone could enqueue work onto the calling thread and
	// then block waiting for it (see UISetSync below).
	if (App::IsUIThread())
		return func();

    auto promise = std::make_shared<std::promise<T>>();
    auto future = promise->get_future();
    if (!App::TryEnqueue([func, promise]() {
        try {
            promise->set_value(func());
        } catch (...) {
            promise->set_exception(std::current_exception());
        }
    }))
        throw std::runtime_error("WinUI application is not ready");

    if (future.wait_for(std::chrono::seconds(3)) != std::future_status::ready)
        throw std::runtime_error("WinUI dispatcher did not respond");
    return future.get();
}
inline void UISetSync(std::function<void()> func) {
    if (App::IsUIThread()) {
        func();
        return;
    }

    auto promise = std::make_shared<std::promise<void>>();
    auto future = promise->get_future();

    if (!App::TryEnqueue([func = std::move(func), promise]() mutable {
        try {
            func();
            promise->set_value();
        } catch (...) {
            promise->set_exception(std::current_exception());
        }
    }))
        throw std::runtime_error("WinUI application is not ready");

    if (future.wait_for(std::chrono::seconds(3)) != std::future_status::ready)
        throw std::runtime_error("WinUI dispatcher did not respond");
    future.get();
}


#define LUA_STRING_PROPERTY_GET(ctrl, name) LUA_PROPERTY_GET(ctrl, name) { \
	auto c = self(ctrl); \
	auto result = UIGetSync<std::string>([c]() { \
		return winrt::to_string(c->control.get().name()); \
	}); \
	lua_pushstring(L, result.c_str()); \
	return 1; \
}

#define LUA_STRING_PROPERTY_SET(ctrl, name) LUA_PROPERTY_SET(ctrl, name) { \
	auto c = self(ctrl); \
	wchar_t *str = lua_towstring(L, 2); \
	winrt::hstring name = winrt::to_hstring(str); \
	UISetSync([c, name]() {  \
		c->control.get().name(name); \
	});	\
	free(str); \
	return 0; \
}

#define LUA_BOOL_PROPERTY_GET(ctrl, name) LUA_PROPERTY_GET(ctrl, name) { \
	auto c = self(ctrl); \
	auto result = UIGetSync<bool>([c]() { \
		return c->control.get().name(); \
	}); \
	lua_pushboolean(L, result); \
	return 1; \
}

#define LUA_BOOL_PROPERTY_SET(ctrl, name)  LUA_PROPERTY_SET(ctrl, name) { \
	auto c = self(ctrl); \
	bool name = lua_toboolean(L, 2); \
	UISetSync([c, name]() {  \
		c->control.get().name(name); \
	});	\
	return 0; \
}