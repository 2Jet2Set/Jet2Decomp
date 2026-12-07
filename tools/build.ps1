# Build Jet Set Radio Future from source and check the XBE against the retail game's SHA-256. The one thing it needs
# is an image of your own disc; everything else it downloads once, checks against a pinned SHA-256 and keeps under
# JSRF_LOCAL (default: .local):
#   Python 3.15        nuget.org's python package, unless .local already has a venv
#   7-Zip 26.06        7-zip.org, to unpack the XDK
#   XDK 4361           archive.org: the compiler, headers and libraries (xbox\bin\vc7, include, lib), and
#                      ml.exe of Macro Assembler 6.15.8803 from the Visual C++ 6.0 Processor Pack shipped beside it
# -Xdk and -Masm take a copy of your own instead: an XDK 4361 installation (holding xbox\bin\vc7) or a folder holding
# vc7, include and lib, and an ml.exe.
#
#   build.bat JSRF.iso
#   powershell -ExecutionPolicy Bypass -File tools\build.ps1 -Iso JSRF.iso
#   powershell -ExecutionPolicy Bypass -File tools\build.ps1 -SetupOnly
#
# Without -Iso, a single .iso beside the repository's README is used. The XBE is written to <LOCAL>\build\default.xbe.
param([string]$Iso, [string]$Xdk, [string]$Masm, [switch]$SetupOnly)
$ErrorActionPreference = 'Stop'
$ProgressPreference = 'SilentlyContinue'
$root = Split-Path -Parent $PSScriptRoot
Set-Location $root
$local = if ($env:JSRF_LOCAL) { $env:JSRF_LOCAL } else { Join-Path $root '.local' }
$local = [System.IO.Path]::GetFullPath($local)
$config = Get-Content config\project.json -Raw | ConvertFrom-Json
$downloads = Join-Path $local 'downloads'

# Fetch a URL into <LOCAL>\downloads once and check it against its pinned SHA-256.
function Get-Pinned([string]$url, [string]$name, [string]$sha256) {
    $path = Join-Path $downloads $name
    if (-not (Test-Path -LiteralPath $path) -or (Get-FileHash -LiteralPath $path -Algorithm SHA256).Hash -ne $sha256) {
        New-Item -ItemType Directory -Force (Split-Path -Parent $path) | Out-Null
        Write-Host "build: downloading $url"
        & curl.exe -fL --retry 3 -o $path $url
        if ($LASTEXITCODE -ne 0) { throw "build: could not download $url" }
        if ((Get-FileHash -LiteralPath $path -Algorithm SHA256).Hash -ne $sha256) {
            Remove-Item -LiteralPath $path
            throw "build: $url is not the file pinned in tools\build.ps1"
        }
    }
    $path
}

