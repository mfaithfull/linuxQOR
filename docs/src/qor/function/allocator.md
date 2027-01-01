# Custom Allocators

## Contract

The allocator system provides global custom allocation and deallocation functions for type-erased function objects. When set, all heap allocations within the `qor::tef` namespace use the custom allocator instead of the standard `new`/`delete`.

## API

### SetCustomAllocator

```cpp
void SetCustomAllocator(
    void* (*allocate)(size_t size, size_t alignment, void* context),
    void* context,
    bool (*deallocate)(void* ptr, size_t size, size_t alignment, void* context)
);
```

**Parameters**:
- `allocate`: Function pointer for allocation
- `context`: User-defined context pointer passed to both functions
- `deallocate`: Function pointer for deallocation (returns true on success)

**Purpose**: Sets global custom allocation functions for all tef heap operations

### GetCustomAllocator

```cpp
std::pair<void* (*)(size_t, size_t, void*), void*> CustomAllocator();
```

**Returns**: Pair of (allocate function, context), or (nullptr, nullptr) if no custom allocator is set

### GetCustomDeallocator

```cpp
std::pair<bool (*)(void*, size_t, size_t, void*), void*> CustomDeallocator();
```

**Returns**: Pair of (deallocate function, context), or (nullptr, nullptr) if no custom allocator is set

## Usage Example

```cpp
std::allocator<uint8_t> allocator;

mf::SetCustomAllocator(
    [](size_t size, size_t alignment, void* context) -> void* {
        auto alloc = reinterpret_cast<std::allocator<uint8_t>*>(context);
        return alloc->allocate(size);
    }, 
    &allocator,
    
    [](void* ptr, size_t size, size_t alignment, void* context) -> bool {
        auto alloc = reinterpret_cast<std::allocator<uint8_t>*>(context);
        alloc->deallocate(static_cast<uint8_t*>(ptr), size);
        return true;
    }, 
    &allocator
);
```

## Global State

**Important**: Allocators are set globally (statically) for all tef objects.

**Constraints**:
1. Set the allocator once before any tef object creation
2. Do not change the allocator while tef objects exist
3. Changing allocators can cause deallocation on incorrect functions

**Rationale**: tef objects do not store which allocator they use (to avoid increasing object size). All objects assume the current global allocator.

## Memory Allocation Points

Custom allocators are used for:

### TypeErasedObject::StoreObject (Heap Storage)

When storing a callable or object in heap:
```cpp
void* heap = (*allocator.first)(sizeof(U), alignof(U), allocator.second);
check(heap, Error::kCustomAllocator);
heap_obj.reset(new (heap) U(std::forward<T>(object)));
```

**Allocation**: Uses custom allocator if set, otherwise falls back to `new`

### TypeErasedObject::CopyHeapObject

When copying a heap-stored object:
```cpp
void* heap = (*allocator.first)(sizeof(T), alignof(T), allocator.second);
check(heap, Error::kCustomAllocator);
heap_obj.reset(new (heap) T(*src_obj->get()));
```

**Allocation**: Same as StoreObject

### CustomAllocatorDeleter

When destroying a unique_ptr with custom allocator:
```cpp
if (!(*deallocator.first)(ptr, sizeof(T), alignof(T), deallocator.second)) {
    check(false, Error::kCustomAllocator);
}
```

**Deallocation**: Uses custom deallocator if set, otherwise falls back to `delete`

## CustomAllocatorDeleter

```cpp
template <typename T>
struct CustomAllocatorDeleter {
    void operator()(T* ptr) {
        const auto& deallocator = CustomDeallocator();
        if (deallocator.first) {
            if (!(*deallocator.first)(ptr, sizeof(T), alignof(T), deallocator.second)) {
                check(false, Error::kCustomAllocator);
            }
        } else {
            delete ptr;
        }
    }
};
```

**Purpose**: Deleter for `std::unique_ptr` that uses the custom deallocator

**Behavior**:
- If custom deallocator is set: Calls it with (ptr, size, alignment, context)
- If no custom deallocator: Falls back to `delete`
- Raises `Error::kCustomAllocator` if deallocation fails

## CustomUniquePtr

```cpp
template <typename T>
using CustomUniquePtr = std::unique_ptr<T, CustomAllocatorDeleter<T>>;
```

**Purpose**: `std::unique_ptr` specialization that uses `CustomAllocatorDeleter`

**Usage**: All heap-stored objects in `TypeErasedObject` use this type

## Error Handling

Allocation failures raise `Error::kCustomAllocator`:
- "Custom allocator failed to allocate or deallocate the memory."

**When**:
- Allocation function returns nullptr
- Deallocation function returns false

## Alternative: Operator New Overloading

Instead of custom allocators, you can overload global `operator new` and `operator delete`:

```cpp
void* operator new[](size_t size) {
    // Custom allocation
}

void operator delete[](void* ptr) noexcept {
    // Custom deallocation
}
```

**Advantages**:
- No global state management
- Works with all allocations automatically
- No need to set/change allocators

**Disadvantages**:
- Affects all allocations, not just tef
- Less control over specific allocation strategies

## Thread Safety

**Not thread-safe**: The allocator functions are global state without synchronization.

**Recommendations**:
1. Set the allocator before any concurrent tef usage
2. Do not change the allocator while tef objects exist
3. Ensure allocator functions themselves are thread-safe if used concurrently

## Performance Considerations

- Custom allocator calls add function pointer indirection
- Alignment parameters allow efficient allocation strategies
- Context pointer enables stateful allocators (pools, arenas)

## Limitations

- Global state (no per-object allocators)
- Must be set once and not changed
- Alignment support depends on allocator implementation
- No memory tracking or statistics (unless implemented in the allocator)

## Integration with QOR Memory System

**TODO**: The allocator system needs routing through QOR's memory sourcing system for proper integration with the framework's memory management.

This would enable:
- Per-module or per-thread allocators
- Memory tracking and statistics
- Integration with QOR's memory pools and heaps
- Better lifecycle management