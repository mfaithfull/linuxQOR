# Copyright Querysoft Limited 2008 - Present
# SPDX-License-Identifier: BSL-1.0
#
# census.ps1 - planning instrument for docs/future/FinishWinqorApiSetup/plan.md.
#
# Enumerates every function declaration in the Windows SDK setupapi.h, marks the
# ones already wrapped in src/platform/os/windows/api_layer/setup/setup.h, and
# assigns every remaining declaration to exactly one category. Regenerates
# census.md beside this script and prints the instrument lines the plan gate
# reads. Run from anywhere:
#
#   powershell -File docs\future\FinishWinqorApiSetup\census.ps1

$ErrorActionPreference = 'Stop'

$planRoot    = $PSScriptRoot
$repoRoot    = Resolve-Path (Join-Path $planRoot '..\..\..')
$sdkHeader   = 'C:\Program Files (x86)\Windows Kits\10\Include\10.0.26100.0\um\setupapi.h'
$setupHeader = Join-Path $repoRoot 'src\platform\os\windows\api_layer\setup\setup.h'
$outFile     = Join-Path $planRoot 'census.md'

if (-not (Test-Path -LiteralPath $sdkHeader))   { throw "SDK header not found: $sdkHeader" }
if (-not (Test-Path -LiteralPath $setupHeader)) { throw "setup.h not found: $setupHeader" }

# --- 1. Every function declaration in setupapi.h -----------------------------
# The header spells each export as: _Check_return_ / WINSETUPAPI / <type> /
# WINAPI / <Name>( with the parameter list on following lines. The name sits
# alone on its line immediately before the opening parenthesis.
$decls = New-Object System.Collections.ArrayList
foreach ($m in (Select-String -Path $sdkHeader -Pattern '^\s*([A-Za-z_]\w*)\s*\(\s*$')) {
    [void]$decls.Add([pscustomobject]@{ Line = $m.LineNumber; Name = $m.Matches[0].Groups[1].Value })
}

# Sanity cross-check: the header puts WINAPI alone on its own line once per
# function declaration; a mismatch means the name regex missed a spelling.
$winapiCount = @(Select-String -Path $sdkHeader -Pattern '^\s*WINAPI\s*$').Count

# Duplicate declaration names would mean a name owned twice - fail loudly.
$dups = @($decls | Group-Object Name | Where-Object { $_.Count -gt 1 })
if ($dups.Count -gt 0) { throw "Duplicate declaration names: $($dups.Name -join ', ')" }

# --- 2. The members setup.h already declares ---------------------------------
# On a 'static ...' line of setup.h the first word followed by '(' is the
# member name (return types never carry parentheses).
$members = New-Object System.Collections.Generic.HashSet[string]
foreach ($m in (Select-String -Path $setupHeader -Pattern 'static\s')) {
    $name = [regex]::Match($m.Line, '(\w+)\s*\(').Groups[1].Value
    if ($name) { [void]$members.Add($name) }
}

# --- 3. Coverage: exact member, or AW-bound stem -----------------------------
# A declaration is wrapped when setup.h declares it verbatim, or declares its
# stem (name minus a trailing A/W): the stems are the qor_pp_useswinapiAW
# members, which bind one export each under qor_pp_unicode (D13).
function Get-Cover([string]$name) {
    if ($members.Contains($name)) { return $name }
    if ($name.Length -gt 1 -and ($name[-1] -eq 'A' -or $name[-1] -eq 'W')) {
        $stem = $name.Substring(0, $name.Length - 1)
        if ($members.Contains($stem)) { return "$stem (AW)" }
    }
    return $null
}

# --- 4. Categories: first match wins, most specific first --------------------
$categories = @(
    @{ Name = 'DeviceInfoSet';          Pattern = '^SetupDi' },
    @{ Name = 'InfSectionInstall';      Pattern = '^SetupInstall(FromInfSection|FilesFromInfSection|ServicesFromInfSection)|^InstallHinfSection' },
    @{ Name = 'FileInstall';            Pattern = '^SetupInstallFile' },
    @{ Name = 'FileQueue';              Pattern = '^Setup(OpenFileQueue|CloseFileQueue|SetFileQueue|SetPlatformPathOverride|Queue|CommitFileQueue|ScanFileQueue|GetFileQueue|InitDefaultQueueCallback|TermDefaultQueueCallback|DefaultQueueCallback)' },
    @{ Name = 'OemInf';                 Pattern = '^Setup(CopyOEMInf|UninstallOEMInf|UninstallNewlyCopiedInfs)' },
    @{ Name = 'DiskSpace';              Pattern = '^Setup(CreateDiskSpaceList|DuplicateDiskSpaceList|DestroyDiskSpaceList|QueryDrivesInDiskSpaceList|QuerySpaceRequiredOnDrive|AdjustDiskSpaceList|AddToDiskSpaceList|AddSectionToDiskSpaceList|AddInstallSectionToDiskSpaceList|RemoveFromDiskSpaceList|RemoveSectionFromDiskSpaceList|RemoveInstallSectionFromDiskSpaceList)' },
    @{ Name = 'InfSourceFiles';         Pattern = '^Setup(GetFileCompressionInfo|DecompressOrCopyFile|GetSourceFileLocation|GetSourceFileSize|GetTargetPath)' },
    @{ Name = 'SourceList';             Pattern = '^Setup(SetSourceList|CancelTemporarySourceList|AddToSourceList|RemoveFromSourceList|QuerySourceList|FreeSourceList|PromptForDisk)' },
    @{ Name = 'ErrorDialogs';           Pattern = '^Setup(CopyError|RenameError|DeleteError|BackupError)' },
    @{ Name = 'DirectoryAndSourceInfo'; Pattern = '^Setup(SetDirectoryId|GetSourceInfo)' },
    @{ Name = 'CabinetReboot';          Pattern = '^Setup(IterateCabinet|PromptReboot)' },
    @{ Name = 'FileLog';                Pattern = '^Setup(InitializeFileLog|TerminateFileLog|LogFile|RemoveFileLogEntry|QueryFileLog)' },
    @{ Name = 'ApiLog';                 Pattern = '^Setup(OpenLog|LogError|CloseLog|GetThreadLogToken|SetThreadLogToken|WriteTextLog)' },
    @{ Name = 'BackupRestore';          Pattern = '^Setup(GetBackupInformation|PrepareQueueForRestore)' },
    @{ Name = 'NonInteractive';         Pattern = '^Setup(SetNonInteractiveMode|GetNonInteractiveMode)' },
    @{ Name = 'InfUtilities';           Pattern = '^Setup(EnumInfSections|VerifyInfFile|ConfigureWmiFromInfSection)' }
)

