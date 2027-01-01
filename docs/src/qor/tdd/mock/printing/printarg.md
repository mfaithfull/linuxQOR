# printing/printarg.h contract

`printArg<T>::print` streams a single argument to a narrow or wide stream, optionally with a
leading comma — the per-argument primitive for building call-report text. It requires an
`operator<<` for the argument type.

Tuple-level rendering is done by printing/argumentprinter.h; this helper is the older
per-argument form and is not referenced by the current tuple printer.