# RegKey

Move-only RAII close-handle over the native `HKEY` returned by the Setup API's registry-key members.

## Contract

- Owns an `HKEY` held as `qor::platform::win::PrimitiveHandle`. The destructor closes the key via
  `RegistryApi::RegCloseKey` unless the handle was `Detach()`ed.
- **Detach-then-close ordering is a guarantee.** The handle is cleared *before* the close call, so a
  `RegCloseKey` that raises cannot leave a non-null `PrimitiveHandle` behind. A `PrimitiveHandle` that dies
  non-null raises a warning that escalates to a throw when no issue handler is on the stack; throwing while
  another exception is unwinding is terminate. This ordering is deliberate and must survive a rewrite.
- Move-only: copy is deleted; move transfers the handle and nulls the source.
- `operator bool` / `IsNull` report whether a key is held. `ptr()` / `pptr()` expose the raw handle for
  cross-translation-unit use (the install surface passes an `HKEY` to the SDK).
- A null `HKEY` from a failed Setup call folds into a null `RegKey`; no exception is raised for that case.

## Assumptions

- The key is closed with `RegCloseKey` only. `RegKey` is a close-handle, not a registry API - it reads and
  writes nothing through the key itself.
- `winqor_api_registry` (the close-only advapi32 wrapper, D148) is a link dependency; the SDK `HKEY` type is
  named only in the `.cpp`.

## Related

- `api_layer/registry` - `RegistryApi::RegCloseKey`.
- The device, interface and class reg-key verbs that produce a `RegKey` live in `deviceinfolist`,
  `deviceinterface` and `classinfo`.