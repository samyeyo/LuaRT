--! luart-extensions
-- A tiny four-function calculator. The button grid is written inline in XAML.

import winui

local xaml = [[
<StackPanel xmlns="http://schemas.microsoft.com/winfx/2006/xaml/presentation"
            xmlns:x="http://schemas.microsoft.com/winfx/2006/xaml"
            Spacing="8" Margin="20" Width="220">
    <TextBox x:Name="Display" Text="0" TextAlignment="Right" IsReadOnly="True" FontSize="24" />

    <StackPanel Orientation="Horizontal" Spacing="4">
        <Button x:Name="B7" Content="7" Width="48" />
        <Button x:Name="B8" Content="8" Width="48" />
        <Button x:Name="B9" Content="9" Width="48" />
        <Button x:Name="Div" Content="÷" Width="48" />
    </StackPanel>
    <StackPanel Orientation="Horizontal" Spacing="4">
        <Button x:Name="B4" Content="4" Width="48" />
        <Button x:Name="B5" Content="5" Width="48" />
        <Button x:Name="B6" Content="6" Width="48" />
        <Button x:Name="Mul" Content="×" Width="48" />
    </StackPanel>
    <StackPanel Orientation="Horizontal" Spacing="4">
        <Button x:Name="B1" Content="1" Width="48" />
        <Button x:Name="B2" Content="2" Width="48" />
        <Button x:Name="B3" Content="3" Width="48" />
        <Button x:Name="Sub" Content="−" Width="48" />
    </StackPanel>
    <StackPanel Orientation="Horizontal" Spacing="4">
        <Button x:Name="B0" Content="0" Width="48" />
        <Button x:Name="Dot" Content="." Width="48" />
        <Button x:Name="Eq" Content="=" Width="48" />
        <Button x:Name="Add" Content="+" Width="48" />
    </StackPanel>
    <Button x:Name="Clear" Content="Clear" HorizontalAlignment="Stretch" />
</StackPanel>
]]

local win = winui.Window {
    Title = "Calculator — LuaRT WinUI",
    Width = 280,
    Height = 300
}
win.Content = winui.Xaml(xaml)

local display = win.Widgets.Display
local clear = win.Widgets.Clear
local add = win.Widgets.Add
local sub = win.Widgets.Sub
local mul = win.Widgets.Mul
local div = win.Widgets.Div
local eq = win.Widgets.Eq
local dot = win.Widgets.Dot

local digits = {
    B0 = win.Widgets.B0, B1 = win.Widgets.B1, B2 = win.Widgets.B2,
    B3 = win.Widgets.B3, B4 = win.Widgets.B4, B5 = win.Widgets.B5,
    B6 = win.Widgets.B6, B7 = win.Widgets.B7, B8 = win.Widgets.B8,
    B9 = win.Widgets.B9,
}

local current = "0"
local stored = nil
local op = nil
local fresh = true

local function show(value)
    current = tostring(value)
    display.Text = current
end

local function pressDigit(d)
    if fresh then
        current = d
        fresh = false
    else
        current = (current == "0") and d or (current .. d)
    end
    display.Text = current
end

local function apply(a, b, operation)
    if operation == "add" then return a + b end
    if operation == "sub" then return a - b end
    if operation == "mul" then return a * b end
    if operation == "div" then return b ~= 0 and (a / b) or math.huge end
    return b
end

local function press(operation)
    local value = tonumber(current) or 0
    if op and not fresh then
        stored = apply(stored or 0, value, op)
        show(stored)
    else
        stored = value
    end
    op = operation
    fresh = true
end

function clear:Click()
    current, stored, op, fresh = "0", nil, nil, true
    show(0)
end

for name, button in pairs(digits) do
    button.Click = function()
        pressDigit(name:sub(2))
    end
end

dot.Click = function()
    if fresh then
        current, fresh = "0.", false
    elseif not current:find(".", 1, true) then
        current = current .. "."
    end
    display.Text = current
end

add.Click = function() press("add") end
sub.Click = function() press("sub") end
mul.Click = function() press("mul") end
div.Click = function() press("div") end

eq.Click = function()
    local value = tonumber(current) or 0
    if op then
        show(apply(stored or 0, value, op))
        stored, op = nil, nil
    end
    fresh = true
end

await winui.task
