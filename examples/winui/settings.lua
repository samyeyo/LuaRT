--! luart-extensions
-- Settings: a Windows 11 style preferences page.
-- Every row uses a Segoe Fluent Icons glyph, and the controls are driven
-- from Lua just like the preferences example.

import winui

local xaml = [[
<ScrollViewer xmlns="http://schemas.microsoft.com/winfx/2006/xaml/presentation"
              xmlns:x="http://schemas.microsoft.com/winfx/2006/xaml"
              VerticalScrollBarVisibility="Auto"
              HorizontalScrollBarVisibility="Disabled">
<StackPanel Padding="28" Spacing="12">

    <!-- Header -->
    <StackPanel Orientation="Horizontal" Spacing="14">
        <Border Width="46" Height="46" CornerRadius="23" Background="#223A86FF">
            <FontIcon Glyph="&#xE713;" FontFamily="Segoe Fluent Icons"
                      FontSize="22" Foreground="#FF3A86FF"/>
        </Border>
        <StackPanel Spacing="2" VerticalAlignment="Center">
            <TextBlock Text="Settings" FontSize="26" FontWeight="SemiBold"/>
            <TextBlock Text="Personalise your experience ✨" FontSize="13" Opacity="0.65"/>
        </StackPanel>
    </StackPanel>

    <!-- Appearance -->
    <TextBlock Text="APPEARANCE" FontSize="12" FontWeight="SemiBold"
               Opacity="0.6" Margin="2,10,0,0"/>
    <Border Background="#0F808080" CornerRadius="8" Padding="14">
        <Grid>
            <Grid.ColumnDefinitions>
                <ColumnDefinition Width="Auto"/>
                <ColumnDefinition Width="*"/>
                <ColumnDefinition Width="Auto"/>
            </Grid.ColumnDefinitions>
            <FontIcon Glyph="&#xE706;" FontFamily="Segoe Fluent Icons"
                      FontSize="18" Foreground="#FF3A86FF" VerticalAlignment="Center"/>
            <StackPanel Grid.Column="1" Margin="14,0" Spacing="2" VerticalAlignment="Center">
                <TextBlock Text="Theme" FontSize="15"/>
                <TextBlock Text="Light, dark or follow Windows" FontSize="12" Opacity="0.6"/>
            </StackPanel>
            <ComboBox x:Name="ThemeCombo" Grid.Column="2" Width="152"
                      SelectedIndex="2" VerticalAlignment="Center">
                <ComboBoxItem Content="☀️ Light"/>
                <ComboBoxItem Content="🌙 Dark"/>
                <ComboBoxItem Content="🖥️ System"/>
            </ComboBox>
        </Grid>
    </Border>

    <!-- Focus -->
    <TextBlock Text="FOCUS" FontSize="12" FontWeight="SemiBold"
               Opacity="0.6" Margin="2,10,0,0"/>
    <Border Background="#0F808080" CornerRadius="8" Padding="14">
        <Grid>
            <Grid.ColumnDefinitions>
                <ColumnDefinition Width="Auto"/>
                <ColumnDefinition Width="*"/>
                <ColumnDefinition Width="Auto"/>
            </Grid.ColumnDefinitions>
            <FontIcon Glyph="&#xE708;" FontFamily="Segoe Fluent Icons"
                      FontSize="18" Foreground="#FF3A86FF" VerticalAlignment="Center"/>
            <StackPanel Grid.Column="1" Margin="14,0" Spacing="2" VerticalAlignment="Center">
                <TextBlock Text="Do not disturb" FontSize="15"/>
                <TextBlock Text="Silence notifications while you work" FontSize="12" Opacity="0.6"/>
            </StackPanel>
            <ToggleSwitch x:Name="DndSwitch" Grid.Column="2" OffContent="" OnContent=""
                          VerticalAlignment="Center"/>
        </Grid>
    </Border>

    <!-- Sound -->
    <TextBlock Text="SOUND" FontSize="12" FontWeight="SemiBold"
               Opacity="0.6" Margin="2,10,0,0"/>
    <Border Background="#0F808080" CornerRadius="8" Padding="14">
        <Grid>
            <Grid.ColumnDefinitions>
                <ColumnDefinition Width="Auto"/>
                <ColumnDefinition Width="*"/>
                <ColumnDefinition Width="Auto"/>
            </Grid.ColumnDefinitions>
            <FontIcon Glyph="&#xE767;" FontFamily="Segoe Fluent Icons"
                      FontSize="18" Foreground="#FF3A86FF" VerticalAlignment="Center"/>
            <StackPanel Grid.Column="1" Margin="14,0" Spacing="2" VerticalAlignment="Center">
                <TextBlock Text="Volume" FontSize="15"/>
                <TextBlock Text="System sounds and media" FontSize="12" Opacity="0.6"/>
            </StackPanel>
            <Slider x:Name="VolumeSlider" Grid.Column="2" Width="160" Minimum="0"
                    Maximum="100" Value="60" StepFrequency="1" VerticalAlignment="Center"/>
        </Grid>
    </Border>

    <!-- Connectivity -->
    <TextBlock Text="CONNECTIVITY" FontSize="12" FontWeight="SemiBold"
               Opacity="0.6" Margin="2,10,0,0"/>
    <Border Background="#0F808080" CornerRadius="8" Padding="14">
        <Grid>
            <Grid.ColumnDefinitions>
                <ColumnDefinition Width="Auto"/>
                <ColumnDefinition Width="*"/>
                <ColumnDefinition Width="Auto"/>
            </Grid.ColumnDefinitions>
            <FontIcon Glyph="&#xE701;" FontFamily="Segoe Fluent Icons"
                      FontSize="18" Foreground="#FF3A86FF" VerticalAlignment="Center"/>
            <StackPanel Grid.Column="1" Margin="14,0" Spacing="2" VerticalAlignment="Center">
                <TextBlock Text="Wi-Fi" FontSize="15"/>
                <TextBlock Text="Connect to available networks" FontSize="12" Opacity="0.6"/>
            </StackPanel>
            <ToggleSwitch x:Name="WifiSwitch" Grid.Column="2" OffContent="" OnContent=""
                          IsOn="True" VerticalAlignment="Center"/>
        </Grid>
    </Border>
    <Border Background="#0F808080" CornerRadius="8" Padding="14">
        <Grid>
            <Grid.ColumnDefinitions>
                <ColumnDefinition Width="Auto"/>
                <ColumnDefinition Width="*"/>
                <ColumnDefinition Width="Auto"/>
            </Grid.ColumnDefinitions>
            <FontIcon Glyph="&#xE702;" FontFamily="Segoe Fluent Icons"
                      FontSize="18" Foreground="#FF3A86FF" VerticalAlignment="Center"/>
            <StackPanel Grid.Column="1" Margin="14,0" Spacing="2" VerticalAlignment="Center">
                <TextBlock Text="Bluetooth" FontSize="15"/>
                <TextBlock Text="Pair mice, keyboards and headphones" FontSize="12" Opacity="0.6"/>
            </StackPanel>
            <ToggleSwitch x:Name="BluetoothSwitch" Grid.Column="2" OffContent="" OnContent=""
                          VerticalAlignment="Center"/>
        </Grid>
    </Border>

    <!-- Security -->
    <TextBlock Text="SECURITY" FontSize="12" FontWeight="SemiBold"
               Opacity="0.6" Margin="2,10,0,0"/>
    <Border Background="#0F808080" CornerRadius="8" Padding="14">
        <Grid>
            <Grid.ColumnDefinitions>
                <ColumnDefinition Width="Auto"/>
                <ColumnDefinition Width="*"/>
                <ColumnDefinition Width="Auto"/>
            </Grid.ColumnDefinitions>
            <FontIcon Glyph="&#xE72E;" FontFamily="Segoe Fluent Icons"
                      FontSize="18" Foreground="#FF3A86FF" VerticalAlignment="Center"/>
            <StackPanel Grid.Column="1" Margin="14,0" Spacing="2" VerticalAlignment="Center">
                <TextBlock Text="Require sign-in" FontSize="15"/>
                <TextBlock Text="Ask for Windows Hello when you return" FontSize="12" Opacity="0.6"/>
            </StackPanel>
            <ToggleSwitch x:Name="SignInSwitch" Grid.Column="2" OffContent="" OnContent=""
                          IsOn="True" VerticalAlignment="Center"/>
        </Grid>
    </Border>

    <!-- Footer -->
    <InfoBar x:Name="Status" IsOpen="True" Severity="Success"
             Title="Live settings"
             Message="Every change below is applied immediately. ✅" Margin="0,8,0,0"/>
    <TextBlock x:Name="Details" TextWrapping="Wrap" FontSize="13" Opacity="0.75"/>
    <Button x:Name="ResetButton" HorizontalAlignment="Left">
        <StackPanel Orientation="Horizontal" Spacing="8">
            <FontIcon Glyph="&#xE72C;" FontFamily="Segoe Fluent Icons" FontSize="14"/>
            <TextBlock Text="Reset to defaults"/>
        </StackPanel>
    </Button>
</StackPanel>
</ScrollViewer>
]]

