# | winui module for LuaRT
# | Luart.org, Copyright (c) Tine Samir 2025.
# | See Copyright Notice in LICENSE.TXT
# |--------------------------------------------------------------
# | Makefile
# | Please set LUART_PATH to your LuaRT folder if autodetection fails
# |--------------------------------------------------------------
# | Usage (default release build)			 : make
# | Usage (debug build) 		  			 : make debug
# | Usage (clean all)	 				 	 : make clean
# |-------------------------------------------------------------
VERBOSE= >nul 2>&1

MODULE=		winui
VERSION=	0.5
SRC= 		src\winui.cpp src\window.cpp src\App.cpp src\Widget.cpp src\ObjectFactory.cpp src\AutoSuggestBox.cpp src\PasswordBox.cpp src\NumberBox.cpp src\Slider.cpp src\TextBlock.cpp src\RichTextBlock.cpp src\NavigationView.cpp src\InfoBadge.cpp src\InfoBar.cpp src\ListView.cpp src\GridView.cpp src\ScrollViewer.cpp src\ProgressBar.cpp src\ProgressRing.cpp src\Expander.cpp src\SplitView.cpp src\TeachingTip.cpp src\BreadcrumbBar.cpp src\ItemsRepeater.cpp src\TreeView.cpp src\ContentDialog.cpp src\Flyout.cpp src\MenuFlyout.cpp src\WebView2.cpp src\Button.cpp src\ToggleButton.cpp src\SplitButton.cpp src\MenuFlyoutItem.cpp src\RadioButton.cpp src\TextBox.cpp src\ToggleSwitch.cpp src\CheckBox.cpp src\ComboBox.cpp src\StackPanel.cpp src\Grid.cpp src\Border.cpp src\TabView.cpp src\CommandBar.cpp src\AppBarButton.cpp src\DatePicker.cpp src\TimePicker.cpp src\CalendarDatePicker.cpp src\Image.cpp src\MediaPlayerElement.cpp

CFLAGS = /nologo /EHsc /O1 /MD /Gy /GF /GR- /GS- /Oi /GA /Zc:inline  /Zc:threadSafeInit-  /d2FH4 /W3 /std:c++20 /DWIN32 /D_WINDOWS /DDISABLE_XAML_GENERATED_MAIN /D_UNICODE /DUNICODE /DWINAPI_FAMILY=WINAPI_FAMILY_DESKTOP_APP /I"$(LUART_PATH)\include"
LUALIB= "$(LUART_PATH)\lib\lua55.lib"

!if "$(BUILD)" == "debug"
CFLAGS = /DLUA_BUILD_AS_DLL /DLUA_COMPAT_5_3 /DLUA_ARCH=\"$(_ARCH)\" /DLUART_MINOR=$(LUART_MINOR) /DLUART_MAJOR=$(LUART_MAJOR) /DLUART_RELEASE=$(LUART_RELEASE) /Z7 $(CFLAGS)
LDFLAGS= /nologo /DEBUG
MODNAME=$(MODULE)
PCHFILE=winui-debug.pch
HEADEROBJ=winui-debug_headers.obj
VERBOSE=
PROGRESS=
!else
!if "$(BUILD)" == "static"
LUALIB= "$(LUART_PATH)\lib\lua55-static.lib"
CFLAGS = /DEBUG:NO /Gw /GL /DRTSTATIC /DLUA_BUILD_AS_DLL /DLUA_COMPAT_5_3 /DLUA_ARCH=\"$(_ARCH)\" /DLUART_MINOR=$(LUART_MINOR) /DLUART_MAJOR=$(LUART_MAJOR) /DLUART_RELEASE=$(LUART_RELEASE) $(CFLAGS)
LDFLAGS= /nologo /ignore:4217 /OPT:REF /OPT:ICF /LTCG /NODEFAULTLIB:libcmt /INCREMENTAL:NO
MODNAME=$(MODULE)-static
PCHFILE=winui-static.pch
HEADEROBJ=winui-static_headers.obj
!else
CFLAGS = /DEBUG:NO /Gw /GL /DLUA_BUILD_AS_DLL /DLUA_COMPAT_5_3 /DLUA_ARCH=\"$(_ARCH)\" /DLUART_MINOR=$(LUART_MINOR) /DLUART_MAJOR=$(LUART_MAJOR) /DLUART_RELEASE=$(LUART_RELEASE) $(CFLAGS)
LDFLAGS= /nologo /OPT:REF /OPT:ICF /LTCG /INCREMENTAL:NO
MODNAME=$(MODULE)
PCHFILE=winui-release.pch
HEADEROBJ=winui-release_headers.obj
!endif
PROGRESS= "■"
!endif

