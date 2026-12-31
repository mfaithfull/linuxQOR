param(
    [Parameter(Mandatory = $true)][string]$Dest,
    [string]$ModuleTok = "qor_pp_module_interface(QOR_QURSES)",
    [string]$GuardPrefix = "QOR_PP_H_FRAMEWORK_UI_QURSES",
    [string]$DocPrefix = "docs/src/framework/ui/qurses/",
    [string]$OpenNew = "namespace qor { namespace ui { namespace qurses {",
    [string]$CloseNew = "}}}//qor::ui::qurses",
    [string[]]$UsingReplace = @(),
    [string[]]$SkipFiles = @()
)

$ErrorActionPreference = "Stop"

$License   = "// Copyright Querysoft Limited 2008 - Present"
$Spdx      = "// SPDX-License-Identifier: BSL-1.0"
$ConfigInc = '#include "src/configuration/configuration.h"'
$OpenTok     = "namespace qurses {"

$utf8NoBom = New-Object System.Text.UTF8Encoding($false)

function Get-Rel($file, $destFull) {
    return $file.Substring($destFull.Length + 1)
}

function Get-NoExt($rel) {
    return $rel -replace '\.[^./\\]*$', ''
}

function Get-Guard($rel) {
    $up = ((Get-NoExt $rel) -split '[/\\]' | ForEach-Object { $_.ToUpper() }) -join "_"
    return "${GuardPrefix}_$up"
}

function Get-Doc($rel) {
    return $DocPrefix + ((Get-NoExt $rel) -replace '[/\\]', '/') + ".md"
}

function Find-MatchingEndif($lines, $startIdx) {
    $depth = 0
    for ($j = $startIdx; $j -lt $lines.Count; $j++) {
        $t = $lines[$j].Trim()
        if ($t -match '^#if') { $depth++ }
        elseif ($t -match '^#endif') { $depth--; if ($depth -eq 0) { return $j } }
    }
    return $lines.Count - 1
}

function Find-PrecedingComment($lines, $idx) {
    $j = $idx - 1
    while ($j -ge 0 -and $lines[$j].Trim() -eq '') { $j-- }
    if ($j -lt 0) { return -1 }
    if ($lines[$j] -match '\*/') {
        for ($k = $j; $k -ge 0; $k--) {
            if ($lines[$k] -match '/\*') { return $k }
        }
        return $j
    }
    return -1
}

