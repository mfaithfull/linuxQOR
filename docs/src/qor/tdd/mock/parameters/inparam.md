# parameters/inparam.h contract

`InParam<T>` captures an actual argument: it wraps a pointer to the test's variable and
matches any argument (via `DontCare`). When the mocked function is called, the actual
argument value is written into the pointed-to location, so the test can inspect what the mock
received. Created with `In(t)`.

## Assumptions

- The pointer must remain valid until the call that fills it; nothing checks its liveness.
- The pointed-to type must be assignable from the argument type.