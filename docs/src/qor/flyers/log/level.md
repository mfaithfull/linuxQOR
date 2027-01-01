# Level contract

The severity ladder of the log module, as an ordered enumeration and its display names.

## What it is

`Level` is an enum class ordering the log levels from lowest to highest: `Debug`, `Informative`, `Important`, `Impactful`, `Imperative`. The ordering is the contract: a level is less severe than the levels after it and more severe than the levels before it. Each level names a kind of event:

- `Debug` — everything, raised only in debug builds;
- `Informative` — things that are done: normal flow, completions, opens, closes;
- `Important` — things unexpected or off the happy path: missing resources, exceptions, failures;
- `Impactful` — things that change the flow of control and functional outcomes: serious errors;
- `Imperative` — things that cause a program to start or stop, including fatal conditions.

`LevelNames` is a parallel table of display names indexed by the enumeration values, used when a log is rendered — the name of a level answers "how loud is this".

## Contract

- The enumeration and the name table are one contract: index `i` of `LevelNames` names the `i`th enumerator. Adding, removing or reordering an enumerator without updating the table breaks rendering.
- The numeric values are fixed by the ladder order; callers index the name table with enumerator values, so the values are part of the interface.
- `Imperative` is the top of the ladder: no minimum-level filter can exclude it, and an untagged log reports itself at this level so it is never treated as benign.

## Assumptions of callers

- The name table is only valid for enumerators of `Level`; indexing outside the ladder is undefined.