# Common error messages contract

Stable message constants shared across modules.

## What it is

`Error_empty_base_called` is the exported message raised when a required
platform override is missing and an empty base class is called instead —
a construction or dispatch that should have reached a concrete override
fell through to the base. Framework code raises it as a fatal error.

## Contract

- The message is a stable exported string: its value is part of the
  module's interface, so consumers can match on it and logs carry it
  verbatim.
- It names the defect, not the site: the message says the required
  override appears to be missing and the process will halt. Site context
  comes from the raise, not the constant.

## Assumptions of callers

- Consumers raise it through the fatal path, so raising it ends the
  process unless a handler resolves it — which the fatal level never
  allows. The constant is a halt message by design.