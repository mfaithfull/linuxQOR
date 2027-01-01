# ExtraInformation contract

`extra_information` renders the value detail of a comparison failure into the failure
message. It is selected by the `failure` exception according to whether the expected and
actual types support streaming.

## Behaviour

- The general template prints nothing at all: for types without stream support the failure
  message carries only location and expression text.
- The specialised template, chosen when stream support is present, appends a newline and
  then two labelled lines: the expected value prefixed by its demangled expected type, and
  the actual value prefixed by its demangled actual type, in the form
  "expected: (type) value != actual: (type) value".
- Type names are demangled through the platform compiler facility, so messages read with
  real type names rather than mangled identifiers.
- Values are streamed into the message at throw time; nothing is stored beyond the finished
  string.

## Guarantees and assumptions

- The helper assumes both types are streamable exactly when the probe that selected this
  specialisation said so; it does not re-check.
- It writes to the provided string stream only, and returns nothing; the caller owns the
  stream and the message assembly.