local win = winui.Window {
    Title = "Settings — LuaRT WinUI ⚙️",
    Width = 580,
    Height = 640
}
win.Content = xaml

local themeCombo = win.Widgets.ThemeCombo
local dndSwitch = win.Widgets.DndSwitch
local volumeSlider = win.Widgets.VolumeSlider
local wifiSwitch = win.Widgets.WifiSwitch
local bluetoothSwitch = win.Widgets.BluetoothSwitch
local signInSwitch = win.Widgets.SignInSwitch
local details = win.Widgets.Details
local resetButton = win.Widgets.ResetButton

local themeLabels = { "☀️ Light", "🌙 Dark", "🖥️ System" }
local themeNames = { "Light", "Dark", "Default" }

local function state(value)
    return value and "on ✅" or "off ❌"
end

local function refresh()
    details.Text = table.concat({
        "Theme: " .. themeLabels[themeCombo.SelectedIndex + 1],
        "Do not disturb: " .. state(dndSwitch.IsOn),
        "Volume: " .. string.format("%.0f 🔊", volumeSlider.Value),
        "Wi-Fi: " .. state(wifiSwitch.IsOn),
        "Bluetooth: " .. state(bluetoothSwitch.IsOn),
        "Require sign-in: " .. state(signInSwitch.IsOn)
    }, "  ·  ")
end

themeCombo.SelectionChanged = function()
    win.Theme = themeNames[themeCombo.SelectedIndex + 1]
    refresh()
end

dndSwitch.Toggled = refresh
volumeSlider.ValueChanged = refresh
wifiSwitch.Toggled = refresh
bluetoothSwitch.Toggled = refresh
signInSwitch.Toggled = refresh

resetButton.Click = function()
    themeCombo.SelectedIndex = 2
    win.Theme = "Default"
    dndSwitch.IsOn = false
    volumeSlider.Value = 60
    wifiSwitch.IsOn = true
    bluetoothSwitch.IsOn = false
    signInSwitch.IsOn = true
    refresh()
end

refresh()

await winui.task
