#Requires -Version 7.0
<#
.SYNOPSIS
  doc-link-check - the pre-commit gate for the doc-link convention.
.DESCRIPTION
  memory-bank/codingConventions.md (## Comments): a src/ TU touched by a change must carry
  '// doc: docs/src/<path>/<name>.md' - the path derived mechanically from the source path -
  placed after the license header. That rule only holds if forgetting it is caught, so this
  is the catch: the pre-commit hook (.git/hooks/pre-commit) runs -Staged mode, which reads
  each staged src/ source file out of the index (git show :<path>, never the worktree) and
  reports MISSING (no link), MISMATCH (link does not equal the derived path) or DUPLICATE
  (more than one link). Any such file fails the commit; git commit --no-verify stays the
  escape hatch.
  -Fix inserts the derived link into the WORKTREE copy of MISSING files only - the index is
  never rewritten, so the verdict after a fix still names every file awaiting re-staging.
  MISMATCH and DUPLICATE are never auto-fixed: a wrong or doubled link is a human call.
  Requiredness is enforced by the dispatcher (docs/agent/TOOL-FORMAT.md, Contract): missing
  args print USAGE + MISSING args= + VERDICT fail=1 + exit 1 without touching a file.
#>
[CmdletBinding()]
param(
    [switch]$Staged,
    [string[]]$Paths,
    [switch]$Fix,
    [string]$TreeRoot,
    [string]$Report,
    [switch]$Help
)

$script:SourceExt = @('.c', '.cpp', '.h', '.hh', '.hpp', '.inl')
$script:DocPattern = '(?m)^[ \t]*//[ \t]*doc:[ \t]*(\S+)'

$script:lines = @()
function Say { param([string]$Text) $script:lines += $Text; Write-Output $Text }

function Get-ExpectedDocPath {
    # src/x/y.h -> docs/src/x/y.md ; caller has already checked the src/ prefix and extension.
    param([string]$SrcRel)
    return ('docs/' + ($SrcRel -replace '\.[^./]+$', '.md'))
}

function Test-DocLink {
    param([string]$Content, [string]$Expected)
    $hits = @([regex]::Matches($Content, $script:DocPattern))
    if ($hits.Count -eq 0) { return @{ Status = 'MISSING'; Found = '' } }
    $found = ('' + $hits[0].Groups[1].Value).Trim()
    if ($hits.Count -gt 1) { return @{ Status = 'DUPLICATE'; Found = $found } }
    if ($found -ieq $Expected) { return @{ Status = 'OK'; Found = $found } }
    return @{ Status = 'MISMATCH'; Found = $found }
}

function Get-StagedFiles {
    param([string]$Root)
    $out = @(git -C $Root -c core.quotepath=false diff --cached --name-only --diff-filter=ACMR -M 2>&1)
    if ($LASTEXITCODE -ne 0) {
        return @{ Ok = $false; Files = @(); Reason = ((@($out) | Select-Object -First 1) -join ' ') } }
    $files = @()
    foreach ($line in $out) {
        $clean = (([string]$line) -replace '\\', '/').Trim()
        if ($clean -ne '') { $files += $clean } }
    return @{ Ok = $true; Files = $files; Reason = '' }
}

function Get-StagedContent {
    # The index copy, joined - the gate checks what the commit would land, not the worktree.
    param([string]$Root, [string]$Path)
    $out = @(git -C $Root show ('' + ':' + $Path) 2>&1)
    if ($LASTEXITCODE -ne 0) { return $null }
    return ($out -join "`n")
}

function Repair-DocLink {
    # Insert '// doc: <expected>' at the end of the leading comment block (after the license
    # header, before the blank line and include guard). Line endings and any BOM are preserved.
    param([string]$FullPath, [string]$Expected)
    if (-not (Test-Path -LiteralPath $FullPath -PathType Leaf)) { return 'unreadable' }
    $bytes = [IO.File]::ReadAllBytes($FullPath)
    $hasBom = ($bytes.Length -ge 3 -and $bytes[0] -eq 0xEF -and $bytes[1] -eq 0xBB -and $bytes[2] -eq 0xBF)
    $text = [Text.Encoding]::UTF8.GetString($bytes)
    if ($hasBom) { $text = $text.Substring(1) }
    if ($text -match $script:DocPattern) { return 'already_linked' }
    $nl = if ($text.Contains("`r`n")) { "`r`n" } else { "`n" }
    $fl = @($text -split "`r?`n")
    $i = 0; $seenComment = $false; $inBlock = $false
    while ($i -lt $fl.Count) {
        $t = ([string]$fl[$i]).Trim()
        if ($inBlock) { if ($t.Contains('*/')) { $inBlock = $false }; $i++; continue }
        if ($t.StartsWith('//')) { $seenComment = $true; $i++; continue }
        if ($t.StartsWith('/*')) { $seenComment = $true; if (-not $t.Contains('*/')) { $inBlock = $true }; $i++; continue }
        if ($t -eq '') { if ($seenComment) { break } else { $i++; continue } }
        break
    }
    $outLines = @()
    if ($i -gt 0) { $outLines += $fl[0..($i - 1)] }
    $outLines += ('// doc: ' + $Expected)
    if ($i -lt $fl.Count) { $outLines += $fl[$i..($fl.Count - 1)] }
    [IO.File]::WriteAllText($FullPath, ($outLines -join $nl), (New-Object Text.UTF8Encoding($hasBom)))
    return 'fixed'
}

function Resolve-WorktreePath {
    # -Paths entry -> repo-relative slash path, or $null if it is not a checkable src source.
    param([string]$Root, [string]$Entry)
    $p = (([string]$Entry) -replace '\\', '/').Trim()
    if ($p -eq '') { return $null }
    if ([IO.Path]::IsPathRooted($p)) {
        $full = [IO.Path]::GetFullPath($p)
        $rootFull = [IO.Path]::GetFullPath($Root).TrimEnd('\', '/')
        if (-not $full.StartsWith($rootFull + [IO.Path]::DirectorySeparatorChar, [StringComparison]::OrdinalIgnoreCase)) { return $null }
        $p = ($full.Substring($rootFull.Length + 1) -replace '\\', '/')
    }
    $ext = [IO.Path]::GetExtension($p)
    if (-not $p.StartsWith('src/', [StringComparison]::OrdinalIgnoreCase)) { return $null }
    if ($script:SourceExt -notcontains $ext.ToLowerInvariant()) { return $null }
    return $p
}

# ------------------------------------------------------------------ dispatcher
if ($Help) {
    Write-Output 'USAGE doc-link-check.ps1 -TreeRoot <dir> -Report <file> (-Staged | -Paths "src/a.h,src/b.cpp") [-Fix]'
    Write-Output '  -Staged  gate mode: the staged src/ sources, read from the index (the pre-commit hook mode)'
    Write-Output '  -Paths   check (and with -Fix repair) named worktree files under src/'
    Write-Output '  -Fix     insert the derived // doc: line into MISSING worktree files; the index is never rewritten'
    Write-Output '  statuses: OK / MISSING / MISMATCH (link != derived path) / DUPLICATE; any non-OK is VERDICT fail>0'
    exit 0
}

$missingArgs = @()
if (-not $TreeRoot -or -not (Test-Path -LiteralPath $TreeRoot -PathType Container)) { $missingArgs += 'TreeRoot' }
if (-not $Report) { $missingArgs += 'Report' }
$mode = ''
if ($Staged -and $Paths) { $missingArgs += 'mode (give -Staged or -Paths, not both)' }
elseif ($Staged) { $mode = 'staged' }
elseif ($Paths) { $mode = 'paths' }
else { $missingArgs += 'mode (give -Staged or -Paths)' }
if ($missingArgs.Count -gt 0) {
    Write-Output 'USAGE doc-link-check.ps1 -TreeRoot <dir> -Report <file> (-Staged | -Paths "src/a.h,...") [-Fix]   (-Help prints this)'
    Write-Output ('MISSING args=' + ($missingArgs -join ','))
    Write-Output 'VERDICT fail=1'
    exit 1
}
$root = [IO.Path]::GetFullPath($TreeRoot)
$fail = 0
$fixed = 0
$restage = 0
$notSrc = 0
$results = @()

if ($mode -eq 'staged') {
    $diff = Get-StagedFiles -Root $root
    if (-not $diff.Ok) {
        Say 'GIT git-diff-failed'
        Say ('reason = ' + $diff.Reason)
        $fail = 1
    } else {
        $sources = @()
        $other = 0
        foreach ($f in $diff.Files) {
            $ext = [IO.Path]::GetExtension($f)
            if ($f.StartsWith('src/', [StringComparison]::OrdinalIgnoreCase) -and
                $script:SourceExt -contains $ext.ToLowerInvariant()) { $sources += $f }
            else { $other += 1 }
        }
        Say ('mode = staged  fix = ' + $(if ($Fix) { 1 } else { 0 }) + '  staged = ' + $diff.Files.Count + '  src_sources = ' + $sources.Count + '  other_staged = ' + $other)
        $fixRoot = $root.TrimEnd('\', '/')
        foreach ($f in $sources) {
            $expected = Get-ExpectedDocPath -SrcRel $f
            $content = Get-StagedContent -Root $root -Path $f
            if ($null -eq $content) {
                $results += @{ Status = 'UNREADABLE'; File = $f; Expected = $expected; Found = '' }
                continue
            }
            $r = Test-DocLink -Content $content -Expected $expected
            $results += @{ Status = $r.Status; File = $f; Expected = $expected; Found = $r.Found }
            if ($Fix -and $r.Status -eq 'MISSING') {
                $out = Repair-DocLink -FullPath (Join-Path $fixRoot ($f -replace '/', [IO.Path]::DirectorySeparatorChar)) -Expected $expected
                if ($out -eq 'fixed') { $fixed += 1; $restage += 1 }
            }
        }
    }
} else {
    $pathEntries = @()
    foreach ($e in $Paths) { foreach ($p in (([string]$e) -split ',')) { $t = $p.Trim(); if ($t -ne '') { $pathEntries += $t } } }
    $checked = @()
    foreach ($entry in $pathEntries) {
        $rel = Resolve-WorktreePath -Root $root -Entry $entry
        if ($null -eq $rel) { $notSrc += 1; continue }
        $checked += $rel
    }
    Say ('mode = paths  fix = ' + $(if ($Fix) { 1 } else { 0 }) + '  paths = ' + $pathEntries.Count + '  src_sources = ' + $checked.Count + '  skipped_not_src_or_ext = ' + $notSrc)
    $fixRoot = $root.TrimEnd('\', '/')
    foreach ($f in $checked) {
        $expected = Get-ExpectedDocPath -SrcRel $f
        $full = Join-Path $fixRoot ($f -replace '/', [IO.Path]::DirectorySeparatorChar)
        if ($Fix) {
            $out = Repair-DocLink -FullPath $full -Expected $expected
            if ($out -eq 'fixed') { $fixed += 1 }
            elseif ($out -eq 'unreadable') {
                $results += @{ Status = 'UNREADABLE'; File = $f; Expected = $expected; Found = '' }
                continue
            }
        }
        if (-not (Test-Path -LiteralPath $full -PathType Leaf)) {
            $results += @{ Status = 'UNREADABLE'; File = $f; Expected = $expected; Found = '' }
            continue
        }
        $content = [IO.File]::ReadAllText($full)
        $r = Test-DocLink -Content $content -Expected $expected
        $results += @{ Status = $r.Status; File = $f; Expected = $expected; Found = $r.Found }
    }
}

$ok = 0
foreach ($r in $results) {
    switch ($r.Status) {
        'OK' { $ok += 1 }
        'MISSING' {
            $fail += 1
            Say ('MISSING ' + $r.File + '  expected = ' + $r.Expected)
        }
        'MISMATCH' {
            $fail += 1
            Say ('MISMATCH ' + $r.File + '  found = ' + $r.Found + '  expected = ' + $r.Expected)
        }
        'DUPLICATE' {
            $fail += 1
            Say ('DUPLICATE ' + $r.File + '  first = ' + $r.Found)
        }
        'UNREADABLE' {
            $fail += 1
            Say ('UNREADABLE ' + $r.File + '  expected = ' + $r.Expected)
        }
    }
}
if ($fixed -gt 0) {
    Say ('fixed = ' + $fixed + '  (worktree only)')
    if ($mode -eq 'staged') {
        Say ('FIXCMD pwsh -NoProfile -File tools/doc-link-check/doc-link-check.ps1 -TreeRoot "' + $root + '" -Report "<report>" -Staged -Fix')
        if ($restage -gt 0) {
            Say ('restage = ' + $restage + '  - run: git add <files above>, then commit again')
        }
    }
}
Say ('VERDICT fail=' + $fail)

$reportParent = Split-Path -Path ([IO.Path]::GetFullPath($Report)) -Parent
if ($reportParent -and -not (Test-Path -LiteralPath $reportParent -PathType Container)) {
    New-Item -ItemType Directory -Force -Path $reportParent | Out-Null
}
[IO.File]::WriteAllLines(([IO.Path]::GetFullPath($Report)), $script:lines, (New-Object Text.UTF8Encoding($false)))

exit $(if ($fail -gt 0) { 1 } else { 0 })
