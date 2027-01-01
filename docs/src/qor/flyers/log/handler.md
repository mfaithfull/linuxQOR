# Log handler contract

The handler identities of the log module: the GUIDs and reference declarations that make log handlers findable per thread.

## What it is

This header declares the handler GUIDs for every log type that can be handled — `IssueHandler<Log>`, `IssueHandler<Debug>`, `IssueHandler<Informative>`, `IssueHandler<Important>`, `IssueHandler<Impactful>` and `IssueHandler<Imperative>` — together with their `FlyerRef` specialisations. The handler mechanism itself (`IssueHandler<T>`, per-thread registration, lookup by GUID) lives in the error module; what lives here is the identity that makes each log handler type findable by `new_ref`.

## Contract

- Each log type carries its own handler GUID, so a raiser can dispatch to the handler matching its exact type — `Debug` looks for `IssueHandler<Debug>` — or fall back to the general `IssueHandler<Log>` when the specific one is absent.
- Every log handler type resolves through `FlyerRef`: lookup never constructs a handler, and an empty reference means "no handler on this thread". The raiser decides what an empty reference means for each level.
- The GUIDs are stable identities: they are what a registered handler is found by, independent of the class layout around them.

## Assumptions of callers

- The issue types must be complete before these declarations, which is why this header includes the level headers.
- A handler is a stack object: its scope is its registration window. Keeping one registered longer requires a different mechanism.