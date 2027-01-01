# detail/config.h contract

Internal configuration gate. Includes the public `config.h` and then
enforces that reflection is enabled.

## Guarantees

- If `qor_pp_refl_enabled` is zero, a `#error` is emitted with guidance
  on how to enable reflection. This prevents silent compilation of
  reflection-dependent code on unsupported toolchains.
- All other detail headers include this file first, so the gate is
  checked before any reflection machinery is parsed.

## Assumptions

- The public `config.h` must be included before this file so that the
  macros are defined. This is guaranteed by the include path.