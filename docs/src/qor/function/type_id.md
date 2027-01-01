# Type ID System

## Contract

The type ID system provides unique integer identifiers for function types within a process, enabling runtime type checking for type-erased function casts and assignments.

## Implementation

### Type ID Type

```cpp
using TypeId = intptr_t;
```

Type IDs are pointer-sized integers capable of storing memory addresses.

### ID Generation

Two strategies are used based on compiler and build configuration:

#### Standard Strategy (Default)

```cpp
template <typename... T>
constexpr TypeId get_type_id() noexcept {
    return reinterpret_cast<TypeId>(reinterpret_cast<void*>(&get_type_id<T...>));
}
```

**Mechanism**: Uses the address of the template function instantiation as a unique identifier.

**Advantages**:
- Compile-time constant (`constexpr`)
- No runtime overhead
- Works with all compilers

**Limitations**: Fails with MSVC Release builds due to COMDAT folding (`/OPT:ICF`)

#### MSVC Release Strategy

```cpp
#if defined(_MSC_VER) && !defined(_DEBUG) && !defined(MSC_OPT_NOICF)
template <typename... T>
TypeId get_type_id() noexcept {
    static uint8_t id;
    return reinterpret_cast<TypeId>(&id);
}
```

**Mechanism**: Uses the address of a static variable within the template function.

**Advantages**:
- Avoids COMDAT folding issue
- Each template instantiation gets its own static variable

**Limitations**:
- Not `constexpr` (runtime evaluation)
- Slightly slower than the standard strategy

**Activation**: Used automatically for MSVC Release builds, or manually by defining `MSC_OPT_NOICF`.

## Guarantees

1. **Uniqueness**: Each distinct function type gets a unique TypeId within a process
2. **Consistency**: The same type always produces the same TypeId within a process
3. **No Collisions**: Different types produce different TypeIds (with high probability)

## Limitations

Type IDs must NOT be:

1. **Serialized**: IDs are process-local and meaningless across runs
2. **Shared Across Processes**: Each process has its own ID space
3. **Used Across DLL Boundaries**: Different DLLs may assign different IDs to the same type

These limitations apply to all operations using type IDs:
- `function_cast<T>()` runtime type checks
- Type-erased function copy/move compatibility checks
- Any code comparing `type_id()` values

## COMDAT Folding

Visual Studio's Link Time Optimization enables COMDAT folding (`/OPT:ICF`) by default in Release builds. This merges identical functions into the same address, causing all type IDs to collapse to one value and breaking the type system.

**Workarounds**:
1. Use the static variable strategy (automatic for MSVC Release)
2. Disable COMDAT folding: `/OPT:NOICF` linker flag
3. Define `MSC_OPT_NOICF` macro to force the static variable strategy

## Usage

Type IDs are used internally by:
- `TypeErasedFunction`: Stores the type ID of the encapsulated function
- `function_cast<T>()`: Checks type compatibility before casting
- Copy/move assignment: Validates type compatibility

## Error Handling

Type mismatches are detected and raise:
- `Error::kInvalidCast`: During `function_cast`
- `Error::kIncompatibleType`: During copy/move assignment

## Thread Safety

Type ID generation is thread-safe:
- Template function addresses are determined at compile/link time
- Static variables (MSVC strategy) are initialized safely by the compiler

## Performance

- **Standard strategy**: O(1), compile-time constant
- **MSVC strategy**: O(1), single memory access to static variable

No lookup tables or hashing required.