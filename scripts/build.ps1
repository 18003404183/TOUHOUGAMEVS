param(
    [ValidateSet('Debug', 'Release')]
    [string]$Configuration = 'Release',
    [switch]$Package
)
$ErrorActionPreference = 'Stop'
$projectRoot = Split-Path $PSScriptRoot -Parent
$buildDirectory = Join-Path $projectRoot 'build/windows'
$vcpkgDirectory = Join-Path $projectRoot '.tools/vcpkg'
$toolRevision = (Get-Content (Join-Path $projectRoot 'cmake/vcpkg-tool-revision.txt') -Raw).Trim()
$bootstrapMarker = Join-Path $projectRoot '.tools/vcpkg-bootstrap-revision.txt'
$baseline = (Get-Content (Join-Path $projectRoot 'vcpkg.json') -Raw | ConvertFrom-Json).'builtin-baseline'

function Invoke-Checked {
    param([string]$Program, [string[]]$Arguments)
    & $Program @Arguments
    if ($LASTEXITCODE -ne 0) { throw "$Program failed with exit code $LASTEXITCODE" }
}

if ($Package -and $Configuration -ne 'Release') {
    throw 'Distribution packages must use Release configuration.'
}
foreach ($program in @('git', 'cmake', 'cpack')) {
    Get-Command $program -ErrorAction Stop | Out-Null
}
$cmakeVersionOutput = & cmake --version
if ($LASTEXITCODE -ne 0 -or ($cmakeVersionOutput -join "`n") -notmatch 'cmake version (\d+\.\d+\.\d+)') {
    throw 'Unable to determine the installed CMake version.'
}
if ([version]$Matches[1] -lt [version]'3.30.1') {
    throw 'CMake 3.30.1 or newer is required. Update CMake in PATH before building.'
}
if (-not (Test-Path (Join-Path $vcpkgDirectory '.git'))) {
    if (Test-Path $vcpkgDirectory) { throw "Incomplete vcpkg checkout at $vcpkgDirectory. Move it aside and retry." }
    Invoke-Checked 'git' @('init', $vcpkgDirectory)
    Invoke-Checked 'git' @('-C', $vcpkgDirectory, 'remote', 'add', 'origin', 'https://github.com/microsoft/vcpkg.git')
    Invoke-Checked 'git' @('-C', $vcpkgDirectory, 'fetch', '--depth', '1', 'origin', $toolRevision)
    Invoke-Checked 'git' @('-C', $vcpkgDirectory, 'fetch', '--depth', '1', 'origin', $baseline)
    Invoke-Checked 'git' @('-C', $vcpkgDirectory, 'checkout', '--detach', $toolRevision)
}
$actualBaseline = & git -C $vcpkgDirectory rev-parse HEAD
if ($LASTEXITCODE -ne 0 -or $actualBaseline.Trim() -ne $toolRevision) {
    throw 'The local .tools/vcpkg revision does not match cmake/vcpkg-tool-revision.txt. Move .tools/vcpkg aside and retry.'
}
if (-not (Test-Path (Join-Path $vcpkgDirectory 'vcpkg.exe')) -or
    -not (Test-Path $bootstrapMarker) -or (Get-Content $bootstrapMarker -Raw).Trim() -ne $toolRevision) {
    Invoke-Checked (Join-Path $vcpkgDirectory 'bootstrap-vcpkg.bat') @('-disableMetrics')
    Set-Content -LiteralPath $bootstrapMarker -Value $toolRevision -Encoding ascii
}
Push-Location $projectRoot
try {
    Invoke-Checked 'cmake' @('--preset', 'windows')
    Invoke-Checked 'cmake' @('--build', '--preset', "windows-$($Configuration.ToLowerInvariant())", '--parallel')
    if ($Package) {
        Invoke-Checked 'cpack' @('--config', (Join-Path $buildDirectory 'CPackConfig.cmake'),
            '-C', 'Release', '-B', (Join-Path $projectRoot 'dist'))
        Write-Host "Package saved to: $(Join-Path $projectRoot 'dist')"
    }
    Write-Host "Start game: $(Join-Path $buildDirectory "bin/$Configuration/start.bat")"
} finally { Pop-Location }
