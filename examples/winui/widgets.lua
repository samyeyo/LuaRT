--! luart-extensions
-- WinUI widget gallery: every control exposed by the winui module.
--
-- The left pane is a ListView used as a navigation menu (one unicode
-- emoticon per widget), the right pane shows the selected widget's demo.
-- Pages are built lazily the first time they are selected.

import winui

local imagePath = sys.File(arg[0]).path .. "..\\ui\\LuaRT.png"
local mediaPath = "https://test-videos.co.uk/vids/bigbuckbunny/mp4/h264/360/Big_Buck_Bunny_360_10s_1MB.mp4"

local win

-- Small helpers ---------------------------------------------------------

local function text(value, size)
    local block = winui.TextBlock { Text = value, FontSize = size or 14 }
    block.TextWrapping = "Wrap"
    return block
end

local function stack(props, children)
    local panel = winui.StackPanel(props or { Spacing = 12 })
    for _, child in ipairs(children or {}) do
        panel:Add(child)
    end
    return panel
end

local function page(title, description, body)
    local items = { text(title, 26), text(description, 14) }
    items[2].Opacity = 0.75
    if body then
        items[#items + 1] = body
    end
    return stack({ Spacing = 12, Margin = 24, MaxWidth = 720 }, items)
end

-- Widget demos ----------------------------------------------------------

local builders = {}

builders.AutoSuggestBox = function()
    local box = winui.AutoSuggestBox { PlaceholderText = "Search a LuaRT module", Width = 320 }
    box.Suggestions = { "canvas", "console", "crypto", "sqlite", "sys", "ui", "winui" }
    local status = text("Type a module name to see suggestions.")
    box.TextChanged = function()
        status.Text = "Text: " .. box.Text
    end
    box.QuerySubmitted = function()
        status.Text = "Query submitted: " .. box.Text
    end
    return page("AutoSuggestBox",
        "An editable text box with a list of suggestions.",
        stack({ Spacing = 10 }, { box, status }))
end

builders.BreadcrumbBar = function()
    local bar = winui.BreadcrumbBar {}
    bar.Width = 480
    bar.ItemsSource = { "Home", "Projects", "LuaRT", "examples", "winui" }
    local status = text("Click a crumb to fire ItemClicked.")
    bar.ItemClicked = function()
        status.Text = "ItemClicked event fired."
    end
    return page("BreadcrumbBar",
        "A horizontal trail of items, built from a Lua table.",
        stack({ Spacing = 10 }, { bar, status }))
end

builders.Button = function()
    local label = text("Clicks: 0")
    local button = winui.Button { Content = "Click me" }
    local count = 0
    button.Click = function()
        count = count + 1
        label.Text = "Clicks: " .. count
    end
    return page("Button",
        "The classic push button. Handlers are plain Lua functions assigned to Click.",
        stack({ Spacing = 10 }, { button, label }))
end

builders.CheckBox = function()
    local status = text("Checked")
    local box = winui.CheckBox { Content = "Enable notifications", IsChecked = true }
    box.Checked = function()
        status.Text = "Checked"
    end
    box.Unchecked = function()
        status.Text = "Unchecked"
    end
    return page("CheckBox",
        "A two or three state check box.",
        stack({ Spacing = 10 }, { box, status }))
end

builders.ComboBox = function()
    local combo = winui.Xaml([[
<ComboBox xmlns="http://schemas.microsoft.com/winfx/2006/xaml/presentation"
          xmlns:x="http://schemas.microsoft.com/winfx/2006/xaml"
          Header="Pick a fruit" Width="260">
    <ComboBoxItem Content="Apple"/>
    <ComboBoxItem Content="Banana"/>
    <ComboBoxItem Content="Cherry"/>
    <ComboBoxItem Content="Mango"/>
</ComboBox>
]])
    local fruits = { "Apple", "Banana", "Cherry", "Mango" }
    local status = text("Selected: Apple")
    combo.SelectedIndex = 0
    combo.SelectionChanged = function()
        local name = fruits[combo.SelectedIndex + 1]
        if name then
            status.Text = "Selected: " .. name
        end
    end
    return page("ComboBox",
        "A drop-down list of items. This one is declared in XAML and driven from Lua.",
        stack({ Spacing = 10 }, { combo, status }))
end

builders.ContentDialog = function()
    local dialog = winui.ContentDialog {
        Title = "A ContentDialog",
        Content = "Dialogs are created from Lua and shown with ShowAsync.",
        PrimaryButtonText = "Continue",
        SecondaryButtonText = "Details",
        CloseButtonText = "Dismiss",
        DefaultButton = "Primary"
    }
    local status = text("Open the dialog to try its buttons.")
    dialog.PrimaryButtonClick = function()
        status.Text = "Primary button clicked"
    end
    dialog.SecondaryButtonClick = function()
        status.Text = "Secondary button clicked"
    end
    dialog.CloseButtonClick = function()
        status.Text = "Close button clicked"
    end
    local button = winui.Button { Content = "Show ContentDialog" }
    button.Click = function()
        dialog:ShowAsync()
    end
    return page("ContentDialog",
        "A modal dialog with primary, secondary and close buttons.",
        stack({ Spacing = 10 }, { button, status }))
end

builders.Expander = function()
    local expander = winui.Expander { Header = "What is LuaRT?", IsExpanded = true }
    expander.Content = text("LuaRT is a modern Lua runtime for Windows, with a large set of native modules.")
    return page("Expander",
        "A collapsible container with a header and content.",
        stack({ Spacing = 10 }, { expander }))
end

builders.Flyout = function()
    local flyout = winui.Flyout {
        Content = stack({ Spacing = 6, Margin = 16 }, {
            text("This is a Flyout", 16),
            text("Flyouts are lightweight popups anchored to a control.")
        })
    }
    local button = winui.Button { Content = "Show Flyout" }
    button.Click = function()
        flyout:ShowAt(button)
    end
    return page("Flyout",
        "A popup with arbitrary content, shown with ShowAt.",
        stack({ Spacing = 10 }, { button }))
end

builders.GridView = function()
    local grid = winui.GridView { Height = 200, Width = 480 }
    grid.Items = { "Mango", "Pineapple", "Papaya", "Guava", "Lychee" }
    grid.SelectedIndex = 0
    local status = text("Selected: Mango")
    grid.SelectionChanged = function()
        status.Text = "Selected: " .. tostring(grid.SelectedItem)
    end
    return page("GridView",
        "A grid of items, selected with the mouse or the keyboard.",
        stack({ Spacing = 10 }, { grid, status }))
end

builders.Image = function()
    local picture = winui.Image { Source = imagePath, Width = 240, Height = 180, Stretch = "Uniform" }
    return page("Image",
        "Displays an image from a file path or an http(s) URL.",
        stack({ Spacing = 10 }, { picture, text("LuaRT logo, loaded from examples/ui/LuaRT.png.") }))
end

builders.InfoBadge = function()
    local badge = winui.InfoBadge { Value = 42 }
    local row = stack({ Orientation = "Horizontal", Spacing = 12 }, {
        badge,
        text("InfoBadge: a small notification counter.", 15)
    })
    return page("InfoBadge",
        "A compact badge for unread items or counts.",
        row)
end

builders.InfoBar = function()
    local bar = winui.InfoBar {
        Title = "Heads up",
        Message = "InfoBar shows informational, success, warning and error messages.",
        Severity = "Success",
        IsOpen = true
    }
    local warning = winui.InfoBar {
        Title = "Warning",
        Message = "This one has the Warning severity.",
        Severity = "Warning",
        IsOpen = true
    }
    return page("InfoBar",
        "An inline bar for important messages.",
        stack({ Spacing = 10 }, { bar, warning }))
end

builders.ItemsRepeater = function()
    local repeater = winui.ItemsRepeater {}
    repeater.Width = 400
    repeater.ItemTemplate = [[
<DataTemplate xmlns="http://schemas.microsoft.com/winfx/2006/xaml/presentation">
    <TextBlock Text="{Binding}" FontSize="15" Margin="0,4"/>
</DataTemplate>
]]
    repeater.ItemsSource = { "ItemsRepeater", "renders", "any", "Lua", "list" }
    return page("ItemsRepeater",
        "A flexible, template driven list. The template is a DataTemplate in XAML.",
        stack({ Spacing = 10 }, { repeater }))
end

builders.ListView = function()
    local list = winui.ListView { Height = 200, Width = 360 }
    list.Items = { "Mango", "Pineapple", "Papaya", "Guava" }
    list.SelectedIndex = 0
    local status = text("Selected: Mango")
    list.SelectionChanged = function()
        status.Text = "Selected: " .. tostring(list.SelectedItem)
    end
    return page("ListView",
        "A scrollable list of items with single or multiple selection.",
        stack({ Spacing = 10 }, { list, status }))
end

builders.MediaPlayerElement = function()
    local player = winui.MediaPlayerElement {
        Width = 520,
        Height = 300,
        AutoPlay = false,
        AreTransportControlsEnabled = true
    }
    player.Source = mediaPath
    return page("MediaPlayerElement",
        "A video player with transport controls. Point Source at a local file or an https URL.",
        stack({ Spacing = 10 }, {
            player,
            text("Sample video: Big Buck Bunny (10 s).")
        }))
end

builders.MenuFlyout = function()
    local control = winui.Xaml([[
<Button xmlns="http://schemas.microsoft.com/winfx/2006/xaml/presentation"
        xmlns:x="http://schemas.microsoft.com/winfx/2006/xaml"
        x:Name="FlyoutMenuButton" Content="Open a MenuFlyout">
    <Button.Flyout>
        <MenuFlyout>
            <MenuFlyoutItem Text="New"/>
            <MenuFlyoutItem Text="Open…"/>
            <MenuFlyoutItem Text="Save"/>
        </MenuFlyout>
    </Button.Flyout>
</Button>
]])
    return page("MenuFlyout",
        "A context menu attached to a control. Click the button to open it.",
        stack({ Spacing = 10 }, { control }))
end

builders.MenuFlyoutItem = function()
    local control = winui.Xaml([[
<SplitButton xmlns="http://schemas.microsoft.com/winfx/2006/xaml/presentation"
             xmlns:x="http://schemas.microsoft.com/winfx/2006/xaml"
             Content="Edit">
    <SplitButton.Flyout>
        <MenuFlyout>
            <MenuFlyoutItem Text="Copy"/>
            <MenuFlyoutItem Text="Paste"/>
            <MenuFlyoutItem Text="Delete"/>
        </MenuFlyout>
    </SplitButton.Flyout>
</SplitButton>
]])
    return page("MenuFlyoutItem",
        "The entries of a MenuFlyout. Open the drop-down to see them.",
        stack({ Spacing = 10 }, { control }))
end

builders.NavigationView = function()
    local control = winui.Xaml([[
<NavigationView xmlns="http://schemas.microsoft.com/winfx/2006/xaml/presentation"
                xmlns:x="http://schemas.microsoft.com/winfx/2006/xaml"
                Width="620" Height="340" PaneDisplayMode="Left"
                IsSettingsVisible="False" IsBackButtonVisible="Collapsed"
                PaneTitle="Gallery">
    <NavigationView.MenuItems>
        <NavigationViewItem Content="Home"/>
        <NavigationViewItem Content="Library"/>
        <NavigationViewItem Content="Settings"/>
    </NavigationView.MenuItems>
    <TextBlock Text="The NavigationView content area." FontSize="18" Margin="24"/>
</NavigationView>
]])
    return page("NavigationView",
        "A ready made side navigation container, declared in XAML.",
        stack({ Spacing = 10 }, { control }))
end

builders.NumberBox = function()
    local box = winui.NumberBox { Header = "Quantity", Value = 3, Minimum = 0, Maximum = 10, Width = 220 }
    local status = text("Value: 3")
    box.ValueChanged = function()
        status.Text = string.format("Value: %.0f", box.Value)
    end
    return page("NumberBox",
        "A numeric text box with optional spin buttons.",
        stack({ Spacing = 10 }, { box, status }))
end

builders.PasswordBox = function()
    local box = winui.PasswordBox { PlaceholderText = "Enter a password", Width = 300 }
    local status = text("Password length: 0")
    box.PasswordChanged = function()
        status.Text = "Password length: " .. #box.Password
    end
    return page("PasswordBox",
        "A text box that masks its content.",
        stack({ Spacing = 10 }, { box, status }))
end

builders.ProgressBar = function()
    local bar = winui.ProgressBar { Width = 420 }
    bar.Minimum = 0
    bar.Maximum = 100
    bar.Value = 60
    local button = winui.Button { Content = "Advance" }
    button.Click = function()
        bar.Value = bar.Value >= 100 and 0 or bar.Value + 10
    end
    return page("ProgressBar",
        "A horizontal bar that shows progress toward a maximum.",
        stack({ Spacing = 10 }, { bar, button }))
end

builders.ProgressRing = function()
    local ring = winui.ProgressRing { IsActive = true, Width = 48, Height = 48 }
    local toggle = winui.ToggleSwitch { Header = "Ring active", IsOn = true }
    toggle.Toggled = function()
        ring.IsActive = toggle.IsOn
    end
    return page("ProgressRing",
        "A circular activity indicator.",
        stack({ Spacing = 10 }, { ring, toggle }))
end

builders.RadioButton = function()
    local status = text("Selected: First")
    local first = winui.RadioButton { Content = "First", GroupName = "demo", IsChecked = true }
    local second = winui.RadioButton { Content = "Second", GroupName = "demo" }
    local third = winui.RadioButton { Content = "Third", GroupName = "demo" }
    first.Checked = function()
        status.Text = "Selected: First"
    end
    second.Checked = function()
        status.Text = "Selected: Second"
    end
    third.Checked = function()
        status.Text = "Selected: Third"
    end
    return page("RadioButton",
        "A mutually exclusive option, grouped by GroupName.",
        stack({ Spacing = 8 }, { first, second, third, status }))
end

builders.RichTextBlock = function()
    local block = winui.RichTextBlock {
        Text = "RichTextBlock can show longer, formatted text.\nIt wraps automatically and supports selection when enabled."
    }
    block.TextWrapping = "Wrap"
    block.IsTextSelectionEnabled = true
    return page("RichTextBlock",
        "A read-only text block for richer text content.",
        stack({ Spacing = 10 }, { block }))
end

builders.ScrollViewer = function()
    local viewer = winui.ScrollViewer { Height = 220, Width = 420, VerticalScrollBarVisibility = "Auto" }
    local lines = {}
    for index = 1, 30 do
        lines[index] = "Line " .. index .. " of the scrollable content."
    end
    viewer.Content = text(table.concat(lines, "\n"))
    return page("ScrollViewer",
        "A scrollable viewport around a single content element.",
        stack({ Spacing = 10 }, { viewer }))
end

builders.Slider = function()
    local slider = winui.Slider {
        Minimum = 0,
        Maximum = 100,
        Value = 40,
        StepFrequency = 1,
        Width = 320
    }
    local status = text("Value: 40")
    slider.ValueChanged = function()
        status.Text = string.format("Value: %.0f", slider.Value)
    end
    return page("Slider",
        "A horizontal track for picking a numeric value.",
        stack({ Spacing = 10 }, { slider, status }))
end

builders.SplitButton = function()
    local split = winui.Xaml([[
<SplitButton xmlns="http://schemas.microsoft.com/winfx/2006/xaml/presentation"
             xmlns:x="http://schemas.microsoft.com/winfx/2006/xaml"
             Content="Save">
    <SplitButton.Flyout>
        <MenuFlyout>
            <MenuFlyoutItem Text="Save as…"/>
            <MenuFlyoutItem Text="Save a copy"/>
        </MenuFlyout>
    </SplitButton.Flyout>
</SplitButton>
]])
    local status = text("Click the main part or open the drop-down.")
    split.Click = function()
        status.Text = "SplitButton main action clicked"
    end
    return page("SplitButton",
        "A button that combines a main action with a drop-down menu.",
        stack({ Spacing = 10 }, { split, status }))
end

builders.SplitView = function()
    local view = winui.Xaml([[
<SplitView xmlns="http://schemas.microsoft.com/winfx/2006/xaml/presentation"
           xmlns:x="http://schemas.microsoft.com/winfx/2006/xaml"
           IsPaneOpen="True" DisplayMode="Inline" OpenPaneLength="170"
           Height="220" Width="560">
    <SplitView.Pane>
        <StackPanel Spacing="8" Margin="12">
            <TextBlock Text="Pane" FontSize="16"/>
            <TextBlock Text="The collapsible left pane." FontSize="13" TextWrapping="Wrap"/>
        </StackPanel>
    </SplitView.Pane>
    <TextBlock Text="This is the SplitView content area." FontSize="16" Margin="16"/>
</SplitView>
]])
    return page("SplitView",
        "A container with a pane that can be opened, closed and displayed inline.",
        stack({ Spacing = 10 }, { view }))
end

builders.StackPanel = function()
    local horizontal = stack({ Orientation = "Horizontal", Spacing = 8 }, {
        winui.Button { Content = "One" },
        winui.Button { Content = "Two" },
        winui.Button { Content = "Three" }
    })
    local vertical = stack({ Spacing = 4 }, {
        text("StackPanel lays out its children in a row or a column."),
        text("Orientation and Spacing are regular Lua properties.")
    })
    return page("StackPanel",
        "A simple layout panel, used everywhere in this gallery.",
        stack({ Spacing = 14 }, { horizontal, vertical }))
end

builders.TeachingTip = function()
    local button = winui.Button { Content = "Show TeachingTip" }
    local tip = winui.TeachingTip {
        Title = "TeachingTip",
        Subtitle = "A lightweight popup",
        Content = text("TeachingTips can point at a specific control and offer an action."),
        ActionButtonContent = "Got it",
        CloseButtonContent = "Close"
    }
    tip.Target = button
    button.Click = function()
        tip.IsOpen = true
    end
    return page("TeachingTip",
        "A rich popup that teaches the user about a feature.",
        stack({ Spacing = 10 }, { button }))
end

builders.TextBlock = function()
    local small = text("A regular TextBlock.")
    local large = text("A larger TextBlock, 24 px.", 24)
    local aligned = text("This one is right aligned.", 14)
    aligned.TextAlignment = "Right"
    aligned.Width = 400
    return page("TextBlock",
        "Displays read-only text with font size, alignment and wrapping.",
        stack({ Spacing = 8 }, { small, large, aligned }))
end

builders.TextBox = function()
    local box = winui.TextBox { PlaceholderText = "Type your name", Width = 280 }
    local status = text("Press Enter or just type.")
    box.TextChanged = function()
        status.Text = "Hello, " .. box.Text
    end
    box.KeyDown = function(_, key)
        if key == "Enter" then
            status.Text = "Enter pressed: " .. box.Text
        end
    end
    return page("TextBox",
        "An editable single line text field.",
        stack({ Spacing = 10 }, { box, status }))
end

builders.ToggleButton = function()
    local status = text("Checked")
    local button = winui.ToggleButton { Content = "Toggle me", IsChecked = true }
    button.Checked = function()
        status.Text = "Checked"
    end
    button.Unchecked = function()
        status.Text = "Unchecked"
    end
    return page("ToggleButton",
        "A button that stays pressed when checked.",
        stack({ Spacing = 10 }, { button, status }))
end

builders.ToggleSwitch = function()
    local status = text("Wi-Fi is on")
    local switch = winui.ToggleSwitch { Header = "Wi-Fi", IsOn = true }
    switch.Toggled = function()
        status.Text = switch.IsOn and "Wi-Fi is on" or "Wi-Fi is off"
    end
    return page("ToggleSwitch",
        "A physical-switch style on/off control.",
        stack({ Spacing = 10 }, { switch, status }))
end

builders.TreeView = function()
    local control = winui.Xaml([[
<TreeView xmlns="http://schemas.microsoft.com/winfx/2006/xaml/presentation"
          xmlns:x="http://schemas.microsoft.com/winfx/2006/xaml"
          x:Name="FileTree" Width="360" Height="260" SelectionMode="Single">
    <TreeView.RootNodes>
        <TreeViewNode Content="Documents" IsExpanded="True">
            <TreeViewNode.Children>
                <TreeViewNode Content="resume.docx"/>
                <TreeViewNode Content="notes.txt"/>
            </TreeViewNode.Children>
        </TreeViewNode>
        <TreeViewNode Content="Pictures">
            <TreeViewNode.Children>
                <TreeViewNode Content="LuaRT.png"/>
            </TreeViewNode.Children>
        </TreeViewNode>
    </TreeView.RootNodes>
</TreeView>
]])
    return page("TreeView",
        "A hierarchical list of nodes that can be expanded and collapsed.",
        stack({ Spacing = 10 }, { control }))
end

builders.WebView2 = function()
    local view = winui.WebView2 { Width = 560, Height = 280 }
    view:EnsureCoreWebView2()
    view:NavigateToString([[
<!doctype html>
<html>
<head><meta charset="utf-8"><style>
body { font-family: 'Segoe UI', sans-serif; background: #202020; color: #f3f3f3; padding: 24px; }
h1 { font-size: 22px; }
code { color: #7fd6ff; }
</style></head>
<body>
    <h1>WebView2 🌐</h1>
    <p>This page is rendered by the embedded Edge engine.</p>
    <p>Use <code>await view:ExecuteScriptAsync("...")</code> to run JavaScript from Lua.</p>
</body>
</html>
]])
    return page("WebView2",
        "An embedded Chromium browser for web content.",
        stack({ Spacing = 10 }, { view }))
end

-- Navigation ------------------------------------------------------------

local entries = {
    { "🔍", "AutoSuggestBox", builders.AutoSuggestBox },
    { "🍞", "BreadcrumbBar", builders.BreadcrumbBar },
    { "🔘", "Button", builders.Button },
    { "☑️", "CheckBox", builders.CheckBox },
    { "🔽", "ComboBox", builders.ComboBox },
    { "💬", "ContentDialog", builders.ContentDialog },
    { "📂", "Expander", builders.Expander },
    { "🪟", "Flyout", builders.Flyout },
    { "🧱", "GridView", builders.GridView },
    { "🖼️", "Image", builders.Image },
    { "🔔", "InfoBadge", builders.InfoBadge },
    { "📣", "InfoBar", builders.InfoBar },
    { "♻️", "ItemsRepeater", builders.ItemsRepeater },
    { "📋", "ListView", builders.ListView },
    { "🎬", "MediaPlayerElement", builders.MediaPlayerElement },
    { "📃", "MenuFlyout", builders.MenuFlyout },
    { "📌", "MenuFlyoutItem", builders.MenuFlyoutItem },
    { "🗺️", "NavigationView", builders.NavigationView },
    { "🔢", "NumberBox", builders.NumberBox },
    { "🔑", "PasswordBox", builders.PasswordBox },
    { "📊", "ProgressBar", builders.ProgressBar },
    { "⏳", "ProgressRing", builders.ProgressRing },
    { "⚪", "RadioButton", builders.RadioButton },
    { "📝", "RichTextBlock", builders.RichTextBlock },
    { "📜", "ScrollViewer", builders.ScrollViewer },
    { "🎚️", "Slider", builders.Slider },
    { "🔀", "SplitButton", builders.SplitButton },
    { "↔️", "SplitView", builders.SplitView },
    { "🧱", "StackPanel", builders.StackPanel },
    { "💡", "TeachingTip", builders.TeachingTip },
    { "🔤", "TextBlock", builders.TextBlock },
    { "⌨️", "TextBox", builders.TextBox },
    { "🎛️", "ToggleButton", builders.ToggleButton },
    { "🔁", "ToggleSwitch", builders.ToggleSwitch },
    { "🌳", "TreeView", builders.TreeView },
    { "🌐", "WebView2", builders.WebView2 },
}

local shell = [[
<Grid xmlns="http://schemas.microsoft.com/winfx/2006/xaml/presentation"
      xmlns:x="http://schemas.microsoft.com/winfx/2006/xaml">
    <Grid.ColumnDefinitions>
        <ColumnDefinition Width="240"/>
        <ColumnDefinition Width="*"/>
    </Grid.ColumnDefinitions>
    <ListView x:Name="Nav" Grid.Column="0" Margin="8,12,0,12" FontSize="15"/>
    <ScrollViewer x:Name="Host" Grid.Column="1" VerticalScrollBarVisibility="Auto"/>
</Grid>
]]

win = winui.Window {
    Title = "Widget gallery — LuaRT WinUI",
    Width = 1000,
    Height = 720
}
win.Content = winui.Xaml(shell)

local nav = win.Widgets.Nav
local host = win.Widgets.Host

local labels = {}
for index, entry in ipairs(entries) do
    labels[index] = entry[1] .. "  " .. entry[2]
end

local pages = {}

local function show(index)
    local view = pages[index]
    if not view then
        view = entries[index][3]()
        pages[index] = view
    end
    host.Content = view
end

function nav:SelectionChanged()
    local index = nav.SelectedIndex
    if index >= 0 then
        show(index + 1)
    end
end

nav.Items = labels
nav.SelectedIndex = 0
show(1)

await winui.task
