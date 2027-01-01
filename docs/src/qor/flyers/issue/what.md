# What contract

The minimal payload an issue can carry.

## What it is

`What` wraps a `std::string`: the simplest answer to "what happened".
It is a value object — copyable, assignable, with a `Content()`
accessor returning the stored text by const reference.

It is the base case, not a requirement. `Issue` is templated on its
payload, so any payload type works; derived payload types extend `What`
rather than replace it — `SeverityWhat` in the error module adds a
severity alongside the text, and log issues carry formatted message
strings.

## Contract

- A `What` is a value stamped once: the constructors take the text, and
  assignment replaces the whole value. There is no field-level editing.
- `Content()` always returns a valid string. There is no separate
  empty state — an empty `What` is simply empty text.
- Copy and assignment duplicate the text and ignore self-assignment, so
  a copy is independent of its source.

## Assumptions of callers

- The text is copied at construction, so the caller's buffer need not
  outlive the `What`.
- A payload type derived from `What` keeps `Content()` meaningful; the
  issue base only ever asks a payload for its concrete type, never for
  `What` itself.