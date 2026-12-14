param(
    [string]$QtPrefix = "C:\Qt\6.8.3\msvc2022_64",
    [string]$BuildDir = "$PSScriptRoot\..\..\build-release",
    [string]$DistDir = "$PSScriptRoot\..\..\dist\windows"
)

$ErrorActionPreference = "Stop"
$RootDir = Resolve-Path "$PSScriptRoot\..\.."

# Ensure PKG_CONFIG_PATH or CMAKE_PREFIX_PATH includes your MSYS2/vcpkg libgphoto2 installation.
cmake -S $RootDir -B $BuildDir -G Ninja `
    -DCMAKE_BUILD_TYPE=Release `
    -DCMAKE_PREFIX_PATH=$QtPrefix

cmake --build $BuildDir
ctest --test-dir $BuildDir --output-on-failure

if (Test-Path $DistDir) {
    Remove-Item -Recurse -Force $DistDir
}
cmake --install $BuildDir --prefix $DistDir

$WinDeployQt = Join-Path $QtPrefix "bin\windeployqt.exe"
if (Test-Path $WinDeployQt) {
    & $WinDeployQt (Join-Path $DistDir "bin\open-remote-camera.exe")
}

Write-Host "Packaged Windows build at: $DistDir"
