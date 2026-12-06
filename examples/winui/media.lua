--! luart-extensions
-- Media demo: a full-window MediaPlayerElement configured from Lua.
-- Point `mediaPath` at a file on your machine (or use an http(s) URL).

import winui

local mediaPath = "https://test-videos.co.uk/vids/bigbuckbunny/mp4/h264/360/Big_Buck_Bunny_360_10s_1MB.mp4"   -- or an https:// URL

local xaml = [[
<!-- The player is the whole window content, and Stretch makes the video
     cover that surface (also in fullscreen) instead of leaving black bars. -->
<MediaPlayerElement xmlns="http://schemas.microsoft.com/winfx/2006/xaml/presentation"
      xmlns:x="http://schemas.microsoft.com/winfx/2006/xaml" x:Name="Player"
      AreTransportControlsEnabled="True" AutoPlay="False" Stretch="UniformToFill" />
]]

local win = winui.Window {
    Title = "Media — LuaRT WinUI",
    Width = 640,
    Height = 340
}
win.Content = winui.Xaml(xaml)

local player = win.Widgets.Player
player.Source = mediaPath
player.AutoHide = true   -- playback controls stay hidden, a click on the video brings them up

function player:MediaOpened()
    print("Media opened")
end

function player:MediaFailed()
    print("Media failed to load (check the path)")
end

-- Double click the video to toggle fullscreen.
function player:DoubleTapped()
    win.FullScreen = not win.FullScreen
end

await winui.task
