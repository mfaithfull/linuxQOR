# CurrentThread contract

`CurrentThread` represents the currently executing thread of execution. It
exists whether the application has one thread or many: QOR ties data to the
current thread (flyers, function contexts) and even a single-threaded
application can have thread affinity and priority on a multi-threaded
platform. The class is the consumer-facing handle; the platform-specific
behaviour behind it lives in the `ICurrentThread` implementation supplied by
the target platform library.

## Identity and lifetime

- `GetCurrent()` and `Get()` return the `CurrentThread` bound to the calling
  thread. Both resolve through a thread-local instance holder, so the object
  is created on first use per thread and its lifetime is tied to that thread.
- The class is final and not copyable or movable; there is exactly one
  instance per thread and it is reached only through the accessors.
- `GetMutableCurrent()` hands out a mutable reference to the same per-thread
  instance for the thread-pool infrastructure that drives it.

## What it forwards, and what it owns

- Thread identity and timing (`GetID`, `Sleep`, `SleepFor`, `SleepUntil`,
  `_Yield`) are answered directly from the standard library and are the same
  on every platform.
- Priority, name and affinity (`SetPriority`, `GetPriority`, `SetName`,
  `GetName`, `SetAffinity`, `GetAffinity`) and the memory source
  (`GetMemorySource`) are forwarded to the current thread's
  `ICurrentThread` implementation, obtained fresh through the reference
  machinery on each call. The instance behind that reference is the per-thread
  one, so a platform implementation is constructed at most once per thread and
  lives until the thread ends; the temporary reference wrapper is not what
  owns it.
- `Context()` returns the thread's `detail::ThreadContext`, which carries the
  flyer map and the function-context stack. The context member is mutable so
  that a const `CurrentThread` still yields a mutable context: the context is
  per-thread mutable state, not part of the handle's observable identity.
- Pool association (`GetPool`, `GetPoolIndex`) reads thread-local pool
  markers. They are set only by the thread-pool infrastructure, which is
  granted friendship; ordinary consumers read but never set them.

## The platform seam

`qor_current` contains no platform implementation. A target platform library
must export `ImplementsICurrentThread()` (declared here, resolved by the
linker) and register a concrete `ICurrentThread` through the injection system,
under `src/platform/os/<target>`. Consumers force the linkage by defining
`qor_pp_implements_icurrentthread` when they are the implementer; everyone
else sees the import.

## Usage notes

- The exported members are marked individually rather than the whole class,
  because the class has template members and cannot be exported as a unit.
- `GetCurrent()` and `Get()` are equivalent accessors kept as aliases; prefer
  `GetCurrent()` in new code.
- The priority, name and affinity setters report success as a boolean rather
  than throwing: a platform that cannot honour a request says so, and the
  caller decides what to do.