$wrapped      = New-Object System.Collections.ArrayList
$remaining    = New-Object System.Collections.ArrayList
$uncatalogued = New-Object System.Collections.ArrayList

foreach ($d in $decls) {
    $cov = Get-Cover $d.Name
    if ($cov) {
        [void]$wrapped.Add([pscustomobject]@{ Line = $d.Line; Name = $d.Name; CoveredBy = $cov })
        continue
    }
    $cat = $null
    foreach ($c in $categories) {
        if ($d.Name -match $c.Pattern) { $cat = $c.Name; break }
    }
    if ($null -eq $cat) { [void]$uncatalogued.Add($d) }
    else { [void]$remaining.Add([pscustomobject]@{ Line = $d.Line; Name = $d.Name; Category = $cat }) }
}

# --- 5. Write census.md and print the instrument lines ------------------------
$catNames = @($categories | ForEach-Object { $_.Name })
$lines = New-Object System.Collections.ArrayList
[void]$lines.Add('# winqor_api_setup remaining-declaration census')
[void]$lines.Add('')
[void]$lines.Add('Regenerate with `powershell -File census.ps1` in this folder. Sources of truth:')
[void]$lines.Add('SDK 10.0.26100.0 `um\setupapi.h` declarations cross-referenced against')
[void]$lines.Add('`src/platform/os/windows/api_layer/setup/setup.h` members. A declaration is')
[void]$lines.Add('wrapped when setup.h declares it verbatim or declares its AW-bound stem (D13).')
[void]$lines.Add('')
[void]$lines.Add('```')
[void]$lines.Add("ITEM FinishWinqorApiSetup/census units=$($remaining.Count)")
[void]$lines.Add("claimed = $($remaining.Count) of $($remaining.Count) - every remaining declaration owned by exactly one category")
[void]$lines.Add("declared = $($decls.Count) of $($decls.Count) - wrapped $($wrapped.Count) + remaining $($remaining.Count) + uncatalogued $($uncatalogued.Count)")
[void]$lines.Add("winapi-sanity = $winapiCount WINAPI lines vs $($decls.Count) declaration names")
[void]$lines.Add('```')
[void]$lines.Add('')
[void]$lines.Add('## Remaining by category')
[void]$lines.Add('')
[void]$lines.Add('| category | declarations |')
[void]$lines.Add('|---|---|')
foreach ($c in $catNames) {
    $n = @($remaining | Where-Object { $_.Category -eq $c }).Count
    [void]$lines.Add("| $c | $n |")
}
[void]$lines.Add("| **total** | **$($remaining.Count)** |")
[void]$lines.Add('')
if ($uncatalogued.Count -gt 0) {
    [void]$lines.Add('## UNCATALOGUED - instrument fails, fix the category table')
    [void]$lines.Add('')
    foreach ($d in $uncatalogued) { [void]$lines.Add("- setupapi.h:$($d.Line) $($d.Name)") }
    [void]$lines.Add('')
}
[void]$lines.Add('## Remaining declarations')
[void]$lines.Add('')
[void]$lines.Add('| setupapi.h | declaration | category |')
[void]$lines.Add('|---|---|---|')
foreach ($d in ($remaining | Sort-Object Line)) {
    [void]$lines.Add("| $($d.Line) | $($d.Name) | $($d.Category) |")
}
[void]$lines.Add('')
[void]$lines.Add('## Wrapped declarations (already in setup.h)')
[void]$lines.Add('')
[void]$lines.Add('| setupapi.h | declaration | covered by setup.h member |')
[void]$lines.Add('|---|---|---|')
foreach ($d in ($wrapped | Sort-Object Line)) {
    [void]$lines.Add("| $($d.Line) | $($d.Name) | $($d.CoveredBy) |")
}
[void]$lines.Add('')

Set-Content -LiteralPath $outFile -Value $lines -Encoding UTF8

Write-Output "ITEM FinishWinqorApiSetup/census units=$($remaining.Count)"
Write-Output "claimed = $($remaining.Count) of $($remaining.Count) - every remaining declaration owned by exactly one category"
Write-Output "declared = $($decls.Count) of $($decls.Count) - wrapped $($wrapped.Count) + remaining $($remaining.Count) + uncatalogued $($uncatalogued.Count)"
Write-Output "winapi-sanity = $winapiCount WINAPI lines vs $($decls.Count) declaration names"
foreach ($c in $catNames) {
    $n = @($remaining | Where-Object { $_.Category -eq $c }).Count
    Write-Output "  $c = $n"
}
if ($uncatalogued.Count -gt 0) {
    Write-Output 'FAIL: uncatalogued declarations:'
    foreach ($d in $uncatalogued) { Write-Output "  setupapi.h:$($d.Line) $($d.Name)" }
    exit 1
}