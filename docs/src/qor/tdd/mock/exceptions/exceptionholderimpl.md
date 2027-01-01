# exceptions/exceptionholderimpl.h contract

The definition of `ExceptionHolder::Create<T>`: wraps a concrete exception value in an
`ExceptionWrapper<T>`.

Kept separate from the interface header so consumers of the interface do not pull in the
wrapper; the umbrella includes it after both the interface and the wrapper, which is the
order `Create` needs.