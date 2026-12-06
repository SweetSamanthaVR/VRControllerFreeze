[CmdletBinding()]
param()

$ErrorActionPreference = 'Stop'
Set-StrictMode -Version Latest
. (Join-Path $PSScriptRoot 'steamvr-paths.ps1')

if (Get-Process vrserver -ErrorAction SilentlyContinue) {
    throw "SteamVR is running. Exit SteamVR completely before uninstalling $ProductName."
}

$driverRoot = Join-Path $AppRoot "driver\$DriverName"
$steamVR = Find-SteamVRPath
$vrPathReg = Join-Path $steamVR 'bin\win64\vrpathreg.exe'
$steamRoot = Find-SteamRoot $steamVR
$settingsPath = Join-Path (Join-Path $steamRoot 'config') 'steamvr.vrsettings'

# Every registered copy of the driver, plus this folder's build even if it is not registered.
$registeredDrivers = New-Object System.Collections.Generic.List[string]
foreach ($driver in Get-RegisteredDriverCopies) { $registeredDrivers.Add($driver) }
if ((Test-Path -LiteralPath $driverRoot) -and -not ($registeredDrivers | Where-Object { Test-SamePath $_ $driverRoot })) {
    $registeredDrivers.Add($driverRoot)
}
foreach ($driver in $registeredDrivers) {
    Write-Host "Unregistering the SteamVR freeze driver: $driver" -ForegroundColor Cyan
    & $vrPathReg removedriver $driver
    if ($LASTEXITCODE -ne 0) { Write-Warning 'vrpathreg returned an error while unregistering. Configuration cleanup will continue.' }
}

# Remove the driver's settings section, backing up first and only if there is something to remove.
if (Test-Path -LiteralPath $settingsPath) {
    $settings = Read-VRSettings $settingsPath
    $section = "driver_$DriverName"
    if ($null -ne $settings.PSObject.Properties[$section]) {
        $backupPath = Backup-VRSettings $settingsPath
        $settings.PSObject.Properties.Remove($section)
        Write-VRSettingsAtomic $settings $settingsPath
        Write-Host "Settings backup: $backupPath"
    }
}

# Start with SteamVR: the app's manifest registrations and its auto-launch flag.
try {
    $appConfigBackup = Remove-AppManifestRegistrations $steamRoot $null
    if ($appConfigBackup) { Write-Host "Start with SteamVR registration removed. App config backup: $appConfigBackup" }
    $appSettingsPath = Join-Path (Join-Path (Join-Path $steamRoot 'config') 'vrappconfig') "$AppKey.vrappconfig"
    if (Test-Path -LiteralPath $appSettingsPath) {
        Remove-Item -LiteralPath $appSettingsPath -Force
        Write-Host 'Start with SteamVR setting removed.'
    }
} catch {
    Write-Warning "Start with SteamVR could not be fully removed; turn it off in SteamVR's startup settings: $_"
}

# The app's own preferences (theme, auto-freeze and Start with SteamVR).
$preferencesKey = 'HKCU:\Software\VRControllerFreeze'
if (Test-Path -LiteralPath $preferencesKey) {
    Remove-Item -LiteralPath $preferencesKey -Recurse -Force
    Write-Host 'App preferences removed.'
}

Write-Host "$ProductName driver, its SteamVR settings, its Start with SteamVR registration and the app's preferences removed." -ForegroundColor Green
Write-Host 'activateMultipleDrivers is left unchanged because another SteamVR driver may rely on it.'