# Python venv with capstone
$venvPy = Join-Path $local 'venv-win\Scripts\python.exe'
if (-not (Test-Path $venvPy)) {
    $pyHome = Join-Path $local 'tools\python'
    $pyExe = Join-Path $pyHome 'tools\python.exe'
    if (-not (Test-Path -LiteralPath $pyExe)) {
        $pkg = Get-Pinned 'https://www.nuget.org/api/v2/package/python/3.15.2' 'python.3.15.2.nupkg' `
            '294F5ED7AB97148FCBB57B8C06BA428F6D282C2BBAA266DBE3137284497998F0'
        New-Item -ItemType Directory -Force $pyHome | Out-Null
        & tar.exe -xf $pkg -C $pyHome
        if ($LASTEXITCODE -ne 0) { throw 'build: could not unpack Python' }
    }
    Write-Host 'build: creating .local\venv-win'
    & $pyExe -m venv (Join-Path $local 'venv-win')
    if ($LASTEXITCODE -ne 0) { throw 'build: venv creation failed' }
}
& $venvPy -m pip install -q --disable-pip-version-check capstone==5.0.6
if ($LASTEXITCODE -ne 0) { throw 'build: pip install failed' }

# The retail XBE, off the user's disc
$xbe = Join-Path $local ($config.xbox.xbe -replace '^\.local/', '' -replace '/', '\')
if (-not $Iso -and -not (Test-Path -LiteralPath $xbe)) {
    $isos = @(Get-ChildItem -LiteralPath $root -Filter *.iso)
    if ($isos.Count -eq 1) { $Iso = $isos[0].FullName }
}
if ($Iso) {
    & $venvPy tools\disc.py $Iso --output (Split-Path -Parent $xbe) --extract default.xbe
    if ($LASTEXITCODE -ne 0) { throw "build: could not read default.xbe off $Iso" }
}
if (-not (Test-Path -LiteralPath $xbe)) { throw 'build: no disc image. Run build.bat with your JSRF .iso, or put the .iso beside README.md' }
if ((Get-FileHash -LiteralPath $xbe -Algorithm SHA256).Hash -ne $config.xbox.xbe_sha256.ToUpper()) {
    throw "build: $xbe is not the USA retail XBE"
}
Write-Host 'build: default.xbe OK'

# Original compiler: the vc7 of XDK 4361 (cl 13.00.9254.1), with its headers and libraries.
$xdkDir = Join-Path $local 'xdk\4361'
$cl = Join-Path $xdkDir 'vc7\CL.Exe'
$ml = Join-Path $local 'tools\masm\ml.exe'
$unpacked = Join-Path $local 'build\xdk-unpack'
if ((-not $Xdk -and -not (Test-Path -LiteralPath $cl)) -or (-not $Masm -and -not (Test-Path -LiteralPath $ml))) {
    # 7-Zip, out of its MSI by an administrative install, which only unpacks; the XDK's archive holds a solid RAR.
    $sevenZip = Join-Path $local 'tools\7zip\7z.exe'
    if (-not (Test-Path -LiteralPath $sevenZip)) {
        $msi = Get-Pinned 'https://www.7-zip.org/a/7z2606-x64.msi' '7z2606-x64.msi' '6DC822569E777D9A3ECD5FFCBC22B55600AF87E6C5D9810A64E8566CF5A4AF9F'
        $msiOut = Join-Path $local 'build\7zip-unpack'
        $p = Start-Process msiexec.exe -Wait -PassThru -ArgumentList '/a', "`"$msi`"", '/qn', "TARGETDIR=`"$msiOut`""
        if ($p.ExitCode -ne 0) { throw 'build: could not unpack 7-Zip' }
        New-Item -ItemType Directory -Force (Split-Path -Parent $sevenZip) | Out-Null
        Copy-Item (Join-Path $msiOut 'Files\7-Zip\7z.exe'), (Join-Path $msiOut 'Files\7-Zip\7z.dll') (Split-Path -Parent $sevenZip)
        Remove-Item -Recurse -Force -LiteralPath $msiOut
    }
    $archive = Get-Pinned 'https://archive.org/download/xbox-sdks/2002-03%20-%204361%20-%20SDK.7z' 'xdk\xdk4361_sdk.7z' `
        '02D1879EC6EC5AF662919AD0920B5616CB1ABA857BB87ECC22311D3992D973FC'
    Write-Host 'build: unpacking XDK 4361'
    if (Test-Path -LiteralPath $unpacked) { Remove-Item -Recurse -Force -LiteralPath $unpacked }
    # The 7z holds a RAR, which holds an eleven-volume RAR of the XDK's installer and the Processor Pack.
    & $sevenZip x -y "-o$unpacked" $archive | Out-Null
    & $sevenZip x -y "-o$unpacked" (Join-Path $unpacked 'Xbox SDK March 4361 Accession.rar') | Out-Null
    & $sevenZip x -y "-o$unpacked" (Join-Path $unpacked 'xbox.sdk.march.4361-accession.rar') | Out-Null
    & $sevenZip x -y -tCab "-o$unpacked" (Join-Path $unpacked 'March_XDKSetup4361.exe') `
        'XDK\xbox\bin\vc7\*' 'XDK\xbox\include\*' 'XDK\xbox\lib\*' | Out-Null
    & $sevenZip e -y "-o$unpacked" (Join-Path $unpacked 'Visual Studio Processor Pack\vcpp.exe') ml.exe ml.err | Out-Null
    if ($LASTEXITCODE -ne 0) { throw 'build: could not unpack the XDK' }
    if (-not $Xdk -and -not (Test-Path -LiteralPath $cl)) { $Xdk = Join-Path $unpacked 'XDK' }
    if (-not $Masm -and -not (Test-Path -LiteralPath $ml)) { $Masm = Join-Path $unpacked 'ml.exe' }
}
if ($Xdk) {
    $from = if (Test-Path -LiteralPath (Join-Path $Xdk 'xbox\bin\vc7')) {
        @{ vc7 = 'xbox\bin\vc7'; include = 'xbox\include'; lib = 'xbox\lib' }
    } else { @{ vc7 = 'vc7'; include = 'include'; lib = 'lib' } }
    foreach ($part in 'vc7', 'include', 'lib') {
        $src = Join-Path $Xdk $from[$part]
        $dst = Join-Path $xdkDir $part
        if (-not (Test-Path -LiteralPath $src)) { throw "build: $src is missing. -Xdk is the XDK 4361 installation" }
        if ([System.IO.Path]::GetFullPath($src) -ne [System.IO.Path]::GetFullPath($dst)) {
            New-Item -ItemType Directory -Force $dst | Out-Null
            Copy-Item -Recurse -Force (Join-Path $src '*') $dst
        }
    }
}
foreach ($part in $cl, (Join-Path $xdkDir 'include'), (Join-Path $xdkDir 'lib')) {
    if (-not (Test-Path -LiteralPath $part)) { throw "build: $part is missing" }
}
if ((Get-FileHash $cl -Algorithm SHA256).Hash -ne $config.compiler.cl_sha256.ToUpper()) { throw "build: $cl is not the pinned 13.00.9254.1 build" }
Write-Host "build: $(cmd /c "`"$cl`" 2>&1" | Select-Object -First 1)"

