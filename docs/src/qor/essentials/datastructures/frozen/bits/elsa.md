# frozen bits elsa contract

Derived from the Frozen library by QuarksLab (Apache-2.0, attribution
kept after the QOR header). `elsa<T>` is the default integral hash for
the frozen containers: a seeded multiply-xor-shift finaliser over the
integral value, mixed with the seed before the rounds.

- The primary template static-asserts that `T` is integral or enum;
  every other type must be handled by an `elsa` specialisation (the
  frozen string and std-string specialisations live in the sibling
  headers).
- `elsa<void>` is the dispatcher: its call operator forwards to
  `elsa<T>` for the actual argument type, which lets generic code name
  one hash object and have it select the right specialisation.
- `anna<T>` is an alias of `elsa<T>`, kept for compatibility with the
  upstream name used as the unordered container default.

The hash quality is the upstream elsa finaliser's; it is tuned for the
small constexpr tables of the frozen containers, not for adversarial
inputs.