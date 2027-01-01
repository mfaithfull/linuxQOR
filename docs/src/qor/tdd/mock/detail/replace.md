# detail/replace.h contract

Static-function mocking: free functions have no vtable to rewire, so on supported platforms
the library patches the function's first machine instructions with a jump to the mock stub
and restores the original bytes when the patch is undone.

## Support is compile-time

`qor_pp_mock_cfuncsupport` is defined only for x86 builds (MSVC on Windows, GCC/Clang on
Linux, macOS via the guard noted below) and for ARM builds with GCC. On every other platform
the header contributes nothing, and the repository's static-function registration macros do
not exist. Known defect: the macOS arm of the support guard wraps a comparison expression in
`defined(...)`, which does not test what it reads as, so macOS static-function support is not
dependable.

## What Replace guarantees

- `Replace(funcptr, replacement)` backs up the original bytes, makes the region writable
  (`Unprotect`: VirtualProtect on Windows, mprotect elsewhere), writes the jump — a 32-bit
  relative jump on x86 when the target is near, otherwise an indirect jump through an inline
  target; on ARM a load-PC jump with an instruction-cache flush — and restores the backup on
  destruction.
- The repository owns the `Replace` objects, so patches live exactly as long as the
  repository and are undone by its destruction.
- Patching a free function that is already patched reuses the first patch: the repository
  records one stub per function and returns the existing registration for repeats.

## Assumptions

- Patching mutates executable code and assumes no other thread is executing the patched
  function while the patch is in place.
- The jump shapes are instruction-set specific; they hold for the x86/ARM encodings this
  header targets and no others.