# LevelWhat contract

The log payload: a message tagged with its level.

## What it is

`LevelWhat` extends `What` with a `Level`: the answer to "what happened" now carries "how loud it is". Every `Log` carries one, so a handler reading `what()` gets both the text and the level. It is the log module's counterpart to the error module's `SeverityWhat`.

## Construction

- The value constructor takes the message and the level; both are stamped once.
- The reference constructor re-creates the payload from another `LevelWhat` reference — this is the path the issue copy uses when duplicating a log, so a copy carries the same text and level.
- The copy constructor duplicates text and level from the source.

## Contract

- `GetLevel()` always returns the stamped level; there is no unset state.
- Copy construction produces an independent payload; a copy never shares state with its source.
- Assignment updates the level and ignores self-assignment; it does not re-stamp the message text, so assignment is not the way to duplicate a payload — copying through the constructors is.

## Assumptions of callers

- The payload type must be constructible from a reference to itself, because the issue copy path re-creates it that way; the reference constructor satisfies this.