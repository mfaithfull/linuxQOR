# Decimal API contract

`ParseDecimal` parses a Unicode digit sequence to its base-10 positional value.
`decimal.h` declares the function and `decimal.cpp` defines it. It consumes the
per-codepoint `digit_value` primitive through a `UCDFunctions` instance.

## What it guarantees

- Returns `std::optional<int64_t>`: the base-10 positional value, or
  `std::nullopt` on empty input, any non-Nd codepoint, or overflow past int64.
- Digits only - no sign, no grouping separators, no locale, no exponent, no
  whitespace. The UCD defines the numeric value of a digit string positionally;
  sign/locale/grouping are presentation concerns.
- Each digit contributes `digit_value * 10^position-from-right`. The overflow
  guard is `value > (INT64_MAX - d) / 10` -> `nullopt`.
- Totality: empty input yields `nullopt`; every non-Nd codepoint yields
  `nullopt`; overflow yields `nullopt`.

## Current state

- Implemented against the UCD 18.0.0 tables. The `digit_value` primitive is on
  `IUnicodeFunctions` (Nd-only, 0-9, `std::optional<uint8_t>`); `ParseDecimal`
  is a free function in qor_unicode mirroring `FullCaseMapping`/`CaseFoldMapping`.

## Assumptions

- The input is a decoded codepoint sequence in iteration order.
- Wiring `ParseDecimal` onto the string surface (`AbstractString`) or
  reconciling it with qor_text's ASCII `ToInteger`/`ToDouble` is out of scope
  for this item - a recorded follow-up.