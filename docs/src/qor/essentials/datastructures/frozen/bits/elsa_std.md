# frozen bits elsa_std contract

Derived from the Frozen library by QuarksLab (Apache-2.0, attribution
kept after the QOR header). Specialises `elsa` for the standard-library
string types so frozen containers can hash `std::string` and
`std::string_view` keys: both delegate to `bits::hash_string.h`.

The `std::basic_string_view` specialisation is guarded by
`qor_pp_has_string_view` (always defined in QOR, see
`bits/defines.md`). Everything else follows upstream Frozen semantics.