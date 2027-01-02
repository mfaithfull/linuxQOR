# NoCheck contract

The do-nothing parameter check.

## What it is

`NoCheck` is the default check for `CheckedParam`: a class with a static
template `Check` that accepts any argument type and does nothing.

## The contract

- Choosing `NoCheck` — or naming nothing, since it is the default — registers
  the parameter without a verdict; the registration itself still happens,
  because `CheckedParam` derives from `ParamRegister`.
- A `NoCheck` parameter is not queued for a later check: the skip is `CheckedParam`'s,
  so the default parameter defers no work to `CallMade`.
- Because `Check` is a static template, no specialisation is needed per type:
  the protocol is simply "a static `Check` that takes the value".