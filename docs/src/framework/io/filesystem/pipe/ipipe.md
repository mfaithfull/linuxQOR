# ipipe.h — Pipe linker probe

`ipipe.h` is the linker-probe header for the `Pipe` family, mirroring `ifile.h`.

- Declares `bool ImplementsPipe(void)` with the `qor_pp_module_requires(Pipe)`
  idiom: `qor_pp_import` inside the `QOR_FILESYSTEM` module, `qor_pp_export`
  otherwise. Every library providing a `Pipe` implementation exports
  `ImplementsPipe()` so the linker can find it (probe body lives in
  `winqor_filesystem`'s `pipe.cpp`).
- No portable types are declared here (unlike `ifile.h`, which declares
  `filesystem::Index`/`Type`/`Whence`); those come from `fileindex.h` /
  `path.h`. The previously-empty `qor::io::filesystem` namespace block was
  removed as dead drift.
