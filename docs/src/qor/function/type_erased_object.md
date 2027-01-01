# TypeErasedObject

## Contract

`TypeErasedObject` encapsulates a type-erased object that can be stored, referenced, or owned by type-erased function wrappers. It manages the lifetime, copying, and moving of associated objects while maintaining type information through function pointers.

## Storage Modes

The object can be stored in three ways:

### 1. External Pointer (No Ownership)

```cpp
TypeErasedObject obj;
obj.StorePointer(&external_object);
```

**Guarantees**:
- Stores a raw pointer to the external object
- Constness and volatility are cast away
- No ownership; caller must ensure validity
- No destructor or copy constructor called

### 2. Stored Shared Pointer (Shared Ownership)

```cpp
TypeErasedObject obj;
std::shared_ptr<Object> ptr = std::make_shared<Object>();
obj.StoreObject(ptr);
```

**Guarantees**:
- Shared pointer is stored locally in the data buffer
- Copying/moving the TypeErasedObject copies/moves the shared pointer
- Object lifetime managed by shared pointer reference counting
- Destructor called when last shared pointer is destroyed

### 3. Stored Unique Pointer (Owned)

```cpp
TypeErasedObject obj;
obj.StoreObject(Object(...));  // or std::move(obj_instance)
```

**Guarantees**:
- Object is copied or moved into heap storage via `std::unique_ptr`
- TypeErasedObject owns the object
- Copying creates new heap copies (requires copy-constructible type)
- Moving transfers ownership of the unique pointer
- Destructor called when TypeErasedObject is destroyed

## Copy and Move Semantics

### Copy Construction

```cpp
TypeErasedObject copy(original);
```

**Behavior**:
- If original has a stored object: Calls the copy constructor function to create a new copy
- If original has an external pointer: Copies the pointer (no object copy)
- Requires the stored object type to be copy-constructible

**Errors**:
- `Error::kNonCopyableObject`: Raised if trying to copy a non-copyable object

### Move Construction

```cpp
TypeErasedObject moved(std::move(original));
```

**Behavior**:
- Swaps all pointers (object_ptr_, destructor_, copy_constructor_, move_constructor_)
- If original has a stored object: Calls the move constructor to move the smart pointer
- Original becomes empty after move

### Copy Assignment

```cpp
dest = source;
```

**Behavior**:
- Destroys any currently stored object in dest
- Calls the copy constructor function to copy from source
- Does not use assignment operator (only copy constructor)

**Note**: Copy assignment is not used because some callables (lambdas) define copy constructors but not assignment operators.

### Move Assignment

```cpp
dest = std::move(source);
```

**Behavior**:
- Destroys any currently stored object in dest
- Swaps all pointers
- If source has a stored object: Calls the move constructor
- Source becomes empty after move

## Data Buffer

The class uses a local data buffer (`data_`) to store either:
- `std::unique_ptr<T>` with custom allocator deleter
- `std::shared_ptr<T>`

The buffer is sized and aligned to accommodate these smart pointers without extra heap indirection.

## Type Erasure Functions

The class stores function pointers for type-erased operations:

- **destructor_**: Destroys the stored object
- **copy_constructor_**: Copies the stored object into a new location
- **move_constructor_**: Moves the smart pointer containing the stored object

These are set during `StoreObject` and enable correct polymorphic behavior despite type erasure.

## Custom Allocators

When storing objects in heap (mode 3), the class uses custom allocators if set:

```cpp
CustomAllocator() returns (allocate_func, context)
CustomDeallocator() returns (deallocate_func, context)
```

The `CustomAllocatorDeleter` uses the deallocator when destroying unique pointers.

## Static Assertions

`StoreObject` enforces:
- Data buffer is large enough for the smart pointer type
- Data buffer alignment is compatible with the smart pointer type

These prevent buffer overflow and alignment issues.

## Memory Management

- **External pointers**: No allocation, no deallocation
- **Shared pointers**: Stored locally, reference counted
- **Heap objects**: Allocated via custom allocator or `new`, owned by unique_ptr

## Error Handling

- `Error::kNonCopyableObject`: "Object not copyable. Type-erased object is not copy-constructible."
- `Error::kCustomAllocator`: Custom allocator failed to allocate or deallocate
- `Error::kInvalidObject`: Object pointer is null when copying/moving/destroying

## Limitations

- Stored objects must be copy-constructible (for copy operations)
- Cannot use move-only types as stored objects
- Type erasure prevents direct access to the stored object's type
- Copy assignment uses copy constructor, not assignment operator