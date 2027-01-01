# MemberFunction<MemberFuncPtr>

## Contract

`MemberFunction<MemberFuncPtr>` encapsulates a member function pointer, enabling it to be stored and called later with an object instance. It derives from `TypeErasedFunction` and supports type erasure.

## Construction

### From Member Function Address

```cpp
MemberFunction<void (Object::*)(int)> mf = MemberFunction<void (Object::*)(int)>::FromMemberFunction<&Object::Foo>();
// or use macro:
auto mf = qor_pp_make_function(&Object::Foo);
```

**Guarantees**:
- No heap allocation; stores member function address directly
- Type is deduced at compile time from the member function pointer type
- Cannot be used with overloaded functions (must use explicit template syntax)

### Default Constructor

Creates an empty, uninitialized `MemberFunction`.

## Invocation

```cpp
ReturnType result = mf(object, args...);
```

**Preconditions**:
- Function must not be null (checked via `debug_check`)
- Object must have compatible const/volatile qualifications with the member function
- Arguments must be convertible to the member function's argument types

**Postconditions**:
- Returns the result of the member function call
- Object is passed as first argument (lvalue reference for const functions)

## Type Traits

Provides:
- `Traits`: `FunctionTraits<MemberFuncPtr>`
- `FunctionType`: The function type (e.g., `void(int)`)
- `FunctionPointerType`: The member function pointer type
- `ReturnType`: The return type
- `ArgTypes`: Tuple of argument types
- `ClassType`: The class type (with const/volatile qualifications)
- `kIsConst`: Whether the member function is const
- `kIsVolatile`: Whether the member function is volatile

## Const/Volatile Handling

The `ClassType` carries the same const/volatile qualifications as the member function:
- Const member functions: `ClassType` is `const Class`
- Volatile member functions: `ClassType` is `volatile Class`
- Non-const/non-volatile: `ClassType` is `Class`

This ensures type-safe invocation where the object's qualifications match the member function's.

## Usage Patterns

### Standalone Member Function

```cpp
MemberFunction<void (Object::*)(int)> mf = qor_pp_make_function(&Object::Foo);
Object obj;
mf(obj, 42);
```

### Bound to Function

```cpp
MemberFunction<void (Object::*)(int)> mf = qor_pp_make_function(&Object::Foo);
Function<void(int)> func(mf, &obj);
func(42);
```

## Integration with Function

`MemberFunction` can be converted to a `Function` by binding it to an object:
- Raw pointer: Caller manages lifetime
- Shared pointer: `Function` keeps object alive

## Limitations

- Cannot take member function pointers as runtime values (must be template arguments)
- Overloaded member functions require explicit template syntax
- Object qualifications must match at call time

## Error Handling

- `Error::kInvalidFunction`: Member function is null when invoked
- Object qualification mismatches are caught at compile time via template constraints