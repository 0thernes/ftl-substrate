# GPU report for the Windows MSI.
# Builds ftl.exe if needed, writes the CPU cell-step reference, then asks
# Chrome or Edge to dispatch viewer/cell_update.wgsl and merges the JSON.
$ErrorActionPreference = "Stop"
$root = Split-Path -Parent (Split-Path -Parent $MyInvocation.MyCommand.Path)
Set-Location $root
New-Item -ItemType Directory -Force -Path build | Out-Null

$ftl = Join-Path $root "build\ftl.exe"
if (-not (Test-Path $ftl)) {
    if (Get-Command gcc -ErrorAction SilentlyContinue) {
        Write-Host "ftl.exe missing; building with gcc"
        $srcs = @(
            "src/sha256.c","src/philox.c","src/posit16.c","src/num.c","src/dot.c","src/dot_avx2.c",
            "src/vm.c","src/asm.c","src/compile.c","src/geom.c","src/cog.c","src/hal.c","src/world.c",
            "src/demo.c","src/gpu.c","src/schema.c","src/atlas.c","src/exec.c","src/hume.c",
            "src/feral_shake.c","src/feral_extract.c","src/feral.c","src/verbs.c","src/verbs_body.c",
            "src/soup.c","src/serve.c","src/visual.c","src/styles.c","src/glyph.c",
            "src/softbody.c","src/assay.c","src/hume_next.c","src/harvest.c","src/atlas_gap.c","src/lineage.c",
            "src/climb.c","src/hume_rnn.c","src/checks.c","src/oevo.c",
            "src/main.c"
        )
        & gcc -std=c11 -O2 -Wall -Wextra -ffp-contract=off -Iinclude -o build/ftl.exe @srcs -lm -lws2_32 -lbcrypt
        if ($LASTEXITCODE -ne 0) { throw "gcc failed" }
    } else {
        throw "build\ftl.exe is missing and gcc is not on PATH. Run scripts\setup.ps1 first."
    }
}

$cpuPath = Join-Path $root "build\gpu-cpu.json"
& $ftl gpu-report $cpuPath
if ($LASTEXITCODE -ne 0) { throw "ftl gpu-report failed" }

$browser = $null
$candidates = @(
    "$env:ProgramFiles\Google\Chrome\Application\chrome.exe",
    "${env:ProgramFiles(x86)}\Google\Chrome\Application\chrome.exe",
    "$env:ProgramFiles\Microsoft\Edge\Application\msedge.exe",
    "${env:ProgramFiles(x86)}\Microsoft\Edge\Application\msedge.exe"
)
foreach ($c in $candidates) { if (Test-Path $c) { $browser = $c; break } }
$page = (Resolve-Path "viewer\gpu-report.html").Path
$dump = Join-Path $root "build\gpu-browser.txt"
$gpu = $null
if ($browser) {
    Write-Host "dispatching WebGPU via $browser"
    $arg = @(
        "--headless=new",
        "--enable-unsafe-webgpu",
        "--enable-features=Vulkan,UseSkiaRenderer",
        "--virtual-time-budget=60000",
        "--dump-dom",
        ("file:///" + ($page -replace '\\','/'))
    )
    & $browser @arg | Out-File -Encoding utf8 $dump
    $text = Get-Content -Raw $dump
    $m = [regex]::Match($text, "GPUJSON (\{.*\})")
    if ($m.Success) { $gpu = $m.Groups[1].Value | ConvertFrom-Json }
}

$cpu = Get-Content -Raw $cpuPath | ConvertFrom-Json
$out = [ordered]@{
    cpu = $cpu
    gpu = $gpu
    machine_note = "Fill this on the MSI. gpu stays null when the browser has no adapter. allocated_buffer_bytes is not a DXGI VRAM reading."
}
$dest = Join-Path $root "build\gpu-report.json"
$out | ConvertTo-Json -Depth 8 | Set-Content -Encoding utf8 $dest
Write-Host "wrote $dest"
