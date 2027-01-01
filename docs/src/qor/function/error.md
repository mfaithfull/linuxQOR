# Error Handling

## Contract

The `qor::tef` error system provides runtime error detection and reporting for type-erased function operations. Errors are raised via the QOR flyer system (`serious()`), which can be configured to throw exceptions, log, or terminate.

## Error Codes

```cpp
enum class Error {    
    kInvalidFunction,       // The function to call is invalid or not set.
    kInvalidObject,         // The object to call is invalid or not set.
    kInvalidCast,           // Invalid type cast. Actual types do not match.
    kIncompatibleType,      // Actual types behind type erasure are not compatible.
    kNonCopyableObject,     // Object not copyable. Type-erased object is not copy-constructible.
    kCustomAllocator,       // Custom allocator failed to allocate or deallocate the memory.
};
```

## Error Messages

Each error code maps to a descriptive message via the `tefError` frozen map:

```cpp
constexpr frozen::map<const Error, const char*, 6> tefError = {{
    {Error::kInvalidFunction, "The function to call is invalid or not set."},
    {Error::kInvalidObject, "The object to call is invalid or not set."},
    {Error::kInvalidCast, "Invalid type cast. Actual types do not match."},
    {Error::kIncompatibleType, "Actual types behind type erasure are not compatible."},
    {Error::kNonCopyableObject, "Object not copyable. Type-erased object is not copy-constructible."},
    {Error::kCustomAllocator, "Custom allocator failed to allocate or deallocate the memory."}
}};
```

## Error Checking Functions

### check()

```cpp
inline void check(bool b, Error error) {
    if (!b) {
        serious(tefError.at(error));
    }
}
```

**Purpose**: Always-on error checking (not disabled in NDEBUG builds)

**Usage**: Critical invariants that must hold in all builds

**Behavior**: Calls `serious()` with the error message if the condition is false

### debug_check()

```cpp
#if !defined(NDEBUG)   
template<typename T>
inline void debug_check(T b, Error error) {
    if (!b) {
        serious(tefError.at(error));
    }
}
#else
#define debug_check(b, error) ((void)0)
#endif
```

**Purpose**: Debug-only error checking (disabled in NDEBUG/release builds)

**Usage**: Validation that can be skipped in production for performance

**Behavior**: 
- Debug builds: Same as `check()`
- Release builds: Macro expands to `(void)0`, no runtime cost

## Error Categories

### kInvalidFunction

**When**: Calling a null/uninitialized function
**Where**: `Function::operator()`, `MemberFunction::operator()`
**Severity**: Fatal (function cannot be called)

### kInvalidObject

**When**: Binding or calling with a null object pointer
**Where**: `Function::FromMemberFunction`, `TypeErasedObject` operations
**Severity**: Fatal (object is required)

### kInvalidCast

**When**: `function_cast<T>()` with mismatched types
**Where**: `function_cast` implementations
**Severity**: Fatal (type mismatch detected)

### kIncompatibleType

**When**: Copy/move assignment between incompatible type-erased functions
**Where**: `TypeErasedFunction::operator=`, move assignment
**Severity**: Fatal (type safety violation)

### kNonCopyableObject

**When**: Trying to copy a type-erased object that is not copy-constructible
**Where**: `TypeErasedObject::CopyHeapObject` (non-copyable specialization)
**Severity**: Fatal (copy operation impossible)

### kCustomAllocator

**When**: Custom allocator fails to allocate or deallocate memory
**Where**: `TypeErasedObject::StoreObject`, `CustomAllocatorDeleter`
**Severity**: Fatal (memory management failure)

## Error Propagation

Errors are raised via `serious()` from the QOR flyer system (`src/qor/flyers/error/error.h`). The actual behavior depends on the configured error handler:

- **Exception mode**: Throws a `qor::Serious` exception
- **Logging mode**: Logs the error and continues
- **Termination mode**: Terminates the program

## Usage Patterns

### Always-On Checks

```cpp
check(object != nullptr, Error::kInvalidObject);
check(type_id() == get_type_id<T>(), Error::kInvalidCast);
```

Use for:
- Critical preconditions
- Type safety invariants
- Memory management correctness

### Debug-Only Checks

```cpp
debug_check(func_ptr_, Error::kInvalidFunction);
debug_check(object, Error::kInvalidObject);
```

Use for:
- Performance-critical paths
- Validation that's already guaranteed by API contracts
- Checks that can be skipped in production

## Error Message Lookup

The `tefError` map provides O(1) lookup of error messages:

```cpp
const char* message = tefError.at(Error::kInvalidCast);
```

The map is `constexpr` and frozen, ensuring compile-time initialization and immutability.

## Integration with QOR Error System

The tef error system integrates with QOR's flyer pattern:
- Errors are reported via `serious()` 
- Error messages are provided as C strings
- No custom exception types (uses QOR's standard error reporting)

## Limitations

- Error messages are static strings (no dynamic formatting)
- No error context beyond the message (no stack trace, no additional data)
- Error codes are not serializable (enum values are implementation-defined)

## Thread Safety

Error checking functions are thread-safe:
- `check()` and `debug_check()` are stateless
- `tefError` map is `constexpr` and read-only
- `serious()` thread safety depends on QOR's error handler configuration