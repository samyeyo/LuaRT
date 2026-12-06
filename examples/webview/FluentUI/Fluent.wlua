--! luart-extensions
--
-- FluentUI application with LuaRT
-- Displays some system information using FluentUI design in a Webview
--

import ui, webview

sys.currentdir = sys.File(arg[0]).path

local win = ui.Window("FluentUI application with LuaRT", "fixed", 400, 150)
win:loadicon(sys.env.WINDIR.."/System32/shell32.dll", 278)
win.bgcolor = 0xFFFFFF

local wv = ui.Webview(win, 0, 46)
wv.align = "all"

local ram = "N/A"

local function postmemory()
    wv:postmessage('{ "id": "memorysize", "text": "'..ram..'"}', true)
end

local pipe = sys.Pipe('powershell -NoProfile -Command "(Get-CimInstance Win32_ComputerSystem).TotalPhysicalMemory"')
if pipe then
    pipe:read(10000).after = function(result)
        local bytes = result and result:match("(%d+)")
        ram = bytes and math.floor(tonumber(bytes) / 1000000000).." Gb" or "N/A"
        postmemory()
    end
end

function wv:onLoaded()
    postmemory()
    wv:postmessage('{ "id": "cpuname", "text": "${sys.registry.read("HKEY_LOCAL_MACHINE", "Hardware\\Description\\System\\CentralProcessor\\0", "ProcessorNameString")}" }', true)
    wv:postmessage(' {"show": true}')
    wv:postmessage('{ "id": "graphic", "text": "${sys.registry.read("HKEY_LOCAL_MACHINE", "SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion\\WinSAT", "PrimaryAdapterString") or "Not available"}" }', true)
    win:show()
    wv:show()
end

function wv:onReady()
    wv.statusbar = false
    wv.devtools = false
    wv.contextmenu = false
    wv.acceleratorkeys = false
    -- Add initialization JS script before any loaded page
    -- This JS script processes posted messages from Lua script
    wv:addinitscript([[
    window.chrome.webview.addEventListener('message', arg => {
        if ("id" in arg.data) {
            const item = document.getElementById(arg.data.id);
            item.innerHTML = arg.data.text;
        }
        if ("show" in arg.data) {
            document.body.style.visibility = "visible";
        }
    }); ]])
    wv.url = "file:///Fluent.html"
end

win:center()

await ui.task