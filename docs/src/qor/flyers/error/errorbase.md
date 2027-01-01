# ErrorBase contract

The common base of every error in the tree: each severity class derives
from ErrorBase, and ErrorBase carries the severity-tagged payload and
the raise-site context.

## What it is

`ErrorBase` is an `Issue<SeverityWhat>`: an issue whose payload pairs a
message with a `Severity`. Construction stamps the raise context — the
when, the where from the current thread's function context, and the
what — so every error raised through the free functions carries the site
and runtime context automatically.

## Construction

- The message constructor takes the message and the severity and builds
  the contexts. The when is always stamped. The where comes from the
  current thread's function context when one is available; without a
  context the where slot stays empty and the error carries only what it
  could capture.
- Copy construction and assignment duplicate the present contexts
  through the issue base.

## Handling

- `Handle()` looks up the `IssueHandler<ErrorBase>` registered on the
  raising thread and resolves through it: the handler's verdict decides
  whether the issue was resolved.
- With no handler registered, the error escalates — `Escalate()` throws
  the error itself.
- `Catch()` is `Handle()`: catching an error means dispatching it again.
- `GetSeverity()` reports the payload's severity; an error whose payload
  is somehow absent reports the most severe level, so an untagged error
  is never treated as benign.

## Assumptions of callers

- Derived severity classes implement `Handle` and `Escalate` themselves;
  the base supplies the lookup-and-resolve protocol, but each severity
  decides its own dispatch and fallback.
- The where's context strings come from the function context or from
  literals and outlive the error in practice.