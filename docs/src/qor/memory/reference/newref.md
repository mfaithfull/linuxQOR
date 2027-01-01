# newref.h contract

The client entry point of the memory layer. `new_ref<T>(...)` and `new_array_ref<T>(...)`
are the sanctioned ways to create and own objects in QOR style: no raw `new`/`delete`, no
std smart pointers declared directly at the call site. Each function returns
`ref_of<T>::type`, so what the caller receives is decided by the type's declared reference
trait, not by the creation call.

## What the functions guarantee

- Creation delegates to the instancer layer (`instancer_of<T>::type`), which decides
  whether to allocate fresh, recycle, or hand out an existing instance, using the source
  and allocator routes declared for `T`. Callers get correct routing without knowing which
  backend serves them.
- `new_array_ref` differs from `new_ref` only in that the count is an explicit argument;
  both forward constructor arguments through to the instancer.
- The returned reference owns its object through the shared-reference machinery, with
  RAII release through `internal_del_ref`, which hands the object back to the instancer.

## Integration points

- Because the return type is `ref_of<T>::type`, a type can declare that it is referenced
  by a standard smart pointer (for example `std::unique_ptr<T>`) and callers of `new_ref<T>`
  receive exactly that; the std-deleter fudging is managed inside the layer so the client
  does not handle it. This is the factory-layer integration the memory purpose describes;
  it deliberately does not extend to std custom allocators, standard or pmr.
- `internal_del_ref` is the hook the shared reference's deleter calls; it is not a client
  API, though it lives in this header because the deleter needs it at instantiation time.

## Guarantees and assumptions

- Callers assume the instancer, factory, type-identity and current-thread facilities this
  header pulls in are available and correctly configured for the target type.
- The functions are marked for inlining; they impose no additional requirements on
  arguments beyond what the instancer for `T` accepts.