# comsupport.h contract

Windows-only helpers that make a mock behave like a COM object. Outside Windows the header
compiles to nothing. The umbrella does not include it: consumers opt in by including it
themselves.

## What the helpers do

- `AddComExpectations(mocks, m)` registers the IUnknown basics on a mock: `AddRef` and
  `Release` returning 1, and both `QueryInterface` overloads (`_GUID` and `IID`) returning
  `S_OK` with the mock itself written out. This is self-QI only — the mock answers for its
  own interface.
- `ConnectComInterfaces(mocks, m1, m2)` additionally cross-wires two mocks: each
  `QueryInterface` answers the other's interface by writing the other mock out, so two mocks
  can stand in for a pair of interfaces that know each other. Both mocks still get their own
  AddRef/Release/self-QI expectations.

## Assumptions and limits

- Interface hierarchies are not supported: a mock answering a base `IUnknown` query must be
  configured by hand.
- The registrations rely on the `__stdcall` member-pointer overloads, which exist only on
  32-bit Windows; on 64-bit Windows the helpers do not compile.