# FlyerMap contract

A per-thread container holding the current instance of each flyer type, keyed
by the flyer's GUID. Each flyer type has one current instance — the top of its
notional stack — and the map is the thread-local registry that flyers use to
find and displace one another.

## The contract

- `GetByClassID` returns the instance held for a GUID, or the shared empty
  object when the type has no current instance. The empty object is a static
  sentinel: callers must treat the returned reference as read-only, because
  every thread that misses a lookup receives the same object.
- `Configure` installs a context as the current instance for a GUID and
  returns the instance it displaced, if any. Displacing the previous instance
  and returning it is what lets a flyer restore the one it replaced when it
  unwinds; the map never holds two instances of the same type at once.
- `Unconfigure` removes the current instance for a GUID. When a replacement
  context is supplied and is not null, that context becomes the new current
  instance instead of the type simply becoming unconfigured.
- `Lookup` returns the held instance or an empty object, without disturbing
  the map.

## Thread confinement

- The map carries no locking of its own. Its safety comes entirely from being
  held inside `detail::ThreadContext`, which lives in the per-thread
  `CurrentThread` instance: only the owning thread ever touches it. The
  confinement is an assumption imposed by the holder, not a property of the
  map; moving the map anywhere shared would make it racy without any change
  to this file.

## Assumptions of callers

- Callers pass a valid GUID. The lookup operations dereference the key
  without a null check; only `Unconfigure` guards against a null key, so a
  null key is a caller error everywhere else.
- The displaced instance returned by `Configure` is the caller's
  responsibility to keep or restore; the map does not retain it.