function Remove-MarkerRegions($lines) {
    $n = $lines.Count
    $keep = New-Object bool[] $n
    for ($i = 0; $i -lt $n; $i++) { $keep[$i] = $true }
    $i = 0
    while ($i -lt $n) {
        $line = $lines[$i]
        $trim = $line.Trim()

        if ($trim.StartsWith("PDC_LOG(")) {
            $j = $i
            while ($j -lt $n) {
                $keep[$j] = $false
                if ($lines[$j].Trim().EndsWith("));")) { break }
                $j++
            }
            $i = $j + 1
            continue
        }

        if ($trim -match '^#define\s+QURSES_LOG') {
            $keep[$i] = $false
            $i++
            continue
        }

        if ($trim -eq '#ifdef XCURSES') {
            $cs = Find-PrecedingComment $lines $i
            if ($cs -ge 0) { for ($k = $cs; $k -lt $i; $k++) { $keep[$k] = $false } }
            $je = Find-MatchingEndif $lines $i
            for ($k = $i; $k -le $je; $k++) { $keep[$k] = $false }
            $i = $je + 1
            continue
        }

        if ($trim -match '^#if\s+defined\(_MSC_VER\)\s*&&\s*defined\(QURSES_SHARED_BUILD\)') {
            $je = Find-MatchingEndif $lines $i
            $hasPragma = $false
            for ($k = $i; $k -le $je; $k++) { if ($lines[$k] -match '#pragma\s+warning') { $hasPragma = $true } }
            if ($hasPragma) {
                $cs = Find-PrecedingComment $lines $i
                if ($cs -ge 0) { for ($k = $cs; $k -lt $i; $k++) { $keep[$k] = $false } }
                for ($k = $i; $k -le $je; $k++) { $keep[$k] = $false }
                $i = $je + 1
                continue
            }
        }

        if ($trim -eq '#ifdef PDCDEBUG') {
            $je = Find-MatchingEndif $lines $i
            $hasPdcLog = $false
            for ($k = $i; $k -le $je; $k++) { if ($lines[$k] -match '#define\s+PDC_LOG') { $hasPdcLog = $true } }
            if ($hasPdcLog) {
                $cs = Find-PrecedingComment $lines $i
                if ($cs -ge 0) { for ($k = $cs; $k -lt $i; $k++) { $keep[$k] = $false } }
                for ($k = $i; $k -le $je; $k++) { $keep[$k] = $false }
                $i = $je + 1
                continue
            }
        }

        if ($line -match '/\*') {
            if ($line -match '\*/') {
                if ($line -match 'PDC_LOG|XCURSES|C4251') { $keep[$i] = $false }
            } else {
                $j = $i
                while ($j -lt $n -and $lines[$j] -notmatch '\*/') { $j++ }
                $blockText = ($lines[$i..$j] -join "`n")
                if ($blockText -match 'PDC_LOG|XCURSES|C4251') {
                    for ($k = $i; $k -le $j; $k++) { $keep[$k] = $false }
                }
                $i = $j + 1
                continue
            }
        }

        $i++
    }
    $result = @()
    for ($k = 0; $k -lt $n; $k++) { if ($keep[$k]) { $result += $lines[$k] } }
    return ,$result
}

function Rename-Guards($lines, $oldGuard, $newGuard) {
    $out = @()
    foreach ($line in $lines) {
        $line = $line -replace ("#ifndef\s+$oldGuard\b"), ("#ifndef $newGuard")
        $line = $line -replace ("#define\s+$oldGuard\b(\s+1)?"), ("#define $newGuard")
        $out += $line
    }
    return ,$out
}

function Add-ClosingEndifComment($lines, $newGuard) {
    $lastEndif = -1
    for ($i = 0; $i -lt $lines.Count; $i++) {
        if ($lines[$i].Trim() -eq '#endif') { $lastEndif = $i }
    }
    if ($lastEndif -ge 0) { $lines[$lastEndif] = "#endif//$newGuard" }
    return ,$lines
}

