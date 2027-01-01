# parameters/outparam.h contract

`OutParam<T>` imposes a value onto an actual argument: it stores a copy of the test's value,
matches any argument (via `DontCare`), and when the mocked function is called the actual
argument receives the stored value — the standard way to fake out-parameters. Created with
`Out(t)`.

## Assumptions

- The stored value is a copy taken at configuration time; later changes to the test's value
  do not reach the mock.
- The actual argument type must be assignable from the stored value (or from the value
  behind a pointer target, for pointer out-arguments).