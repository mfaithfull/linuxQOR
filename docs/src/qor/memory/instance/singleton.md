# singleton.h contract

The singleton instancer: hands out the same instance of a type until that instance is released
or its references run out, then hands out a new one. Selecting it is how a type becomes a
process-wide shared participant.

## What it guarantees

- One instance at a time, per type. The first request constructs the instance through the
  type's factory; later requests receive the held one. The instance is reclaimed if the holder
  loses it, so the next request builds a fresh one.
- Release returns the instance to the factory and clears the holder, making the shared
  instance's lifetime bounded by references rather than by the process.
- Requests are serialised through a recursive mutex, so construction and release are safe from
  several threads and re-entrant use does not deadlock.
- The declaration macro for the singleton also declares the recursive-mutex synchronisation
  trait for the type, so a type's instance policy and its synchronisation are declared
  together and cannot drift apart.
- The count a caller passes is not part of the contract. A singleton is one instance
  regardless, and only the arguments of the first construction are applied; later requests
  return the existing instance and their arguments are not used.

## Redirection

- A singleton can be made to defer to another singleton: requests, construction and release are
  forwarded to the target and the base holder stops managing an instance of its own. This is
  how an interface-typed singleton resolves to whichever implementation singleton is actually
  in play.
- A redirect target may also be supplied directly as an existing reference instead of naming a
  derived type, so the shared instance can be an object constructed elsewhere and adopted.
- Redirect state is snapshotted under the holder's lock and then acted on outside it, so a
  holder never holds two holders' synchronisation objects at once. This is what keeps
  redirection free of lock-order hazards.
- Redirection is meant to be a one-way decision taken at start-up. While a redirect is in
  force, requests go to the target rather than to a locally constructed instance, and a
  redirected holder does not try to dispose an instance on the way out.

## Assumptions

- Assumes the type's factory is available and that the type is suited to a single shared
  instance. A type with a per-thread or pooled nature is not a candidate for this instancer.
- The redirect path assumes the target's holder is a compatible singleton holder for a related
  type, since the deferral crosses between them.
- Holders are process-lifetime statics, reached through an accessor deliberately kept out of
  the inlined path so their construction is not folded into callers.