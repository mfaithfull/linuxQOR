# Function<Return(Args...)>

## Contract

`Function<Return(Args...)>` is a typed function wrapper that provides type-erased callable objects with the interface and semantics of `std::function`, but with potentially faster call times and type erasure support.

## Construction Methods

### From Free/Static Function Address

```cpp
Function<void(int)> func = Function<void(int)>::FromFunction<&Foo>();
// or use macro:
auto func = qor_pp_make_function(&Foo);
```

**Guarantees**: 
- No heap allocation; stores function address directly
- Type is deduced at compile time
- Cannot be used with overloaded functions (must use explicit template syntax)

### From Member Function + Object Pointer

```cpp
Object obj;
Function<void(int)> func = Function<void(int)>::FromMemberFunction<Object, &Object::Foo>(&obj);
```

**Guarantees**:
- No heap allocation; stores member function address and object pointer
- Caller must ensure object validity at call time
- Const/volatile qualifications must match (enforced by `CopyCV` constraint)
- Raises `Error::kInvalidObject` if object pointer is null

### From Member Function + Shared Pointer

```cpp
auto obj = std::make_shared<Object>();
Function<void(int)> func = Function<void(int)>::FromMemberFunction<Object, &Object::Foo>(obj);
```

**Guarantees**:
- Function holds a copy of the shared pointer, keeping object alive
- Copying the Function creates additional shared pointer copies
- Raises `Error::kInvalidObject` if shared pointer is null

### From MemberFunction + Object

```cpp
MemberFunction<void (Object::*)(int)> mf = qor_pp_make_function(&Object::Foo);
Function<void(int)> func(mf, &obj);  // or func(mf, shared_obj);
```

**Guarantees**:
- Enables separating member function extraction from object binding
- Same const/volatile and lifetime rules as direct binding

### From Callable (Lambda, Functor, std::function, std::bind result)

```cpp
Function<void(int)> func = [](int x) { std::cout << x; };
```

**Guarantees**:
- Callable is stored in heap (copied or moved depending on argument)
- Callable type must be copy-constructible
- Operator() must have convertible argument and return types
- Non-explicit constructor allows implicit conversion syntax

## Invocation

```cpp
Return result = func(args...);
```

**Preconditions**:
- Function must not be null (checked via `debug_check` in non-NDEBUG builds)
- For member functions, the bound object must be valid

**Postconditions**:
- Returns the result of the underlying call

## Assignment

- Callable assignment: Same as callable constructor, replaces current function
- nullptr assignment: Clears the function, making it null

## Type Traits

Provides:
- `FunctionType`: The function type `Return(Args...)`
- `FunctionPointerType`: Function pointer type `Return (*)(Args...)`
- `ReturnType`: The return type `Return`
- `ArgTypes`: Tuple of argument types `std::tuple<Args...>`
- `kNumArgs`: Number of arguments

## Performance Notes

- Function addresses and member functions with raw pointers: No heap allocation
- Lambdas and callables: Heap allocation required (size depends on captures)
- Call path: Single indirect call through type-erased function pointer, then direct call

## Limitations

- Cannot take function pointers as runtime values (must be template arguments)
- Overloaded functions require explicit template syntax to disambiguate
- Callable objects must be copy-constructible (no move-only callables)

## Error Handling

Errors are raised via the `check()` and `debug_check()` macros:
- `Error::kInvalidFunction`: Function is null when invoked
- `Error::kInvalidObject`: Object pointer is null at construction or call time
- `Error::kIncompatibleType`: Type-erased copy/move with incompatible types