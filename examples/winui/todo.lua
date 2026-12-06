--! luart-extensions
-- A tiny to-do list. Items are kept in a Lua table and rendered into a ListView.

import winui

local xaml = [[
<StackPanel xmlns="http://schemas.microsoft.com/winfx/2006/xaml/presentation"
            xmlns:x="http://schemas.microsoft.com/winfx/2006/xaml"
            Spacing="12" Margin="24" Width="340">
    <TextBlock Text="To-do" FontSize="24" FontWeight="SemiBold" />
    <StackPanel Orientation="Horizontal" Spacing="8">
        <TextBox x:Name="TaskBox" PlaceholderText="What needs doing?" Width="240" />
        <Button x:Name="AddButton" Content="Add" />
    </StackPanel>
    <ListView x:Name="Tasks" Height="220" />
</StackPanel>
]]

local win = winui.Window {
    Title = "To-do — LuaRT WinUI",
    Width = 460,
    Height = 440
}
win.Content = winui.Xaml(xaml)

local list = win.Widgets.Tasks
local box = win.Widgets.TaskBox
local addButton = win.Widgets.AddButton

local tasks = {}

local function refresh()
    list.Items = tasks
end

local function addTask()
    local text = box.Text
    if text and text ~= "" then
        table.insert(tasks, "📝 " .. text)
        box.Text = ""
        refresh()
    end
end

function addButton:Click()
    addTask()
end

-- Pressing Enter in the text box also adds the task.
function box:KeyDown(key)
    if key == "Enter" then
        addTask()
    end
end

refresh()

await winui.task
