# frozen bits defines contract

This file is a QOR-authored adaptation layer, not an upstream Frozen
file: it replaces the Frozen library's own feature-detection macros
with QOR's `qor_pp_*` names.

- `qor_pp_has_string_view` and `qor_pp_has_char8_t` are defined
  unconditionally; QOR assumes a toolchain that always provides them.
- `qor_pp_has_deduction_guides` is defined only when the library feature
  macro shows deduction-guide support.
- Commented-out remnants record upstream Frozen configuration points
  (MSVC detection, C++17 baseline, constexpr string) that QOR does not
  need because QOR requires C++20.

The contract is that every frozen header may test these three macros
instead of probing standard-library features itself; removing a macro
here disables the corresponding frozen capability.