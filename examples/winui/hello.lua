--! luart-extensions
-- Hello world: the smallest possible WinUI 3 app, with the layout embedded
-- as a Lua string (no .xaml file needed).

import winui

local xaml = [[
<StackPanel xmlns="http://schemas.microsoft.com/winfx/2006/xaml/presentation"
            xmlns:x="http://schemas.microsoft.com/winfx/2006/xaml"
            Spacing="12" Margin="24" HorizontalAlignment="Center" VerticalAlignment="Center">
    <TextBlock x:Name="Greeting" Text="Hello from LuaRT" FontSize="24" />
    <Button x:Name="GreetButton" Content="Greet me" Width="140" HorizontalAlignment="Center"/>
</StackPanel>
]]

local win = winui.Window {
    Title = "Hello — LuaRT WinUI",
    Width = 300,
    Height = 240
}
win.Content = winui.Xaml(xaml)

local greeting = win.Widgets.Greeting
local greetButton = win.Widgets.GreetButton

function greetButton:Click()
    greeting.Text = "Hello, world! 👋"
end

await winui.task
