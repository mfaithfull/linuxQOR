# Type Erased Functions (tef)

## Purpose

Provides type erased function wrappers for QOR, ported from the magic_func library. Enables storing callable objects of different types together, similar to `std::function` but with faster call times and type erasure support.

## Design

The `qor::tef` namespace provides three main components:

1. **TypeErasedFunction**: Base type-erased function container
2. **Function<Return(Args...)>**: Typed function wrapper supporting free functions, member functions, and callables
3. **MemberFunction<MemberFuncPtr>**: Member function wrapper that requires an object at call time

## Key Characteristics

- **Type Erasure**: Functions of different signatures can be stored together in containers
- **Performance**: Claims 2x call time performance over `std::function` (appears accurate based on benchmarks)
- **No RTTI**: Uses custom type ID system instead of C++ RTTI
- **Memory Management**: Heap allocation only for lambdas and callables; function addresses and member functions with raw pointers use no heap
- **Custom Allocators**: Supports custom allocation strategies via global allocator functions

## Type Safety

Type safety is enforced through:
- Runtime type checking via `type_id()` for casts
- Compile-time template constraints for function signatures
- Const/volatile qualification matching for member functions
- Assertion-based error checking (can be disabled in NDEBUG builds)

## TODO

The allocator system needs routing through QOR's memory sourcing system for proper integration with the framework's memory management.

## Origin

Ported from https://github.com/leandro-gracia-gil/magic_func (BSD-3-Clause license)