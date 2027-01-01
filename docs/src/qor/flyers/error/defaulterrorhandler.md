# DefaultErrorHandler contract

The error module's own fallback handler: reports every error it receives
to the standard error stream and resolves none of them.

## What it is

`DefaultErrorHandler` is an `IssueHandler<ErrorBase>` — a stack-scoped
flyer that registers itself on the current thread while it lives.

## Contract

- `Handle` writes the error's severity name, then its message, to the
  standard error stream, and returns false: the handler reports but
  never resolves, so every error that reaches it still escalates through
  its severity's fallback.
- Registration follows the handler rules: pushed on construction, popped
  on destruction, thread-confined and weakly held.

## Assumptions of callers

- The handler assumes the error carries a payload — the severity name
  and message are read from `what()` — which every constructed error
  does.
- Installing it changes where errors are seen, not what happens to them:
  it is a reporting handler, not a resolving one. Code that wants errors
  intercepted must install its own handler.