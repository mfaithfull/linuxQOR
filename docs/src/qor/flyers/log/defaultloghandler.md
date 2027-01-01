# DefaultLogHandler contract

The log module's built-in handler: filters by level, renders each log into a message, and delivers it through a signal or standard output.

## What it is

`DefaultLogHandler` is an `IssueHandler<log::Log>` that also carries signal-emitting state. Registering one on a thread makes it the general log handler for that thread: every log raised there that does not find a more specific handler — `Debug`, `Informative`, `Important`, `Impactful`, `Imperative` — falls back to it.

## Construction

- The handler is constructed with the minimum level it should handle; logs below that level are filtered out before any rendering.
- Forwarding through the signal is on by default; writing to standard output is off by default.

## Handling

- `Handle()` first applies the level filter: a log whose level is below the handler's minimum is not resolved and is dropped without being rendered.
- Rendering is guarded by the display-name table: a log carrying a level the table cannot name — an out-of-range value arriving by cast, or a level the ladder has grown past the table — is dropped without being rendered, exactly as a filtered log is. The handler never reads the table out of range.
- An accepted log is rendered into one message carrying the level's display name, the message text, a where clause and the raise time. The where clause reports module, file, function, line, flow (exceptional or normal), the instance — the object address or "free function" — and thread; a log with no where context is reported as "location unknown".
- Delivery: when forwarding is on, the message is emitted through the `forward` signal; when standard-output writing is on, it is written to `std::cout`. The handler reports whether it accepted the log; raisers do not act on the verdict.

## Output shaping

- The text pieces — the where clause, the instance text, the exception-flow text and the whole message — are virtual, so a derived handler can reformat rendering without reimplementing filtering and delivery.
- `Forward()` and `WriteToStandardOutput()` are fluent setters: each returns the handler for chaining.
- Filesystem and pipeline destinations are out of this handler's scope: the methods that name them are placeholders that do nothing, and a caller needing them must provide the destination through another mechanism.

## The forward signal

- The handler emits log messages through a signal so consumers can receive them without installing a handler of their own; connecting to `forward` is how a message bus or aggregator taps the log stream.
- `GetForwardSignal()` hands back the member-function pointer of the signal. Its purpose is to nail the signal's address down inside the log module's own build: without it, a compiler can implement the signal inside each executable that includes the header, and connections would bind to an instance the handler never emits from.

## Assumptions of callers

- A handler is a stack object: its registration window is its scope, per the flyer discipline.
- Rendering reads the payload's level and content; a log lacking a payload is outside what this handler can render. In practice every `Log` carries one.