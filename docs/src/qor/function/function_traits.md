# Function Traits

## Contract

`FunctionTraits` provides compile-time type information for function types, function pointer types, and member function pointer types. It extracts return types, argument types, class types (for member functions), and const/volatile qualifications.

## FunctionTraits<T>

```cpp
template <typename T>
using FunctionTraits = internal::FunctionTraitsImpl<std::remove_reference_t<T>>;
```

**Purpose**: Provides traits for function types, function pointers, and member function pointers

**Supported Types**:
- Function types: `Return(Args...)`
- Function pointer types: `Return (*)(Args...)`
- Member function pointer types: `Return (Class::*)(Args...)` with const/volatile variants

## Provided Types

### Common to All Specializations

- **Return**: The return type
- **Args**: `std::tuple<Args...>` - tuple of argument types
- **FunctionType**: The function type `Return(Args...)`
- **FunctionPointerType**: The function pointer type
- **kNumArgs**: Number of arguments (enum)

### Member Function Specializations

- **Class**: The class type (with const/volatile qualifications applied)
- **TypeErasedCallType**: Type-erased call signature `Return(*)(void*, Args...)`
- **kIsConst**: Whether the member function is const (enum bool)
- **kIsVolatile**: Whether the member function is volatile (enum bool)

## Specializations

### Function Type

```cpp
template <typename Return_, typename... Args_>
struct FunctionTraitsImpl<Return_(Args_...)> {
    using Return = Return_;
    using Args = std::tuple<Args_...>;
    using FunctionType = Return_(Args_...);
    using FunctionPointerType = Return_(*)(Args_...);
    enum : size_t { kNumArgs = sizeof...(Args_) };
};
```

### Function Pointer Type

```cpp
template <typename Return_, typename... Args_>
struct FunctionTraitsImpl<Return_ (*)(Args_...)> {
    using Return = Return_;
    using Args = std::tuple<Args_...>;
    using FunctionType = Return_(Args_...);
    using FunctionPointerType = Return_(*)(Args_...);
    enum : size_t { kNumArgs = sizeof...(Args_) };
};
```

### Member Function Pointer (Non-Const, Non-Volatile)

```cpp
template <typename Class_, typename Return_, typename... Args_>
struct FunctionTraitsImpl<Return_ (Class_::*)(Args_...)> {
    using Return = Return_;
    using Args = std::tuple<Args_...>;
    using Class = Class_;
    using FunctionType = Return_(Args_...);
    using FunctionPointerType = Return_ (Class_::*)(Args_...);
    using TypeErasedCallType = Return_(*)(void*, Args...);
    enum : bool { kIsConst = false, kIsVolatile = false };
};
```

### Member Function Pointer (Const)

```cpp
template <typename Class_, typename Return_, typename... Args_>
struct FunctionTraitsImpl<Return_ (Class_::*)(Args_...) const> {
    using Class = const Class_;  // Class qualification added
    using TypeErasedCallType = Return_(*)(const void*, Args...);
    enum : bool { kIsConst = true, kIsVolatile = false };
};
```

### Member Function Pointer (Volatile)

```cpp
template <typename Class_, typename Return_, typename... Args_>
struct FunctionTraitsImpl<Return_ (Class_::*)(Args_...) volatile> {
    using Class = volatile Class_;
    using TypeErasedCallType = Return_(*)(volatile void*, Args...);
    enum : bool { kIsConst = false, kIsVolatile = true };
};
```

### Member Function Pointer (Const Volatile)

```cpp
template <typename Class_, typename Return_, typename... Args_>
struct FunctionTraitsImpl<Return_ (Class_::*)(Args_...) const volatile> {
    using Class = const volatile Class_;
    using TypeErasedCallType = Return_(*)(const volatile void*, Args...);
    enum : bool { kIsConst = true, kIsVolatile = true };
};
```

## Helper Types

### FilteredArgs

```cpp
template <template <typename> class Filter>
using FilteredArgs = std::tuple<Filter<Args_>...>;
```

**Purpose**: Applies a template filter to all argument types

**Usage**: `FunctionTraits<void(int, double)>::FilteredArgs<std::add_lvalue_reference_t>`

### DecayedArgs

```cpp
using DecayedArgs = decltype(std::make_tuple(std::declval<Args_>()...));
```

**Purpose**: Tuple of argument types with references decayed to value types

**Usage**: Strips reference qualifiers from argument types

## CopyCV<T, CV>

```cpp
template <typename T, typename CV>
using CopyCV = typename internal::CopyCVImpl<std::remove_cv_t<T>, CV>::type;
```

**Purpose**: Copies const/volatile qualifiers from one type to another

**Special Behavior for Function Types**:
```cpp
template <typename Return, typename... Args, typename CV>
struct CopyCVImpl<Return(Args...), CV> {
    // Applies const/volatile to the function type itself
    using type = std::conditional_t<
        std::is_const<CV>::value && std::is_volatile<CV>::value,
        Return(Args...) const volatile,
        std::conditional_t<std::is_const<CV>::value, Return(Args...) const,
            std::conditional_t<std::is_volatile<CV>::value, Return(Args...) volatile, 
                Return(Args...)>>>;
};
```

**Note**: `std::add_const` and `std::add_volatile` with function types do not work for overload disambiguation, so a custom implementation is used.

**Usage**: Enforces const/volatile matching in member function bindings
```cpp
template <typename Object, CopyCV<FunctionType, Object> Object::*func_ptr>
static Function FromMemberFunction(Object* object);
```

## CallableType<Callable>

```cpp
template <typename Callable>
using CallableType = std::enable_if_t<std::is_member_function_pointer<
    decltype(&std::remove_reference_t<Callable>::operator())>::value,
    decltype(&std::remove_reference_t<Callable>::operator())>;
```

**Purpose**: Extracts the member function pointer type of a callable's `operator()`

**Guarantees**:
- Returns the `operator()` member function pointer type if exactly one exists
- Fails to compile if there are zero or multiple `operator()` overloads

**Usage**: Type deduction for lambdas and functors
```cpp
auto func = make_function([](int x) { return x; });
// CallableType deduces: void (lambda_type::*)(int)
```

## Usage Examples

### Extract Function Information

```cpp
using Traits = FunctionTraits<void(int, double)>;
static_assert(std::is_same_v<Traits::Return, void>);
static_assert(Traits::kNumArgs == 2);
```

### Member Function Qualification

```cpp
using Traits = FunctionTraits<void (Object::*)(int) const>;
static_assert(std::is_same_v<Traits::Class, const Object>);
static_assert(Traits::kIsConst);
static_assert(!Traits::kIsVolatile);
```

### Type-Erased Call Signature

```cpp
using Traits = FunctionTraits<int (Object::*)(double) const>;
// TypeErasedCallType: int(*)(const void*, double)
```

## Limitations

- Does not support function references (must be pointers or types)
- Does not support member function references
- `CallableType` fails for callables with overloaded `operator()`

## Integration

Used extensively by:
- `Function<T>`: Extracts return type, argument types
- `MemberFunction<T>`: Extracts class type, qualifications
- `make_function`: Type deduction for all creation methods
- `function_cast`: Type compatibility checking

## Performance

All operations are compile-time (no runtime cost):
- Type extraction via template specialization
- Qualification checking via `std::is_const`, `std::is_volatile`
- Argument counting via `sizeof...`