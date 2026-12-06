--! luart-extensions
-- A tiny counter app. The UI is declared inline in a XAML string.

import winui

local xaml = [[
<StackPanel xmlns="http://schemas.microsoft.com/winfx/2006/xaml/presentation"
            xmlns:x="http://schemas.microsoft.com/winfx/2006/xaml"
            Spacing="12" Margin="24" Width="220">
    <TextBlock x:Name="Count" Text="0" FontSize="40" HorizontalAlignment="Center" />
    <StackPanel Orientation="Horizontal" Spacing="8" VerticalAlignment="Center" HorizontalAlignment="Center">
        <Button x:Name="Dec" Content="−" Width="60" />
        <Button x:Name="Inc" Content="+" Width="60" />
    </StackPanel>
    <Button x:Name="Reset" Content="Reset" HorizontalAlignment="Center" />
</StackPanel>
]]

local win = winui.Window {
    Title = "Counter — LuaRT WinUI",
    Width = 300,
    Height = 200
}
win.Content = winui.Xaml(xaml)

local label = win.Widgets.Count
local inc = win.Widgets.Inc
local dec = win.Widgets.Dec
local reset = win.Widgets.Reset

local count = 0

local function render()
    label.Text = tostring(count)
end

function inc:Click()
    count = count + 1
    render()
end

function dec:Click()
    count = count - 1
    render()
end

function reset:Click()
    count = 0
    render()
end

await winui.task
