# SourceList

Stateless statics over the process-global Setup API source list.

## Contract

- No instance state; every member is static over process-global state.
- `Set`, `Add`, `Remove`, `CancelTemporary` mutate the process-global list and are compile-verified only
  (D151). The A/W pairs collapse to wide-only; the `.cpp` selects the `W` export.
- **`Query` folds `SetupQuerySourceListW` + `SetupFreeSourceListW`** into one RAII-in-cpp call (D161 section 3):
  the raw `PCWSTR**` never crosses the boundary, and the free runs on every exit path via a file-local guard's
  destructor. This is the D161 section 6 live case - it succeeds on any host; the vector may be empty.
- The `SSF_*` flag family has no phase-2 mirrored enum, so flags pass through as `unsigned long` (D159 section 1
  precedent).

## Assumptions

- The source list is process-global; concurrent mutation from other threads is not coordinated.
- `SetupPromptForDisk` is interactive UI and is assigned to `DeviceManager`, not here.

## Related

- `devicemanager.h` - the disk prompt.