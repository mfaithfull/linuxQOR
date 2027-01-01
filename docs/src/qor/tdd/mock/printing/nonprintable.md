# printing/nonprintable.h contract

`NotPrintable` is a placeholder constructible implicitly from any value and streamed as
`???` — a rendering aid for argument positions whose type has no stream operator.

It is not wired into matching: no equality operator is provided, so it cannot take part in
argument comparison on its own. The library does not use it internally; it is kept as a
compatibility placeholder from the upstream library.