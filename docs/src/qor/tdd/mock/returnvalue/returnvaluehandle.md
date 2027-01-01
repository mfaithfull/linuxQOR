# returnvalue/returnvaluehandle.h contract

`ReturnValueHandle<T>` is the "is a return value configured, and what is it" slot inside a
`TCall`.

## Guarantees

- `set()` reports whether a wrapper has been assigned; `value()` fetches the configured
  value through the wrapper; assignment takes ownership of the wrapper.
- The void specialisation folds "no result needed" in: `set()` is always true and `value()`
  does nothing, so void calls never reach the no-result-set-up report path (tcall.md).

## Assumptions

- `value()` on the non-void handle assumes a wrapper was assigned; the caller checks `set()`
  first.