---
Type: Tool
Scripts:
  - File: tools/new-guid/new-guid.ps1
    Usage: "[-Count <n>] (default 1; 1..100)"
    Output: "stdout only - per GUID: the GUID string, then the C++ GUID struct initializer; ends with VERDICT fail=0/1"
---

# new-guid

## What it does

Fetches one (or n) fresh GUID(s) from the guidgenerator.com API
(`GET https://guidgenerator.com/api/v4?count=n`, JSON `{version, count,
uuids:[...]}`) and prints each as both the canonical string and the C++
`GUID` struct initializer form used for type registration
(`{0x…, 0x…, 0x…, {0x…, …}}`, e.g. `SocketGUID` at
`src/framework/io/network/socket.h:67`). Reusable for any type that needs
a `qor_pp_declare_guid_of` value.

## Contract

- Args: `-Count` (optional, default 1, range 1..100) - task-neutral.
- Writes nothing; reports to stdout. Exits 1 with `VERDICT fail=1` when
  the API returns fewer uuids than requested.
- Needs network access to guidgenerator.com.

## Provenance

Created for the AddSecureSockets plan (DefineTlsConfigContract, C4) to
mint the `SecureSocket` GUID. Bug found and fixed during creation:
PowerShell's `-shl` on a `[byte]` operand truncates to byte (returns 0
for any shift >= 1), so each `ToByteArray()` element must be cast to
`[int]` before shifting; the little-endian assembly of Data1/Data2/Data3
from `Guid.ToByteArray()` is otherwise correct.
