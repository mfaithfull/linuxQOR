param(
    [Parameter(Mandatory = $true)][string]$Root,
    [Parameter(Mandatory = $true)][string[]]$Files,
    [string[]]$Markers = @()
)

$missing = @()
$present = 0
foreach ($rel in $Files) {
    $path = Join-Path $Root $rel
    if (Test-Path -LiteralPath $path) { $present++ } else { $missing += $rel }
}
Write-Output ("files: claimed = {0} of {1}" -f $present, $Files.Count)
if ($missing.Count -gt 0) {
    Write-Output ("missing ({0}):" -f $missing.Count)
    foreach ($m in $missing) { Write-Output ("  " + $m) }
}

$contents = @{}
foreach ($rel in $Files) {
    $path = Join-Path $Root $rel
    if (Test-Path -LiteralPath $path) { $contents[$rel] = Get-Content -LiteralPath $path -Raw }
}

foreach ($marker in $Markers) {
    $parts = $marker.Split('|', 2)
    if ($parts.Count -ne 2) { Write-Output ("marker spec invalid: " + $marker); continue }
    $name = $parts[0]
    $regex = $parts[1]
    $total = 0
    $filesHit = 0
    foreach ($rel in $contents.Keys) {
        $matches = [regex]::Matches($contents[$rel], $regex)
        if ($matches.Count -gt 0) { $filesHit++; $total += $matches.Count }
    }
    Write-Output ("marker {0}: {1} refs in {2} files" -f $name, $total, $filesHit)
}