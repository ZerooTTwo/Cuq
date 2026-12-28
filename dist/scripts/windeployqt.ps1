$ErrorActionPreference = 'Stop'

$qtVersion = [version](qmake -query QT_VERSION)
Write-Host "Detected Qt Version $qtVersion"

# Cuq ships as a portable folder. OpenSSL is used for qView's "Open URL" feature.
# Keep it best-effort so a third-party mirror outage cannot block a finished build.
$openSslReady = $false
try {
    Write-Host "Downloading OpenSSL for Qt's HTTPS support"
    $ProgressPreference = 'SilentlyContinue'
    Invoke-WebRequest -Uri "https://download.firedaemon.com/FireDaemon-OpenSSL/openssl-3.5.4.zip" -OutFile openssl.zip
    7z x -y openssl.zip -o"openssl" | Out-Null
    Copy-Item "openssl\x64\bin\libssl-3-x64.dll" bin
    Copy-Item "openssl\x64\bin\libcrypto-3-x64.dll" bin
    $openSslReady = $true
} catch {
    Write-Warning "OpenSSL could not be bundled: $($_.Exception.Message)"
}

# Run windeployqt
$windeployArgs = @("--release", "--no-compiler-runtime", "--no-system-d3d-compiler", "--no-opengl-sw")
if ($openSslReady -and $qtVersion -ge [version]'6.8') {
    $windeployArgs += "--force-openssl"
}
$windeployArgs += "bin\Cuq.exe"
& windeployqt @windeployArgs
if ($LASTEXITCODE -ne 0) { throw "windeployqt failed with exit code $LASTEXITCODE" }

$imfDir = "bin\imageformats"
if ((Test-Path "$imfDir\kimg_tga.dll") -and (Test-Path "$imfDir\qtga.dll")) {
    # Prefer kimageformats TGA plugin which supports more formats
    Write-Output "Removing duplicate TGA plugin"
    Remove-Item "$imfDir\qtga.dll"
}
Write-Host "Cuq runtime deployed to bin\"
