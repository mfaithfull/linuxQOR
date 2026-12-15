# frozen random contract

Derived from the Frozen library by QuarksLab (Apache-2.0, attribution
kept after the QOR header). A constexpr linear congruential engine for
seeding the perfect-hash table construction in the unordered frozen
containers.

- `linear_congruential_engine<UIntType, a, c, m>` implements the standard
  LCG contract: `seed`, `operator()`, `discard`, `min`, `max`, and
  equality over the internal state. The intermediate product is computed
  in a wider unsigned type selected by `bits::select_uint_least_t` so
  the multiply-accumulate cannot overflow before the modulo.
- `minstd_rand0` and `minstd_rand` are the standard Leiserson-variant
  parameters; `default_prg_t` aliases `minstd_rand` and is what the
  frozen unordered containers use by default.

The engine is for deterministic constexpr table building, not for
general-purpose randomness; its statistical quality is that of a
minimal-standard LCG. Upstream Frozen semantics apply otherwise.