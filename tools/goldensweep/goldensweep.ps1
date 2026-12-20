# goldensweep.ps1 - manifest-driven golden regeneration and drift check for the
# qor_textshaping port (plan D7 / Step G).
#
# Drives the reference golden tool and the ported drift driver over every case of
# a corpus manifest. Each case's text is written to a UTF-8 (no BOM) file and
# passed to the tools as a path, so script runs (Arabic, Indic, ...) survive the
# Windows ANSI argv boundary; the tools' stdout is pure ASCII (codepoints as
# decimals), so captured output is encoding-safe.
#
# Default mode checks the ported driver against the committed goldens.
# -Regen rewrites the goldens from the reference tool and drift-checks the port.

[CmdletBinding()]
param(
    [Parameter(Mandatory = $true)][string]$Manifest,
    [Parameter(Mandatory = $true)][string]$RefExe,
    [Parameter(Mandatory = $true)][string]$PortedExe,
    [Parameter(Mandatory = $true)][string]$FontDir,
    [Parameter(Mandatory = $true)][string]$GoldensDir,
    [string]$TmpDir = "tmp",
    [switch]$Regen
)

$ErrorActionPreference = "Stop"
$enc = New-Object System.Text.UTF8Encoding($false)

function Fail-Usage([string]$Detail) {
    Write-Output ("USAGE MISSING " + $Detail)
    Write-Output "VERDICT fail=1"
    exit 1
}

foreach ($pair in @(@("Manifest", $Manifest), @("RefExe", $RefExe), @("PortedExe", $PortedExe))) {
    if (-not (Test-Path -LiteralPath $pair[1])) { Fail-Usage ("args=" + $pair[0] + "=" + $pair[1]) }
}
foreach ($pair in @(@("FontDir", $FontDir), @("GoldensDir", $GoldensDir))) {
    if (-not (Test-Path -LiteralPath $pair[1] -PathType Container)) { Fail-Usage ("args=" + $pair[0] + "=" + $pair[1]) }
}

$cases = New-Object System.Collections.Generic.List[object]
$lineNo = 0
foreach ($line in [System.IO.File]::ReadAllLines($Manifest, [System.Text.Encoding]::UTF8)) {
    $lineNo++
    if ($line.Length -eq 0 -or $line.StartsWith("#")) { continue }
    $i1 = $line.IndexOf("`t")
    if ($i1 -lt 0) { Write-Output ("BAD LINE " + $lineNo + ": " + $line); Write-Output "VERDICT fail=1"; exit 1 }
    $rest = $line.Substring($i1 + 1)
    $i2 = $rest.IndexOf("`t")
    if ($i2 -lt 0) { Write-Output ("BAD LINE " + $lineNo + ": " + $line); Write-Output "VERDICT fail=1"; exit 1 }
    $stem = $line.Substring(0, $i1)
    $runKey = $rest.Substring(0, $i2)
    $text = $rest.Substring($i2 + 1)
    $font = Join-Path $FontDir ("sample-font-" + $stem + ".ttf")
    if (-not (Test-Path -LiteralPath $font)) { Write-Output ("MISSING FONT: " + $font); Write-Output "VERDICT fail=1"; exit 1 }
    $cases.Add([pscustomobject]@{
        Stem = $stem
        RunKey = $runKey
        Text = $text
        Font = $font
        Golden = (Join-Path $GoldensDir ($stem + "__" + $runKey + ".txt"))
    })
}
if ($cases.Count -eq 0) { Fail-Usage "manifest has no cases" }

New-Item -ItemType Directory -Force -Path $TmpDir | Out-Null
$textFile = Join-Path $TmpDir "goldensweep-text.txt"

$written = 0; $drift = 0; $errors = 0; $checked = 0
foreach ($case in $cases) {
    $name = $case.Stem + "__" + $case.RunKey
    [System.IO.File]::WriteAllText($textFile, $case.Text, $enc)

    $refOut = & $RefExe $case.Font $textFile
    $refCode = $LASTEXITCODE
    $portOut = & $PortedExe $case.Font $textFile
    $portCode = $LASTEXITCODE

    $refText = (@($refOut) -join "`n") + "`n"
    $portText = (@($portOut) -join "`n") + "`n"

    if ($refCode -ne 0) { Write-Output ("ERROR reference failed (exit " + $refCode + ") on " + $name); $errors++; continue }
    if ($portCode -ne 0) { Write-Output ("ERROR ported failed (exit " + $portCode + ") on " + $name); $errors++; continue }

    if ($Regen) {
        [System.IO.File]::WriteAllText($case.Golden, $refText, $enc)
        $written++
        if ($portText -ne $refText) { Write-Output ("DRIFT ported vs reference on " + $name); $drift++ } else { $checked++ }
    } else {
        if (-not (Test-Path -LiteralPath $case.Golden)) { Write-Output ("MISSING GOLDEN: " + $case.Golden); $errors++; continue }
        $committed = [System.IO.File]::ReadAllText($case.Golden, [System.Text.Encoding]::UTF8)
        if ($portText -ne $committed) { Write-Output ("DRIFT ported vs golden on " + $name); $drift++ } else { $checked++ }
    }
}

Write-Output ("cases=" + $cases.Count + " written=" + $written + " checked=" + $checked + " drift=" + $drift + " errors=" + $errors)
if ($drift -gt 0 -or $errors -gt 0) { Write-Output "VERDICT fail=1"; exit 1 }
Write-Output "VERDICT fail=0"
exit 0