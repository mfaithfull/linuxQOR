# threadheap.h contract

The per-thread special heap of the memory layer: the raw byte allocation surface the
`/thread` scope offers as a memory source. It is the base layer the other thread heaps
build on — their pages, buckets and their own objects are sourced from it — and the surface
a thread uses when it wants memory bound to its own execution.

## Design

- The class is stateless: allocation and release are const operations carrying no
  per-instance state, so the per-thread behaviour comes entirely from where the memory is
  drawn.
- On Linux the system heap already provides a per-thread arena, so allocation rides on the
  standard library's array new and delete. On other platforms the request is delegated to
  the current thread's memory source, which assumes the current thread supplies one; that
  arrangement belongs to the platform and current-thread layers.
- `ThreadHeap` is declared with `ThreadSingletonInstancer` as its instancer, so a
  reference to it resolves to the calling thread's instance, constructed on first use and
  disposed when the thread's holder goes away. `GetCurrentThreadHeap` hands out that
  thread's holder, and the `theThreadInstanceHolder` specialisation routes the instancer to
  it.
- `ImplementsThreadHeap` is a module-level marker exported by the thread memory module,
  reporting that a `ThreadHeap` implementation is present in the build.

## Guarantees and assumptions

- Memory handed out by `Allocate` must be returned to `Free` on the same thread, because
  the backing store is thread-local. Pairing an allocation with a free on a different
  thread is a caller violation.
- The class assumes the configuration and current-thread machinery is available, and on
  non-Linux targets that the current thread's memory source exists.
- Where a platform does not already provide a thread-local arena, the design intent is a
  genuine per-thread heap behind this interface; the current delegation is interim
  scaffolding, not the final backing store.