# Log contract

The common base of every log in the tree: each level class derives from Log, and Log carries the level-tagged message and the raise-site context.

## What it is

`Log` is an `Issue<LevelWhat>`: an issue whose payload pairs a message with a `Level`. Construction stamps the raise context — the when, the where from the function context, and the what — so every log raised through the free functions carries the site and runtime context automatically. Logs are the observation counterpart to errors: they report what happened and never interrupt the program.

The level classes `Debug`, `Informative`, `Important`, `Impactful` and `Imperative` derive from `Log` and are the raise surface; each fixes one level of the ladder.

## Construction

- The message constructor takes the level and the message and builds the contexts. The when is always stamped. The where comes from the current thread's function context when one is available; without a context the where slot stays empty and the log carries only what it could capture.
- The context constructor takes an explicit function context for the where, falling back to the current thread's context when null is passed. This is the path a level class uses when the raise site is known independently of the raising thread's current frame.
- Copy construction and assignment duplicate the present contexts through the issue base.

## Handling

- `Handle()` looks up the `IssueHandler<Log>` registered on the raising thread and dispatches through it when one exists. The handler's verdict is not acted on: a log has no escalation path.
- With no handler registered, the log is dropped silently. This is the deliberate difference from errors: an unhandled error escalates by throwing, an unhandled log vanishes without a trace.
- `Escalate()` does nothing, so `Resolve()` can never turn an unhandled log into a thrown exception.
- `Catch()` is the issue base's: dispatching the log again.
- `GetLevel()` reports the payload's level; a log whose payload is somehow absent reports the most severe level, so an untagged log is never treated as benign.

## Assumptions of callers

- Raising a log is fire-and-forget: the issue lives only for the raise call, and a handler that needs the log beyond the call must copy what it needs.
- The where's context strings come from the function context or from literals and outlive the log in practice.
- Whether a raised log is recorded depends on a matching `IssueHandler` being registered on the raising thread; with none registered, nothing is written anywhere.