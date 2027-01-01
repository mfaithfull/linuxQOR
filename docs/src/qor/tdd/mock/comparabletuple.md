# comparabletuple.h contract

The argument matcher and store behind `TCall::With`: a tuple of the values a test wrote,
comparable against the tuple of values an actual call passed.

## Interface and implementation

- `ComparableTupleBase` is the virtual interface: print (narrow and wide), `equals` against
  the actual call tuple, and `assignInOut` to propagate in/out wrapper values.
- `ComparableTuple<std::tuple<Args...>, CArgs...>` derives from `std::tuple<CArgs...>` (the
  test's values) and the base interface. Equality is the tuple's element-wise `operator==`,
  which is what makes wildcards work: `_`, `In` and `Out` derive from `DontCare`, whose
  `operator==` accepts anything (parameters/dontcare.md).
- `assignInOut` walks the mocked signature's parameter positions and applies the in/out rules
  (parameters/assignsingle.md): in-parameter targets receive the actual values, out-parameter
  values are written into the actual arguments.
- Printing uses the tuple printer (printing/argumentprinter.md), so report text renders the
  configured arguments.

## Assumptions

- Equality requires the configured tuple to have exactly the mocked signature's arity, and
  the in/out walk is sized by the mocked signature, so `With(...)` must supply one entry per
  parameter.
- Element types must support `operator==` for comparison and `operator<<` for printing,
  unless they are wildcards or the test supplies its own operators.