RM= del /Q
CP= copy /Y
LD= link.exe

LIBS = $(LUALIB) runtimeobject.lib oleaut32.lib ole32.lib gdi32.lib user32.lib kernel32.lib Microsoft.WindowsAppRuntime.lib comctl32.lib

all: infomodule $(HEADEROBJ) resource $(MODNAME).dll done

static: 
	@$(MAKE) /nologo "BUILD=static"

debug:
	@$(MAKE) /nologo "BUILD=debug"

setup: all
	@-signtool sign /sha1 "4b47f71722cd511bc491e11f5a4130cb779f98f6" /tr http://time.certum.pl /td sha256  /fd sha256 /v $(LUART_PATH)\modules\$(MODULE)\$(MODULE).dll $(LUART_PATH)\modules\$(MODULE)\$(MODULE)-static.dll $(VERBOSE)

infomodule: 
	@chcp 65001 >nul 2>&1
!if "$(BUILD)" != "static"
	@cmd /c echo.
	@echo|set /p dummy="▸  Building module $(MODNAME) $(VERSION)	  "
!endif

$(MODNAME).dll: $(SRC) $(HEADEROBJ)
	@$(CC) /Yu"pch.h" /Fp"$(PCHFILE)" $(CFLAGS) $(SRC) /Fosrc\ /c $(VERBOSE)
	@echo|set /p dummy=$(PROGRESS)
	@$(LD) /DLL $(LDFLAGS) $(HEADEROBJ) src\*.obj resource.res $(LIBS) /OUT:$@ $(VERBOSE)
	@echo|set /p dummy=$(PROGRESS)
	@-mkdir $(LUART_PATH)\modules\$(MODULE) >nul 2>&1
	@$(CP) $@ $(LUART_PATH)\modules\$(MODULE) >nul 2>&1
	@$(RM) src\*.obj
!if "$(BUILD)" != "static" && "$(BUILD)" != "debug"
	@$(MAKE) /nologo static
!endif

done:
!if "$(BUILD)" != "static"
	@$(CP) Microsoft.WindowsAppRuntime.Bootstrap.dll $(LUART_PATH)\modules\$(MODULE) >nul 2>&1
	@echo ✓
!endif

clean: 
	@chcp 65001 >nul 2>&1
	@echo|set /p dummy="▸  Cleaning $(MODULE) module... "
	@-$(RM) $(MODULE)*.* >nul 2>&1
	@-$(RM) src\*.obj >nul 2>&1
	@-$(RM) *.res >nul 2>&1
	@-$(RM) winui-*.pch >nul 2>&1
	@-$(RM) winui-*_headers.obj >nul 2>&1
	@echo ✓
	@-$(RM) $(LUART_PATH)\modules\$(MODULE)\$(MODULE).dll >nul 2>&1
	@-$(RM) $(LUART_PATH)\modules\$(MODULE)\$(MODULE)-static.dll >nul 2>&1
	@-$(RM) $(LUART_PATH)\modules\$(MODULE)\Microsoft.WindowsAppRuntime.Bootstrap.dll >nul 2>&1
	@-rmdir /S /Q $(LUART_PATH)\modules\$(MODULE) >nul 2>&1 

cleanall: clean

resource: resources.rc
	@-rc /fo .\\resource.res /r /v resources.rc $(VERBOSE)

$(HEADEROBJ): src\pch.h Makefile
	@chcp 65001 >nul 2>&1
	@$(CC) /c $(CFLAGS) /Yc"pch.h" /Fp"$(PCHFILE)" src\headers.cpp /Fo$(HEADEROBJ) $(VERBOSE)