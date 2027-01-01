# Where contract

The context of where an issue was raised.

## What it is

`Where` records the raise site and the runtime structure around it:
file, line and function name; the module the raise belongs to; the
thread that raised it; and an optional object context. Two flags record
whether the issue was raised inside an exception and inside an instance.

## Construction

- The default constructor fills placeholders: line zero, unknown file
  and function names, the current module from `ThisModule()`, and the
  current thread's identity.
- The located constructors take file, line and function, with an
  optional module override. With no override the current module's name
  is used. The thread context is the current thread's name when it has
  one, otherwise its id.
- The object-context constructor additionally attaches an `AnyObject`;
  a null object is ignored and leaves the Where unbound.

## Contract

- The object context is exposed only while the in-instance flag is set:
  `GetObjectContext()` returns the empty object when the issue was not
  raised in an instance, so an unrelated or stale object is never
  reported as the raise site's instance.
- `SetObjectContext` is what raises the in-instance flag; attaching an
  object marks the Where as instance-bound.
- The in-exception flag is independent of the object context and freely
  settable: it records that the Where was captured while an exception
  was in flight.
- Copy and assignment duplicate every field, including both flags, and
  ignore self-assignment.

## Assumptions of callers

- File, function and module context are held as `const char*` pointers,
  not copied. The pointed-to strings must outlive the `Where`; in
  practice they come from string literals or from context objects — the
  function context, the module name — that live at least as long as the
  issue.
- The default constructor's placeholder names are literals and are
  therefore always safe.
- A raiser that knows its site passes the function context's file, line
  and name; a `Where` built without them claims only the runtime
  context, not the code location.