--! luart-extensions
-- WinLab: loads the winlab.xaml layout and wires its controls from Lua.
--
-- Run with:  luart.exe examples\winui\winlab.lua

import winui

local xamlPath = sys.File(arg[0]).path .. "winlab.xaml"

local win = winui.Window {
    Title = "WinLab — LuaRT WinUI 🧪",
    Width = 560,
    Height = 620
}
win.Content = xamlPath

local nameBox = win.Widgets.NameBox
local greetButton = win.Widgets.GreetButton
local featureCheck = win.Widgets.FeatureCheck
local volumeSlider = win.Widgets.VolumeSlider
local optionCombo = win.Widgets.OptionCombo
local greeting = win.Widgets.GreetingText

local options = { "🍎 Option 1", "🍌 Option 2", "🍇 Option 3" }
local greeted = false

local function summary()
    return string.format(
        "Feature: %s · Volume: %.0f · %s",
        featureCheck.IsChecked and "✅ on" or "❌ off",
        volumeSlider.Value,
        options[optionCombo.SelectedIndex + 1] or "no option")
end

local function refresh()
    if not greeted then
        return
    end
    greeting.Text = "👋 Hello, " .. nameBox.Text .. "! " .. summary()
end

local function greet()
    local name = nameBox.Text
    if name == "" then
        win:Dialog {
            Title = "WinLab 🧪",
            Content = "🙈 Please enter a name first.",
            CloseButtonText = "OK"
        }
        return
    end
    greeted = true
    refresh()
    win:Dialog {
        Title = "👋 Hello, " .. name .. "!",
        Content = summary(),
        CloseButtonText = "Nice ✅"
    }
end

greetButton.Click = greet

nameBox.KeyDown = function(_, key)
    if key == "Enter" then
        greet()
    end
end

featureCheck.Checked = refresh
featureCheck.Unchecked = refresh
volumeSlider.ValueChanged = refresh
optionCombo.SelectionChanged = refresh

greeting.Text = "👋 Welcome to WinLab! Enter a name and press Greet Me."

await winui.task
