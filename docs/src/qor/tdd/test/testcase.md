# TestCase contract

`TestCase` is the plain data carrier describing one registered test case: what it is
called, where it was written, what function runs it, and the two state fields the factory
maintains.

## Fields and their lifecycle

- `m_Name` is the registered name — the stringised case identifier for plain cases, or
  the qualified `Suite::Case` name for suite cases. It is the handle used for selection by
  name on the command line.
- `m_At` is the source location recorded at registration time by the registration macros.
- `m_Func` is the test function to invoke; it takes no arguments and returns nothing.
- `m_Index` starts at -1 and is assigned by the factory when the case is registered, in
  registration order. It is the handle used for selection by index.
- `m_Passed` starts false and is set true by the factory only if the function returns
  normally. Reporters read it at `TestCaseEnded` to decide pass or fail.

## Guarantees and assumptions

- The struct is a value type: registration copies it into the factory's list, so later
  changes to the registering scope cannot affect the registered case.
- It assumes `TestFunc` denotes a callable with the fixed signature the runner expects;
  there is no capture, no state and no return channel — results are expressed purely by
  returning normally or throwing `failure`.