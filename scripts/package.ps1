param(
    [string]$Config = "Release"
)

$ErrorActionPreference = "Stop"
$Root = Split-Path -Parent $PSScriptRoot
$BuildDir = Join-Path $Root "build"

cmake -S $Root -B $BuildDir -DCMAKE_BUILD_TYPE=$Config
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }

cmake --build $BuildDir --config $Config
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }

ctest --test-dir $BuildDir --build-config $Config --output-on-failure
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }

cmake --build $BuildDir --config $Config --target package
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }

Write-Host "Packages written under $BuildDir"
Get-ChildItem $BuildDir -Include *.exe,*.zip,*.msi | ForEach-Object { $_.FullName }
