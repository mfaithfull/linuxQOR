# Type Traits

## Contract

Provides type trait utilities for detecting and categorizing function types, member function types, and smart pointer types within the `qor::tef` namespace. These traits enable compile-time type checking and SFINAE-based overload resolution.

## Type Detection Traits

### IsFunction<T>

```cpp
template <typename T>
using IsFunction = internal::IsFunctionImpl<std::remove_cv_t<std::decay_t<T>>>;
```

**Purpose**: Detects if `T` is a `tef::Function<T>` instantiation

**Implementation**: Specialization on `Function<T>` derives from `std::true_type`, all others from `std::false_type`

**Usage**: 
```cpp
static_assert(IsFunction<Function<void(int)>>::value);
static_assert(!IsFunction<int(*)(int)>::value);
```

### IsMemberFunction<T>

```cpp
template <typename T>
using IsMemberFunction = internal::IsMemberFunctionImpl<std::remove_cv_t<std::decay_t<T>>>;
```

**Purpose**: Detects if `T` is a `tef::MemberFunction<T>` instantiation

**Implementation**: Specialization on `MemberFunction<T>` derives from `std::true_type`

**Usage**:
```cpp
static_assert(IsMemberFunction<MemberFunction<void (Object::*)(int)>>::value);
```

### IsUniquePtr<T>

```cpp
template <typename T>
using IsUniquePtr = internal::IsUniquePtrImpl<std::remove_cv_t<std::decay_t<T>>>;
```

**Purpose**: Detects if `T` is a `std::unique_ptr` (with any deleter)

**Implementation**: Specialization on `std::unique_ptr<T, Deleter>` derives from `std::true_type`

**Usage**:
```cpp
static_assert(IsUniquePtr<std::unique_ptr<int>>::value);
static_assert(IsUniquePtr<std::unique_ptr<int, CustomDeleter>>::value);
```

### IsSharedPtr<T>

```cpp
template <typename T>
using IsSharedPtr = internal::IsSharedPtrImpl<std::remove_cv_t<std::decay_t<T>>>;
```

**Purpose**: Detects if `T` is a `std::shared_ptr`

**Implementation**: Specialization on `std::shared_ptr<T>` derives from `std::true_type`

**Usage**:
```cpp
static_assert(IsSharedPtr<std::shared_ptr<int>>::value);
```

### IsFunctionPointer<T>

```cpp
template <typename T>
using IsFunctionPointer =
    std::integral_constant<bool,
        std::is_pointer<std::remove_reference_t<T>>::value &&
        std::is_function<std::remove_pointer_t<std::remove_cv_t<std::remove_reference_t<T>>>>::value>;
```

**Purpose**: Detects if `T` is a pointer to a free function (not a member function)

**Implementation**: Checks that:
1. `T` is a pointer (after removing reference)
2. After removing pointer and cv-qualifiers, the pointee is a function

**Usage**:
```cpp
static_assert(IsFunctionPointer<void(*)(int)>::value);
static_assert(!IsFunctionPointer<void (Object::*)(int)>::value);  // Not a free function pointer
```

## Implementation Pattern

All traits use the internal implementation pattern:

```cpp
namespace internal {
    template <typename T>
    struct IsXxxImpl : public std::false_type {};
    
    template <typename T>
    struct IsXxxImpl<SpecificType> : public std::true_type {};
}
```

**Benefits**:
- Clean separation of implementation details
- Public traits apply `std::remove_cv_t` and `std::decay_t` for robustness
- Specializations are explicit and clear

## Type Normalization

All traits apply:
- `std::remove_cv_t`: Removes const/volatile qualifiers
- `std::decay_t`: Removes references, const/volatile, and converts arrays/functions to pointers

**Purpose**: Ensures traits work consistently regardless of how the type is spelled

**Example**:
```cpp
IsFunction<Function<void(int)>>           // true
IsFunction<const Function<void(int)>>     // true
IsFunction<Function<void(int)&>           // true
```

## Usage in the tef Module

### SFINAE Constraints

Used to constrain template parameters:

```cpp
// Function constructor for callables (not Function, MemberFunction, or TypeErasedFunction)
template <typename Callable,
        typename = std::enable_if_t<
            !IsFunction<Callable>::value &&
            !IsMemberFunction<Callable>::value &&
            !std::is_base_of<TypeErasedFunction, Callable>::value>>
Function(Callable&& callable);
```

### Overload Resolution

Used to select correct `make_function` overload:

```cpp
template <typename FuncPtr, FuncPtr func_ptr>
std::enable_if_t<IsFunctionPointer<FuncPtr>::value, Function<...>>
make_function();

template <typename FuncPtr, FuncPtr func_ptr>
std::enable_if_t<std::is_member_function_pointer<FuncPtr>::value, MemberFunction<...>>
make_function();
```

### Type Erasure Operations

Used in `TypeErasedObject` to distinguish storage modes:

```cpp
template <typename T, typename = std::enable_if_t<!IsSharedPtr<T>::value>>
void StoreObject(T&& object);

template <typename T>
void StoreObject(const std::shared_ptr<T>& object);
```

## Forward Declarations

The file forward-declares:
- `template <typename FuncPtr> class Function;`
- `template <typename FuncPtr> class MemberFunction;`

**Purpose**: Enables the trait specializations without requiring full definitions

## Performance

All traits are compile-time:
- No runtime overhead
- Zero-size types (empty base optimization)
- Can be used in `static_assert`, `enable_if`, and other compile-time contexts

## Limitations

- `IsFunction` and `IsMemberFunction` only detect exact tef types, not compatible types
- `IsFunctionPointer` does not detect member function pointers (use `std::is_member_function_pointer` for that)
- Traits do not detect callable objects with `operator()` (use `CallableType` for that)

## Integration

Used by:
- `function.h`: Constrains constructors and assignment operators
- `member_function.h`: Constrains factory methods
- `make_function.h`: Selects overloads for type deduction
- `type_erased_object.h`: Chooses storage strategy (shared_ptr vs unique_ptr)
- `function_cast.h`: Validates cast targets

## Relationship to Standard Traits

Complements standard type traits:
- `std::is_function`: Detects function types (not tef::Function)
- `std::is_pointer`: Detects any pointer type
- `std::is_member_function_pointer`: Detects member function pointers
- `std::is_same`: Exact type comparison

The tef traits provide domain-specific detection for the type-erased function system.