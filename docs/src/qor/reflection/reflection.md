# reflection.h contract

Aggregation header for qor_reflection. Including it pulls in all public
reflection facilities in one step: the tuple-like access interface, name
access, traits, comparison and hashing operations, IO manipulators, the
`qor_pp_refl_functions_for` macro, and the std-like functors.

## Guarantees and assumptions

- It is a convenience umbrella, not a module boundary: it declares nothing
  and owns no state. Consumers may include it freely.
- It assumes C++14 or later. On compilers that do not support C++14
  (`__cplusplus < 201402L` on non-MSVC, or `_MSC_VER <= 1900` on MSVC),
  `qor_pp_refl_enabled` is zero and the reflection machinery is compiled
  out. Code that includes this header must guard runtime behaviour with
  `qor_pp_refl_enabled` or ensure the translation unit is not compiled on
  unsupported toolchains.
- The header pulls in `config.h` first so that all configuration macros
  are established before the headers that depend on them are parsed.