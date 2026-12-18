# qor_locale

The module that carries the current thread's locale as a Flyer.

## What it is

`qor::Locale` is a Flyer in the same position as the issue and error
handlers: it registers itself in the thread's flyer map under
`LocaleGUID` and is found there by GUID. It is not an `IssueHandler`,
it has no issue payload, and it raises nothing. Its base is `BaseLocale`,
a trivial tag base with a virtual destructor and no state.

The object wraps a `std::locale`. Every operation it exposes forwards to
that instance, so the wrapper adds registration and nothing else.

## Installation and lookup

A `Locale` is installed by construction and removed by destruction.
Constructing one pushes it onto the thread's flyer map; destructing it
pops it and restores whatever was underneath. Nesting therefore behaves
as a stack: the innermost live `Locale` is the thread's locale, and when
it leaves scope the previous one becomes current again.

Lookup is `new_ref<Locale>()`. Because `ref_of<Locale>` is a `FlyerRef`,
that call does not construct: it reads the flyer map and hands back a
weak reference to the instance already registered on this thread, or a
null `FlyerRef` when none is installed. A null result is the signal that
no locale has been placed, and callers decide what to do with it.

`FlyerRef` is inherently single threaded and never crosses threads, so
the locale is per thread by construction.

## Surface

The exported surface is the part of `std::locale` a flyer handle can
carry: the constructors from nothing, from a C string name and from a
`std::string` name, `name()`, equality and inequality, and an implicit
conversion to `const std::locale&`.

The conversion is what keeps the rest of `std::locale` usable. Facet
access, streams and the standard algorithms all take a `std::locale`,
and a `qor::Locale` binds to them through the conversion, so no facet
machinery is reimplemented here.

## What it deliberately does not carry

`Flyer` deletes its copy constructor and, by consequence, its move
operations. `Locale` inherits that, so it is a scope-bound handle rather
than a value: it cannot be copied, moved or assigned, and no member can
return one by value.

That rules out the parts of `std::locale` that are value semantics.
Copy and assignment are absent, and the value-returning statics
(`classic()`, `global()`, `combine()`) are absent with them. Callers
reach those through `std::locale` directly. `std::locale::global` is
process-wide while this flyer is per thread, so the two are not
interchangeable in any case.

## Invariants

- At most one `Locale` is current per thread, the top of its stack.
- A `Locale` never outlives the scope that installed it; the flyer map
  entry is removed by the destructor.
- The wrapped `std::locale` is immutable for the life of the handle.
- The handle is non-copyable and non-movable.

## Assumptions of callers

- A locale name passed to a constructor must be one the platform can
  open; a bad name fails inside `std::locale` as it always has.
- Nothing installs a locale automatically. A thread that has not placed
  one simply has no current locale, and lookup reports that as null.