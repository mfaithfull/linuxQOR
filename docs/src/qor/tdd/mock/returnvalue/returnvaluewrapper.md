# returnvalue/returnvaluewrapper.h contract

`ReturnValueWrapper<T>` is the type-erased interface for "the value a mocked call returns":
one virtual `value()` accessor, owned by the call's return-value handle.

Concrete implementations decide how the value is produced or stored; see
returnvaluewrappercopy.md for the copy-based implementation the `Return` configuration uses.