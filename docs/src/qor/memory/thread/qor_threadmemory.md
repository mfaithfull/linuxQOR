# qor_threadmemory.cpp contract

The module representative translation unit of the thread-memory static library.

## Design

- It supplies `ThisModule`, the on-demand module singleton that binaries linking this
  library register their components into. The module is a function-local static, so its
  creation is lazy and carries no static-initialisation-order dependency.
- The module identifies itself as the thread-memory component of the runtime, giving the
  thread heaps a place in the module chain.
- Release builds additionally include the generated build-number header.

## Guarantees and assumptions

- Any binary that links the thread-memory library assumes this translation unit is
  present: without `ThisModule`, library registration at static-initialisation time has
  nowhere to attach.
- The translation unit declares no allocation behaviour itself; the thread heaps are the
  library's substance and are documented under their own contracts.