# function_cast

## Contract

`function_cast<T>()` provides runtime type-checked casting from `TypeErasedFunction` to concrete function types (`Function<T>` or `MemberFunction<T>`).

## Overloads

### Function Type Cast

```cpp
template <typename T, typename = std::enable_if_t<std::is_function<T>::value>>
Function<T>& function_cast(TypeErasedFunction& function);

template <typename T, typename = std::enable_if_t<std::is_function<T>::value>>
const Function<T>& function_cast(const TypeErasedFunction& function);
```

**Usage**: Cast to a function type directly
```cpp
TypeErasedFunction& te = ...;
Function<int(int)>& func = function_cast<int(int)>(te);
```

### Function Pointer Type Cast

```cpp
template <typename T, typename = std::enable_if_t<IsFunctionPointer<T>::value>>
Function<typename FunctionTraits<T>::FunctionType>& function_cast(TypeErasedFunction& function);
```

**Usage**: Cast using function pointer type syntax
```cpp
int Foo(int);
Function<int(int)>& func = function_cast<decltype(&Foo)>(te);
```

### Member Function Pointer Cast

```cpp
template <typename T, typename = std::enable_if_t<std::is_member_function_pointer<T>::value>>
MemberFunction<T>& function_cast(TypeErasedFunction& function);
```

**Usage**: Cast to a member function type
```cpp
MemberFunction<void (Object::*)(int)>& mf = function_cast<decltype(&Object::Foo)>(te);
```

## Guarantees

1. **Runtime Type Check**: Cast succeeds only if the type-erased function's `type_id()` matches the target type's ID
2. **Invalid Cast**: Raises `Error::kInvalidCast` if types don't match
3. **Const Correctness**: Const and non-const overloads preserve constness

## Type Safety

The cast is safe because:
- Type IDs uniquely identify function types within a process
- Type IDs are checked at runtime before the static cast
- Mismatched types raise a fatal error

## Limitations

- Type IDs are process-local; cannot be used across processes or DLL boundaries
- Cast fails if the type-erased function was never initialized (type_id is 0)

## Error Handling

- `Error::kInvalidCast`: "Invalid type cast. Actual types do not match."

Raised via `check()` which calls `serious()` on failure.