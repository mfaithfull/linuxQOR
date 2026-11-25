param(
    [Parameter(Mandatory = $true)][string]$StatesRoot,
    [Parameter(Mandatory = $true)][string]$DocRoot,
    [Parameter(Mandatory = $true)][string[]]$Files
)

$ErrorActionPreference = 'Stop'

function Get-RelPath([string]$from, [string]$to) {
    $fp = ($from.TrimEnd('\', '/') -split '[\\/]')
    $tp = ($to.TrimEnd('\', '/') -split '[\\/]')
    $i = 0
    while ($i -lt $fp.Count -and $i -lt $tp.Count -and $fp[$i].ToLower() -eq $tp[$i].ToLower()) { $i++ }
    $up = @('..') * ($fp.Count - $i)
    $down = @()
    if ($i -lt $tp.Count) { $down = $tp[$i..($tp.Count - 1)] }
    return (($up + $down) -join '/')
}

$StatesRoot = (Resolve-Path -LiteralPath $StatesRoot).Path
$boiler = '(?m)^([ \t]*)Enter = \[this\]\(\)\s*\{\s*Run\(\);\s*\};\r?\n[ \t]*Resume = \[this\]\(\)\s*\{\s*Run\(\);\s*\};'

$ok = 0; $skip = 0; $fail = 0
foreach ($f in $Files) {
    $path = (Resolve-Path -LiteralPath $f).Path
    $raw = [System.IO.File]::ReadAllText($path)
    if ($raw -notmatch 'Enter = \[this\]') {
        Write-Output "SKIP  $path (no boilerplate)"
        $skip++
        continue
    }
    $base = [System.IO.Path]::GetFileNameWithoutExtension($path)
    if ($raw -notmatch "(?m)$base::$base\(") {
        Write-Output "FAIL  $path (ctor for class '$base' not found)"
        $fail++
        continue
    }
    $nl = if ($raw -match "`r`n") { "`r`n" } else { "`n" }
    $dir = Split-Path -Parent $path
    $rel = Get-RelPath $dir $StatesRoot
    if ($rel -ne '') { $rel = $rel.TrimEnd('/') + '/' }
    $wireInc = "#include `"$rel`wire.h`""
    $replacement = "`$1WireRun(*this, &$base::Run);"
    $raw2 = [regex]::Replace($raw, $boiler, $replacement)
    if ($raw2 -eq $raw) {
        Write-Output "FAIL  $path (boilerplate shape not matched)"
        $fail++
        continue
    }
    if ($raw2 -notmatch [regex]::Escape($wireInc)) {
        $incLine = [regex]::Match($raw2, '(?m)^.*#include "' + $base + '\.h".*\r?\n?')
        if (-not $incLine.Success) {
            Write-Output "FAIL  $path (own-header include not found)"
            $fail++
            continue
        }
        $at = $incLine.Index + $incLine.Length
        $raw2 = $raw2.Insert($at, "$wireInc$nl")
    }
    if ($raw2 -notmatch '// doc: ') {
        $lic = [regex]::Match($raw2, '// SPDX-License-Identifier: .*\r?\n')
        if (-not $lic.Success) {
            Write-Output "FAIL  $path (license header not found)"
            $fail++
            continue
        }
        $relDoc = (Get-RelPath $StatesRoot $path) -replace '\.cpp$', '.md'
        $docLine = "// doc: $DocRoot/$relDoc$nl"
        $at = $lic.Index + $lic.Length
        $raw2 = $raw2.Insert($at, $docLine)
    }
    [System.IO.File]::WriteAllText($path, $raw2)
    Write-Output "OK    $path"
    $ok++
}
Write-Output "VERDICT ok=$ok skip=$skip fail=$fail"
if ($fail -gt 0) { exit 1 }
