# One-command build and demo for Windows.
# Prefers WSL Ubuntu (the owner's MSI has it). Falls back to a native gcc
# (MinGW-w64) if `gcc` is on PATH. MSVC is not required.
$ErrorActionPreference = "Stop"
$root = Split-Path -Parent (Split-Path -Parent $MyInvocation.MyCommand.Path)
Set-Location $root

function Invoke-Native {
    Write-Host "building with native gcc"
    New-Item -ItemType Directory -Force -Path build | Out-Null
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
    & .\build\ftl.exe demo alife
    & .\build\ftl.exe bench
}

if (Get-Command wsl -ErrorAction SilentlyContinue) {
    Write-Host "building inside WSL"
    wsl -e bash -lc "cd '$(wsl wslpath -a $root)' && make test && make bench"
    if ($LASTEXITCODE -ne 0) { throw "WSL build failed" }
    exit 0
}

if (Get-Command gcc -ErrorAction SilentlyContinue) {
    Invoke-Native
    exit 0
}

Write-Host "No WSL and no gcc. Install WSL Ubuntu (`wsl --install -d Ubuntu`) or MinGW-w64 gcc, then re-run this script."
exit 1