function Apply-NamespaceRehome($lines) {
    $text = ($lines -join "`n")
    $replacements = New-Object System.Collections.ArrayList
    $openStack = New-Object System.Collections.ArrayList

    $state = "code"
    $depth = 0
    $i = 0
    $len = $text.Length
    while ($i -lt $len) {
        $c = $text[$i]
        $n2 = if ($i + 1 -lt $len) { $text[$i + 1] } else { "" }

        if ($state -eq "code") {
            if ($c -eq '/' -and $n2 -eq '/') { $state = "linecomment"; $i += 2; continue }
            if ($c -eq '/' -and $n2 -eq '*') { $state = "blockcomment"; $i += 2; continue }
            if ($c -eq '"') { $state = "string"; $i++; continue }
            if ($c -eq "'") { $state = "char"; $i++; continue }
            if ($c -eq '{') { $depth++; $i++; continue }
            if ($c -eq '}') {
                $depth--
                if ($openStack.Count -gt 0 -and $openStack[$openStack.Count - 1] -eq $depth) {
                    [void]$replacements.Add(@{ Pos = $i; Len = 1; New = $CloseNew })
                    $openStack.RemoveAt($openStack.Count - 1)
                }
                $i++; continue
            }
            if (($i + $OpenTok.Length) -le $len -and $text.Substring($i, $OpenTok.Length) -eq $OpenTok) {
                $target = $depth
                $depth++
                [void]$openStack.Add($target)
                [void]$replacements.Add(@{ Pos = $i; Len = $OpenTok.Length; New = $OpenNew })
                $i += $OpenTok.Length
                continue
            }
            $i++; continue
        }
        elseif ($state -eq "linecomment") {
            if ($c -eq "`n") { $state = "code" }
            $i++; continue
        }
        elseif ($state -eq "blockcomment") {
            if ($c -eq '*' -and $n2 -eq '/') { $state = "code"; $i += 2; continue }
            $i++; continue
        }
        elseif ($state -eq "string") {
            if ($c -eq '\') { $i += 2; continue }
            if ($c -eq '"') { $state = "code" }
            $i++; continue
        }
        elseif ($state -eq "char") {
            if ($c -eq '\') { $i += 2; continue }
            if ($c -eq "'") { $state = "code" }
            $i++; continue
        }
    }

    $result = $text
    $sorted = $replacements | Sort-Object { $_.Pos } -Descending
    foreach ($r in $sorted) {
        $result = $result.Remove($r.Pos, $r.Len)
        $result = $result.Insert($r.Pos, $r.New)
    }
    return ,($result -split "`n")
}

$destFull = [System.IO.Path]::GetFullPath($Dest).TrimEnd('\')
$files = Get-ChildItem -Path $destFull -Recurse -File -Include *.cpp, *.h | Sort-Object FullName
$processed = 0

foreach ($file in $files) {
    $rel = Get-Rel $file.FullName $destFull
    if ($rel -eq "export.h") { continue }
    if ($SkipFiles -contains $rel) { continue }

    $lines = [System.IO.File]::ReadAllLines($file.FullName, [System.Text.Encoding]::UTF8)
    $isCpp = $rel -match '\.cpp$'
    $usesQorPp = ($lines -join "`n") -match 'QURSES_API'
    $oldGuard = "QURSES_" + (((Get-NoExt $rel) -split '[/\\]' | ForEach-Object { $_.ToUpper() }) -join "_") + "_H"
    $newGuard = Get-Guard $rel
    $docPath = Get-Doc $rel

    $lines = Remove-MarkerRegions $lines

    $out = @()
    foreach ($line in $lines) {
        if ($line -match '^\s*#include\s+"qurses/export\.h"') { continue }
        if ($UsingReplace.Count -gt 0 -and $line -match '^\s*using\s+namespace\s+qurses;\s*$') {
            foreach ($ur in $UsingReplace) { $out += $ur }
            continue
        }
        $line = $line -replace '#include\s+"qurses/', '#include "src/framework/ui/qurses/'
        $line = $line -replace 'QURSES_API', $ModuleTok
        if ($line -match '^\s*#define\s+PDCURSES\b') { continue }
        $line = $line -replace 'qurses::', 'qor::ui::qurses::'
        $out += $line
    }

    if (-not $isCpp) {
        $out = Rename-Guards $out $oldGuard $newGuard
        $out = Add-ClosingEndifComment $out $newGuard
    }

    $final = @()
    $final += $License
    $final += $Spdx
    $final += "// doc: $docPath"
    $final += ""
    if ($isCpp) {
        $final += $ConfigInc
        $final += ""
        $final += $out
    } elseif ($usesQorPp) {
        $inserted = $false
        foreach ($line in $out) {
            if (-not $inserted -and $line -match '^\s*#include') {
                $final += $ConfigInc
                $inserted = $true
            }
            $final += $line
        }
        if (-not $inserted) { $final += $ConfigInc }
    } else {
        $final += $out
    }
    $out = $final

    $out = Apply-NamespaceRehome $out

    [System.IO.File]::WriteAllLines($file.FullName, $out, $utf8NoBom)
    $processed++
}

$exportPath = Join-Path $destFull "export.h"
if (Test-Path -LiteralPath $exportPath) {
    Remove-Item -LiteralPath $exportPath -Force
    Write-Output "deleted export.h"
}

Write-Output "processed $processed files"