# Assembler for the .asm units (the XDK has none). It lies under tools, where it may write its ml.err.
if ($Masm -and [System.IO.Path]::GetFullPath($Masm) -ne $ml) {
    New-Item -ItemType Directory -Force (Split-Path -Parent $ml) | Out-Null
    Copy-Item -Force $Masm $ml
    $err = Join-Path (Split-Path -Parent $Masm) 'ml.err'
    if (Test-Path -LiteralPath $err) { Copy-Item -Force $err (Split-Path -Parent $ml) }
}
if (-not (Test-Path -LiteralPath $ml)) { throw "build: $ml is missing" }
if ((Get-FileHash $ml -Algorithm SHA256).Hash -ne $config.assembler.ml_sha256.ToUpper()) { throw "build: $ml is not the pinned Macro Assembler 6.15.8803" }
if (Test-Path -LiteralPath $unpacked) { Remove-Item -Recurse -Force -LiteralPath $unpacked }

# The 2002 tools are 32-bit and carry no manifest, so Windows runs them under UAC file virtualization,
# whose driver (luafv.sys, pool tag Luaf) never frees what it allocates per compile: 7.6 million
# allocations and 2 GB of paged pool, plus 2 million NTFS file objects, after a day of compiles.
# An external asInvoker manifest turns virtualization off. The exe bytes are unchanged; its
# timestamp is refreshed so Windows drops the activation context it cached without the manifest.
$manifest = @'
<?xml version="1.0" encoding="UTF-8" standalone="yes"?>
<assembly xmlns="urn:schemas-microsoft-com:asm.v1" manifestVersion="1.0">
  <trustInfo xmlns="urn:schemas-microsoft-com:asm.v3">
    <security>
      <requestedPrivileges>
        <requestedExecutionLevel level="asInvoker" uiAccess="false"/>
      </requestedPrivileges>
    </security>
  </trustInfo>
</assembly>
'@
$exes = @(Get-ChildItem -Path (Join-Path $local 'xdk') -Recurse -Filter *.exe -ErrorAction SilentlyContinue) +
        @(Get-Item -LiteralPath $ml -ErrorAction SilentlyContinue)
foreach ($exe in $exes) {
    $path = "$($exe.FullName).manifest"
    if (-not (Test-Path -LiteralPath $path)) {
        Set-Content -LiteralPath $path -Value $manifest -Encoding UTF8
        $exe.LastWriteTime = Get-Date
    }
}
if ($SetupOnly) { Write-Host 'build: set up'; exit 0 }

# What follows is the proof, step by step: the retail hash, the little the disc gives that source cannot (signing
# and art), the tree compiled and linked with nothing of the retail XBE in it, and an XBE written from that link
# without the retail XBE open, whose hash is then compared.
$build = Join-Path $local 'build'
New-Item -ItemType Directory -Force $build | Out-Null
$retailHash = (Get-FileHash -LiteralPath $xbe -Algorithm SHA256).Hash.ToLower()
$out = Join-Path $build 'default.xbe'
$linked = Join-Path $build 'truth\t.exe'
$inputs = Join-Path $build 'from-disc.json'
foreach ($old in $out, $linked, $inputs) { if (Test-Path -LiteralPath $old) { Remove-Item -LiteralPath $old } }

Write-Host ''
Write-Host '1. The retail XBE on your disc'
Write-Host "  SHA-256 $retailHash"
Write-Host ''
Write-Host '2. What source cannot give, taken from your disc: Microsoft''s signing and the title''s art'
& $venvPy tools\xbewrite.py --save-inputs $inputs
if ($LASTEXITCODE -ne 0) { throw 'build: xbewrite.py --save-inputs failed' }
Write-Host ''
Write-Host '3. Compiling every file under src/ with the 2002 compiler and linking it'
$log = Join-Path $build 'match.log'
& $venvPy tools\match.py *> $log
if ($LASTEXITCODE -ne 0) { throw "build: match.py failed, see $log" }
$summary = Get-Content $log -Tail 1 | ConvertFrom-Json
$sources = @(Get-ChildItem -Recurse -File src -Include *.c, *.cpp, *.asm).Count
Write-Host "  $sources source files, $($summary.units) objects, $($summary.match) functions, $($summary.units_failed) failed"
Write-Host "  linked image: $linked"
Write-Host "  SHA-256 $((Get-FileHash -LiteralPath $linked -Algorithm SHA256).Hash.ToLower()) (a PC-format image, not yet an XBE)"
Write-Host ''
Write-Host '4. Writing the XBE from the linked image and step 2''s file; the retail XBE is not opened'
& $venvPy tools\xbewrite.py --from $linked --inputs $inputs --out $out
if ($LASTEXITCODE -ne 0) { throw 'build: xbewrite.py failed' }
$hash = (Get-FileHash -LiteralPath $out -Algorithm SHA256).Hash.ToLower()
Write-Host ''
Write-Host '5. Result'
Write-Host "  built   $hash  $out"
Write-Host "  retail  $retailHash  $xbe"
if ($hash -eq $retailHash) {
    Write-Host '  Identical to the retail Jet Set Radio Future.' -ForegroundColor Green
} else {
    Write-Host '  Differs from the retail XBE.' -ForegroundColor Red
    exit 1
}
