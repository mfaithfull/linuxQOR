# currentprocess.h contract

Declares the linkage seam through which a library that implements
`ICurrentProcess` announces itself to the linker. The header exports nothing
of its own; it declares `ImplementsICurrentProcess()` as an import, creating a
requirement that some other linked library provides the exported definition.

## The implementer/consumer split

- A consumer of process context includes this header and calls
  `ImplementsICurrentProcess()`; the call resolves against the platform
  library that actually implements `ICurrentProcess`.
- An implementer includes `icurrentprocess.h` instead and defines the exported
  `ImplementsICurrentProcess()`. Mixing the two in one translation unit would
  give the same symbol both an import and an export declaration, which the
  linker rejects; the header comment records this as the reason implementers
  must not include it.
- The function is the only content of the header. It carries no state and
  makes no promise about which implementation is found, only that the
  declaration site forces the linker to resolve the symbol.

## Relationship to the interface

`ICurrentProcess` itself lives in `icurrentprocess.h` and describes the
process-wide context: affinity and priority, with defaults that report
"unsupported" rather than failing. This header is about linkage only; the
contract of the context itself is recorded there and in
`icurrentthread.md` for the thread counterpart.