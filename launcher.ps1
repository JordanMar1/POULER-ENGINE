param(
    [string]$Command = "all"
)

$NAME = "poulerEngine"

function Do-All {
    cmake .
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    cmake --build . --target $NAME --parallel
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
}

function Do-Clean {
    Remove-Item -Recurse -Force -ErrorAction SilentlyContinue ".cache", "CMakeFiles"
}

function Do-Fclean {
    Do-Clean
    Remove-Item -Recurse -Force -ErrorAction SilentlyContinue `
        "CMakeCache.txt", "Makefile", $NAME, "$NAME.exe", "binds.cfg",
        "cmake_install.cmake", "*.a", "_deps", "*.lnk", "include", "*.so"
    Clear-Host
}

function Get-SourceFiles {
    Get-ChildItem -Path src -Recurse -File -Include *.c, *.cpp, *.h, *.hpp
}

function Do-Format {
    Get-SourceFiles | ForEach-Object { clang-format -i $_.FullName }
}

function Do-CheckFormat {
    $failed = $false
    Get-SourceFiles | ForEach-Object {
        clang-format --dry-run --Werror $_.FullName
        if ($LASTEXITCODE -ne 0) { $failed = $true }
    }
    if ($failed) { exit 1 }
}

function Do-Re {
    Do-Fclean
    Do-All
}

function Do-Cppcheck {
    cppcheck --enable=warning,performance,portability `
        --suppress=missingIncludeSystem `
        @Includes `
        src/
}

function Do-DesktopApp {
    $here = (Get-Location).Path
    $startMenu = Join-Path $env:APPDATA "Microsoft\Windows\Start Menu\Programs"
    $shortcutPath = Join-Path $startMenu "POULER OR NOT.lnk"

    $shell = New-Object -ComObject WScript.Shell
    $shortcut = $shell.CreateShortcut($shortcutPath)
    $shortcut.TargetPath = Join-Path $here "$NAME.exe"
    $shortcut.WorkingDirectory = $here
    $icon = Join-Path $here "assets\icon.ico"
    if (Test-Path $icon) { $shortcut.IconLocation = $icon }

    $shortcut.Save()
}

switch ($Command) {
    { $_ -in "", "all" } { Do-DesktopApp; Do-All }
    "clean"        { Do-Clean }
    "fclean"       { Do-Fclean }
    "re"           { Do-Re }
    "format"       { Do-Format }
    "check"        { Do-CheckFormat; Do-Cppcheck }
    "app"          { Do-DesktopApp }
    "check-format" { Do-CheckFormat }
    default {
        Write-Host "Usage: .\build.ps1 {all|clean|fclean|re|format|check|check-format|app}"
        exit 1
    }
}
