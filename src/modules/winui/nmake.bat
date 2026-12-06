@echo off
setlocal enabledelayedexpansion

@echo off
@chcp 65001 >nul 2>&1

if "%PLATFORM%"=="" (
    echo ** Unable to find Visual C/C++ and Windows SDK
    echo ** Please ensure you are running this script from a Visual Studio Developer Command Prompt.
    exit /b 1
)

if "%WindowsSdkDir%"=="" (
    echo ** Unable to find the Windows SDK
    echo ** Please ensure you are running this script from a Visual Studio Developer Command Prompt.
    exit /b 1
)

if "%MSVC_ARCH%"=="" set "MSVC_ARCH=%PLATFORM%"

if "%LUART_PATH%"=="" set "LUART_PATH=..\..\.."

if not exist "packages" mkdir packages

if not exist "packages/nuget.exe" (
    echo NuGet packet manager not found. Downloading...
	PowerShell -Command "Invoke-WebRequest -Uri https://dist.nuget.org/win-x86-commandline/latest/nuget.exe -OutFile packages/nuget.exe"
)

set OUTPUT_DIR=packages
set APPSDK=Microsoft.WindowsAppSDK
set CPPWINRT=Microsoft.Windows.CppWinRT
set WEBVIEW2=Microsoft.Web.WebView2

set "PACKAGE_PATH="
set "APPSDK_PATH="
set "CPPWINRT_PATH="
set "WEBVIEW2_PATH="
set "BOOTSTRAP_DLL="

call :check_package %APPSDK%
set "APPSDK_PATH=%PACKAGE_PATH%"

call :check_package %CPPWINRT%
set "CPPWINRT_PATH=%PACKAGE_PATH%"

call :check_package %WEBVIEW2%
set "WEBVIEW2_PATH=%PACKAGE_PATH%"

@REM The Windows App SDK 2.x is split across several packages (WinUI, Foundation,
@REM InteractiveExperiences, ...). Collect the include dirs, the winmd inputs for
@REM the C++/WinRT projections and the native lib dir from every installed part.
@REM The parent INCLUDE/LIB inherited from the Developer Command Prompt (and thus
@REM the installed Windows SDK) are kept and only extended.
for /d %%D in (%OUTPUT_DIR%\Microsoft.WindowsAppSDK*) do (
	if exist "%%~fD\include" set "INCLUDE=!INCLUDE!;%%~fD\include"
	if exist "%%~fD\lib\native\%MSVC_ARCH%\Microsoft.WindowsAppRuntime.lib" set "LIB=!LIB!;%%~fD\lib\native\%MSVC_ARCH%"
	if exist "%%~fD\metadata\*.winmd" set "CPPWINRT_INPUTS=!CPPWINRT_INPUTS! -in "%%~fD\metadata""
	for /d %%M in ("%%~fD\metadata\*") do (
		if exist "%%~fM\*.winmd" set "CPPWINRT_INPUTS=!CPPWINRT_INPUTS! -in "%%~fM""
	)
	if not defined BOOTSTRAP_DLL if exist "%%~fD\runtimes\win-%MSVC_ARCH%\native\Microsoft.WindowsAppRuntime.Bootstrap.dll" set "BOOTSTRAP_DLL=%%~fD\runtimes\win-%MSVC_ARCH%\native\Microsoft.WindowsAppRuntime.Bootstrap.dll"
)

if exist "%OUTPUT_DIR%\cppwinrt\winrt\Microsoft.UI.Xaml.h" (
    @REM echo WinRT headers installed
) else (
    echo Generating WinRT headers...
	"%CPPWINRT_PATH%\bin\cppwinrt.exe"!CPPWINRT_INPUTS! -in "%WEBVIEW2_PATH%\lib" -in "%WindowsSdkDir%UnionMetadata\%WindowsSDKVersion%\Windows.winmd" -out packages\cppwinrt
	if errorlevel 1 (
		echo ** Failed to generate the WinRT headers
		exit /b 1
	)
)

set "INCLUDE=%~dp0%OUTPUT_DIR%\cppwinrt;%INCLUDE%"

goto :done

:check_package
set "PACKAGE_DIR=%1%"
set "PACKAGE_PATH="
call :scan_package
if defined PACKAGE_PATH (
	@REM echo Package %PACKAGE_DIR% is installed
) else (
	echo Package %PACKAGE_DIR% not found. Installing...
	packages\nuget.exe install %PACKAGE_DIR% -OutputDirectory %OUTPUT_DIR% >nul
	call :scan_package
)
EXIT /b

@REM Select <PACKAGE_DIR>.<version> only, so that the sub-packages of a
@REM meta package (e.g. Microsoft.WindowsAppSDK.WinUI.2.7.0) are skipped.
:scan_package
set "PACKAGE_PATH="
for /d %%D in (%OUTPUT_DIR%\%PACKAGE_DIR%*) do (
	set "PACKAGE_SUFFIX=%%~nxD"
	set "PACKAGE_SUFFIX=!PACKAGE_SUFFIX:%PACKAGE_DIR%=!"
	for /f "delims=0123456789" %%A in ("!PACKAGE_SUFFIX!") do set "PACKAGE_REST=%%A"
	if "!PACKAGE_REST!"=="." set "PACKAGE_PATH=%%~fD"
)
EXIT /b

:done
@REM The Windows App SDK bootstrap DLL is required next to the module.
if defined BOOTSTRAP_DLL (
	copy /Y "!BOOTSTRAP_DLL!" Microsoft.WindowsAppRuntime.Bootstrap.dll >nul 2>&1
)

@REM WebView2's WinRT projection lives in the module folder, so embedded apps stay self-contained.
if exist "%WEBVIEW2_PATH%\runtimes\win-%MSVC_ARCH%\native_uap\Microsoft.Web.WebView2.Core.dll" (
	if not exist "%LUART_PATH%\modules\winui" mkdir "%LUART_PATH%\modules\winui" & copy /Y "%WEBVIEW2_PATH%\runtimes\win-%MSVC_ARCH%\native_uap\Microsoft.Web.WebView2.Core.dll" "%LUART_PATH%\modules\winui" >nul 2>&1
)

nmake.exe /nologo %1 LUART_PATH=%LUART_PATH% PLATFORM=%PLATFORM%
