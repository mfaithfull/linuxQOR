param(
    [ValidateRange(1, 100)]
    [int]$Count = 1
)

$ErrorActionPreference = 'Stop'

$uri = "https://guidgenerator.com/api/v4?count=$Count"
$response = Invoke-RestMethod -Uri $uri -Method Get

if (-not $response.uuids -or $response.uuids.Count -lt $Count) {
    Write-Output "VERDICT fail=1 (api returned $($response.uuids.Count) of $Count uuids)"
    exit 1
}

foreach ($uuid in $response.uuids) {
    $g = [Guid]$uuid
    $b = $g.ToByteArray()
    $d1 = [int]$b[0] -bor ([int]$b[1] -shl 8) -bor ([int]$b[2] -shl 16) -bor ([int]$b[3] -shl 24)
    $d2 = [int]$b[4] -bor ([int]$b[5] -shl 8)
    $d3 = [int]$b[6] -bor ([int]$b[7] -shl 8)
    $tail = ($b[8..15] | ForEach-Object { "0x{0:x2}" -f $_ }) -join ', '
    Write-Output $uuid
    Write-Output ("{{0x{0:x8}, 0x{1:x4}, 0x{2:x4}, {{{3}}}}}" -f $d1, $d2, $d3, $tail)
}

Write-Output "VERDICT fail=0"
