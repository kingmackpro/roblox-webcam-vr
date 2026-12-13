# Read-only OpenXR 1.x active-runtime diagnostic.
# This script does not install, activate, or modify an OpenXR runtime.
# The active runtime is stored under the versioned \OpenXR\1 key.

$ErrorActionPreference = "Continue"

$registryPaths = @(
    "HKLM:\SOFTWARE\Khronos\OpenXR\1",
    "HKLM:\WOW6432Node\SOFTWARE\Khronos\OpenXR\1"
)

Write-Host "=== OpenXR 1.x active runtime ==="

foreach ($path in $registryPaths) {
    Write-Host ""
    Write-Host "Registry path: $path"

    if (-not (Test-Path -LiteralPath $path)) {
        Write-Host "Status: key not found"
        continue
    }

    try {
        $properties = Get-ItemProperty -LiteralPath $path
        $manifest = $properties.ActiveRuntime

        if ([string]::IsNullOrWhiteSpace($manifest)) {
            Write-Host "ActiveRuntime: not set"
            continue
        }

        Write-Host "ActiveRuntime: $manifest"

        if (Test-Path -LiteralPath $manifest -PathType Leaf) {
            Write-Host "Manifest status: file exists"
            try {
                $json = Get-Content -LiteralPath $manifest -Raw | ConvertFrom-Json
                Write-Host "Runtime name: $($json.name)"
                Write-Host "Runtime API version: $($json.api_version)"
            }
            catch {
                Write-Warning "Could not parse runtime manifest: $($_.Exception.Message)"
            }
        }
        else {
            Write-Warning "Manifest file does not exist at the registered path."
        }
    }
    catch {
        Write-Warning "Could not read registry path: $($_.Exception.Message)"
    }
}

Write-Host ""
Write-Host "=== Host summary ==="
Write-Host "OS: $([System.Environment]::OSVersion.VersionString)"
Write-Host "64-bit OS: $([Environment]::Is64BitOperatingSystem)"
