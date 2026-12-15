# frozen bits hash_string contract

Derived from the Frozen library by QuarksLab (Apache-2.0, attribution
kept after the QOR header). Two constexpr string hashes over any
range-of-characters container.

- The unseeded form is DJB2: start at 5381, then `d * 33 + c` per
  character.
- The seeded form is FNV-1a: the seed is folded into the offset basis
  before the first multiply by the FNV prime, then each character is
  xored and multiplied. The result has its low eight bits dropped — an
  upstream choice, made experimentally, that trades a little entropy for
  better spread in the small perfect-hash tables.

Both are constexpr and allocation-free; quality is adequate for the
frozen containers' use, not for cryptographic or adversarial purposes.