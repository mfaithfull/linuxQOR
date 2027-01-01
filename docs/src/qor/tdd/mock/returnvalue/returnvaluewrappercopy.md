# returnvalue/returnvaluewrappercopy.h contract

The copy-based `ReturnValueWrapper`: `Return(value)` stores a copy of the configured value and
hands it back on every handled call.

## Guarantees

- The stored value is a copy: a `const T&` return type stores a plain `T`, so the wrapper
  owns the value it returns.
- The `std::reference_wrapper` specialisation stores a reference instead of a copy, so a
  reference-returning mocked function can hand back a reference to an object the test owns;
  the referent must outlive the calls that return it.

## Assumptions

- The returned value's lifetime is tied to the call record: a reference-returning mock hands
  out references into the wrapper's storage, which lives as long as the registration.