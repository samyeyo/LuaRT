--! luart-extensions
-- A small settings-style form showing CheckBox, ToggleSwitch and Slider,
-- with a TextBlock summary that updates from the event handlers.

import winui

local xaml = [[
<StackPanel xmlns="http://schemas.microsoft.com/winfx/2006/xaml/presentation"
            xmlns:x="http://schemas.microsoft.com/winfx/2006/xaml"
            Spacing="12" Margin="24" Width="340">
    <TextBlock Text="Preferences" FontSize="24" FontWeight="SemiBold" />
    <CheckBox x:Name="Notifications" Content="Enable notifications" IsChecked="True" />
    <ToggleSwitch x:Name="DarkMode" Header="Dark mode" IsOn="False" />
    <TextBlock Text="Volume" />
    <Slider x:Name="Volume" Minimum="0" Maximum="100" Value="50" />
    <TextBlock x:Name="Summary" TextWrapping="Wrap" Foreground="#596579" />
</StackPanel>
]]

local win = winui.Window {
    Title = "Preferences — LuaRT WinUI",
    Width = 400,
    Height = 340
}
win.Content = winui.Xaml(xaml)

local notifications = win.Widgets.Notifications
local darkMode = win.Widgets.DarkMode
local volume = win.Widgets.Volume
local summary = win.Widgets.Summary

local function render()
    summary.Text = string.format(
        "Notifications: %s\nDark mode: %s\nVolume: %d",
        notifications.IsChecked and "on" or "off",
        darkMode.IsOn and "on" or "off",
        volume.Value)
end

function notifications:Checked() render() end
function notifications:Unchecked() render() end
function darkMode:Toggled() render(); win.Theme = darkMode.IsOn and "Dark" or "Light" end
function volume:ValueChanged() render() end

render()

await winui.task
