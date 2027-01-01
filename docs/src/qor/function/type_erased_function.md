# TypeErasedFunction

## Contract

`TypeErasedFunction` is the base class for all type-erased function wrappers in the `qor::tef` namespace. It stores function pointers and associated objects with type erasure, enabling storage of heterogeneous callable objects.

## Guarantees

1. **Type Identity**: Each `TypeErasedFunction` instance carries a runtime type ID (`TypeId`) that identifies the actual function type it encapsulates
2. **Copy/Move Safety**: Copy and move operations preserve type information and correctly handle associated objects
3. **Type Compatibility**: Copy assignment only succeeds if the target's type ID matches the source's (or target is uninitialized)
4. **Null Safety**: Default-constructed instances are null and cannot be called; `operator bool()` and comparison operators check validity

## Invariants

- `type_id_` is immutable once set (cannot change after construction or copy/move)
- `func_ptr_` points to an auxiliary function that undoes type erasure and performs the actual call
- `object_` (`TypeErasedObject`) holds any associated external object, stored object, or lambda

## Assumptions

- Derived types (`Function<T>`, `MemberFunction<T>`) set the type ID at construction and provide the actual call mechanism
- Copy/move constructors correctly transfer ownership of stored objects
- Type IDs are process-local and not serializable, not shareable across processes, not usable across DLL boundaries

## Usage Notes

- Direct invocation is not supported; derived types provide the `operator()`
- Type-erased functions can be stored in `std::vector<TypeErasedFunction>` or similar containers
- Use `function_cast<T>()` to recover the concrete type with runtime type checking

## Type IDs

Type IDs are generated via `get_type_id<T...>()` which uses:
- Function address reinterpretation (standard builds)
- Static variable address (MSVC Release with COMDAT folding)

Type IDs must not be serialized, shared across processes, or used across Windows DLL boundaries.